"""Build graphics variants from a verified F7 image while preserving the base."""
from Menu.pb3_i18n import tr
from struct import pack, pack_into, unpack_from
import re, subprocess
from Menu.build import read_sections, align, u32, require
from .effects import effect
from . import realistic

# Keep installed filenames stable for existing Wine launchers.
PROFILES = {'Balanced': 8, 'Quality': 16, 'Realistic': 8, 'Realistic+': 8}
FILE_LABELS = {'Balanced': 'Equilibrado', 'Quality': 'Qualidade', 'Realistic': 'Realista', 'Realistic+': 'Realista+'}


def filename(profile):
    return 'Payback 3 - Graficos ' + FILE_LABELS[profile] + '.exe'

def map_sections(b):
    pe=u32(b,60)+4
    secs,_,header=read_sections(b,pe)
    sec={s['name']:s for s in secs[1:]}
    dt=sec[b'.text']['rva']-sec[b'.text']['pos']
    dr=sec[b'.rdata']['rva']-sec[b'.rdata']['pos']
    return pe,header,dt,dr

def rel(b,p,delta):
    return p+delta+4+unpack_from('<i',b,p)[0]

def find_modules(b):
    # The port logs the name, reads SPIR-V from .rdata and fills in
    # pCode and codeSize on a local VkShaderModuleCreateInfo.
    pe,_,dt,dr=map_sections(b)
    gfx=next((s for s in read_sections(b,pe)[0][1:] if s['name']==b'.gfx'),None)
    out={}
    for item in re.finditer(rb'\x48\x8d\x05....\x48\xc7\x84\x24([\xa8\xb8\xe8])\0\0\0....\x48\x89\x84\x24([\xb0\xc0\xf0])\0\0\0', b[:0x50000],re.S):
        # The descriptor stack slot moves in 1.3. Size precedes the pointer.
        if item[2][0] != item[1][0]+8:
            continue
        i=item.start()
        rva=rel(b,i+3,dt)
        a=rva-dr
        if gfx and gfx['rva']<=rva<gfx['rva']+gfx['size']:
            a=gfx['pos']+rva-gfx['rva']
        if b[a:a+4]!=b'\x03\x02\x23\x07':continue
        # In 1.4 some shaders log a second, shorter label to Payback3.log.
        # Use the full diagnostic label, even when it isn't the last LEA.
        labels=[]
        for j in range(max(0,i-64),i-6):
            if b[j:j+3]!=b'\x48\x8d\x0d':continue
            label=rel(b,j+3,dt)-dr
            if label<0 or not b.startswith(b'PC shader: ',label):continue
            labels.append(b[label+11:label+100].split(b'\0')[0].strip().decode())
        if not labels:continue
        require(len(labels)==1,tr('Ambiguous shader label', 'Nome de shader ambíguo'))
        n=labels[0]
        require(n not in out,tr('Duplicate entry ', 'Entrada duplicada ')+n)
        out[n]=(i,a,u32(b,i+15))
    return out


def compile_module(n,blob,profile):
    require(u32(blob,4)==0x10000,tr('Unexpected SPIR-V in ', 'SPIR-V inesperado em ')+n)
    dis=subprocess.check_output(['spirv-dis','-'],input=blob).decode()
    before='\n'.join(l.strip() for l in dis.splitlines())+'\n'
    if profile in ('Realistic', 'Realistic+'):
        source=realistic.apply(n,before,plus=profile=='Realistic+')
    else:
        source=effect(n)(before,profile=='Quality')
    # Keep entry points, interfaces and GPU resources unchanged.
    interface=r'^(?:Op(?:Capability|Extension|EntryPoint|ExecutionMode|Decorate|MemberDecorate) |%\w+ = Op(?:Variable|TypePointer|TypeImage|TypeStruct) ).*$'
    require(re.findall(interface,before,re.M)==re.findall(interface,source,re.M),tr('Shader interface changed in ', 'Interface alterada em ')+n)
    compiled=subprocess.check_output(['spirv-as','--target-env','spv1.0','-o','-','-'],input=source.encode())
    subprocess.run(['spirv-val','--target-env','vulkan1.1','-'],input=compiled,check=True)
    return compiled


def build_profile(original,profile,version):
    """Use the in-memory F7 build from the verified base."""
    pe,header,dt,dr=map_sections(original)
    op=pe+20
    b=bytearray(original)
    require(header+40<=u32(b,op+60) and not any(b[header:header+40]),tr('No room for the graphics section', 'Sem espaço para a seção gráfica'))
    base=u32(b,op+56)
    sec_align,file_align=unpack_from('<II',b,op+32)
    pos=align(len(b),file_align)
    b.extend(bytes(pos-len(b)))
    def append_data(data):
        b.extend(bytes(align(len(b),16)-len(b)))
        rva=base+len(b)-pos
        b.extend(data)
        return rva

    modules=find_modules(original)
    if version == '1.3 Beta':
        require(len(modules) == 49 and sum(n.startswith('Cloud') for n in modules) >= 4,
                tr('Incomplete 1.3 shader list', 'Catálogo de shaders da 1.3 incompleto'))
    elif version == '1.4 Beta':
        require(len(modules) == 59 and sum(n.startswith('Cloud') for n in modules) == 6
                and {'native_taa.spv','TonemapLens_frag.spv','TerrainNear_frag.spv'} <= modules.keys(),
                tr('Incomplete 1.4 shader list', 'Catálogo de shaders da 1.4 incompleto'))
    compiled_modules={}
    for n,(i,a,k) in modules.items():
        if effect(n) is None:
            continue
        code=compile_module(n,original[a:a+k],profile)
        target=append_data(code)
        pack_into('<i',b,i+3,target-(i+dt+7))
        pack_into('<I',b,i+15,len(code))
        compiled_modules[n]=code
    require(len(compiled_modules)==26,tr('Unexpected module count', 'Número de módulos diferente do esperado'))

    # Both defaults feed the port's fminf. Leave the PB3_LOW_AF
    # and PB3_NO_AF compatibility paths independent.
    af=pack('<f',PROFILES[profile])
    limit_rva=append_data(af)
    locations={
        'original': (0x186f2,0x18626),
        '1.2.1 Beta': (0x1b7e4,0x1b87f),
        '1.3 Beta': (0x1cf7d,0x1d018),
        '1.4 Beta': (0x1f37d,0x1f418),
    }[version]
    for rva,previous in zip(locations,(4.,8.)):
        i=rva-dt
        previous_pos=rel(original,i+4,dt)-dr
        require(b[i:i+4]==bytes.fromhex('f30f100d') and
               b[previous_pos:previous_pos+4]==pack('<f',previous),tr('Unknown anisotropic filtering limit', 'Limite AF desconhecido'))
        pack_into('<i',b,i+4,limit_rva-rva-8)

    if profile in ('Realistic', 'Realistic+'):
        realistic.scale(b,version,dt,dr)

    size=len(b)-pos
    raw_size=align(size,file_align)
    b.extend(bytes(raw_size-size))
    pack_into('<8sIIIIIIHHI',b,header,b'.gfx',size,base,raw_size,pos,0,0,0,0,0x40000040)
    pack_into('<H',b,pe+2,unpack_from('<H',b,pe+2)[0]+1)
    pack_into('<I',b,op+8,u32(b,op+8)+raw_size)
    pack_into('<I',b,op+56,base+align(size,sec_align))
    pack_into('<I',b,op+64,0)

    # Resolve references as the loader would. Check bytes, sizes,
    # alignment and the integrity of all untouched modules.
    loaded=find_modules(b)
    require(loaded.keys()==modules.keys(),tr('Inconsistent shader list', 'Catálogo de shaders inconsistente'))
    for n,(i,a,k) in loaded.items():
        if n in compiled_modules:
            require(a>=pos and a%16==0 and a+k<=pos+size and b[a:a+k]==compiled_modules[n],n)
        else:
            require((i,a,k)==modules[n] and original[a:a+k]==b[a:a+k],n)
    for rva in locations:
        a=pos+rel(b,rva-dt+4,dt)-base
        require(pos<=a and b[a:a+4]==af,tr('Could not verify the anisotropic filtering limit', 'Falhou a releitura do limite AF'))
    return bytes(b)
