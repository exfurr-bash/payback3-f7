"""Build graphics variants from a verified F7 image while preserving the base."""
from Menu.pb3_i18n import tr
from struct import pack, pack_into, unpack_from
import re, subprocess
from Menu.montar import secoes, alinhar, u32, exigir
from .efeitos import efeito
from . import realista

PERFIS={'Equilibrado':8,'Qualidade':16,'Realista':8}
def nome(perfil):
    return 'Payback 3 - Graficos '+perfil+'.exe'

def mapear(b):
    pe=u32(b,60)+4
    secs,_,cab=secoes(b,pe)
    sec={s['nome']:s for s in secs[1:]}
    dt=sec[b'.text']['rva']-sec[b'.text']['pos']
    dr=sec[b'.rdata']['rva']-sec[b'.rdata']['pos']
    return pe,cab,dt,dr

def rel(b,p,delta):
    return p+delta+4+unpack_from('<i',b,p)[0]

def modulos(b):
    # The port logs the name, reads SPIR-V from .rdata and fills in
    # pCode and codeSize on a local VkShaderModuleCreateInfo.
    pe,_,dt,dr=mapear(b)
    gfx=next((s for s in secoes(b,pe)[0][1:] if s['nome']==b'.gfx'),None)
    out={}
    for item in re.finditer(rb'\x48\x8d\x05....\x48\xc7\x84\x24([\xa8\xb8])\0\0\0....\x48\x89\x84\x24([\xb0\xc0])\0\0\0', b[:0x50000],re.S):
        i=item.start()
        rva=rel(b,i+3,dt)
        a=rva-dr
        if gfx and gfx['rva']<=rva<gfx['rva']+gfx['tam']:
            a=gfx['pos']+rva-gfx['rva']
        if b[a:a+4]!=b'\x03\x02\x23\x07':continue
        j=b.rfind(b'\x48\x8d\x0d',i-36,i)
        if j<0:continue
        rotulo=rel(b,j+3,dt)-dr
        k=b[rotulo:rotulo+100].split(b'\0')[0]
        if not k.startswith(b'PC shader: '):continue
        n=k[11:].strip().decode()
        exigir(n not in out,tr('Duplicate entry ', 'Entrada duplicada ')+n)
        out[n]=(i,a,u32(b,i+15))
    return out


def compilar(n,blob,perfil):
    exigir(u32(blob,4)==0x10000,tr('Unexpected SPIR-V in ', 'SPIR-V inesperado em ')+n)
    dis=subprocess.check_output(['spirv-dis','-'],input=blob).decode()
    antes='\n'.join(l.strip() for l in dis.splitlines())+'\n'
    fonte=realista.aplicar(n,antes) if perfil=='Realista' else efeito(n)(antes,perfil=='Qualidade')
    # Keep entry points, interfaces and GPU resources unchanged.
    contrato=r'^(?:Op(?:Capability|Extension|EntryPoint|ExecutionMode|Decorate|MemberDecorate) |%\w+ = Op(?:Variable|TypePointer|TypeImage|TypeStruct) ).*$'
    exigir(re.findall(contrato,antes,re.M)==re.findall(contrato,fonte,re.M),tr('Shader interface changed in ', 'Interface alterada em ')+n)
    novo=subprocess.check_output(['spirv-as','--target-env','spv1.0','-o','-','-'],input=fonte.encode())
    subprocess.run(['spirv-val','--target-env','vulkan1.1','-'],input=novo,check=True)
    return novo


def gerar(original,perfil,beta):
    """Use the in-memory F7 build from the verified base."""
    pe,cab,dt,dr=mapear(original)
    op=pe+20
    b=bytearray(original)
    exigir(cab+40<=u32(b,op+60) and not any(b[cab:cab+40]),tr('No room for the graphics section', 'Sem espaço para a seção gráfica'))
    base=u32(b,op+56)
    sec_align,arq_align=unpack_from('<II',b,op+32)
    pos=alinhar(len(b),arq_align)
    b.extend(bytes(pos-len(b)))
    def anexar(dados):
        b.extend(bytes(alinhar(len(b),16)-len(b)))
        rva=base+len(b)-pos
        b.extend(dados)
        return rva

    fontes=modulos(original)
    novos={}
    for n,(i,a,k) in fontes.items():
        if efeito(n) is None:
            continue
        codigo=compilar(n,original[a:a+k],perfil)
        destino=anexar(codigo)
        pack_into('<i',b,i+3,destino-(i+dt+7))
        pack_into('<I',b,i+15,len(codigo))
        novos[n]=codigo
    exigir(len(novos)==26,tr('Unexpected module count', 'Número de módulos diferente do esperado'))

    # Both defaults feed the port's fminf. Leave the PB3_LOW_AF
    # and PB3_NO_AF compatibility paths independent.
    af=pack('<f',PERFIS[perfil])
    alvo=anexar(af)
    locais=(0x1b7e4,0x1b87f) if beta else (0x186f2,0x18626)
    for rva,antigo in zip(locais,(4.,8.)):
        i=rva-dt
        antigo_pos=rel(original,i+4,dt)-dr
        exigir(b[i:i+4]==bytes.fromhex('f30f100d') and
               b[antigo_pos:antigo_pos+4]==pack('<f',antigo),tr('Unknown anisotropic filtering limit', 'Limite AF desconhecido'))
        pack_into('<i',b,i+4,alvo-rva-8)

    if perfil=='Realista':
        realista.escala(b,beta,dt,dr)

    tamanho=len(b)-pos
    bruto=alinhar(tamanho,arq_align)
    b.extend(bytes(bruto-tamanho))
    pack_into('<8sIIIIIIHHI',b,cab,b'.gfx',tamanho,base,bruto,pos,0,0,0,0,0x40000040)
    pack_into('<H',b,pe+2,unpack_from('<H',b,pe+2)[0]+1)
    pack_into('<I',b,op+8,u32(b,op+8)+bruto)
    pack_into('<I',b,op+56,base+alinhar(tamanho,sec_align))
    pack_into('<I',b,op+64,0)

    # Resolve references as the loader would. Check bytes, sizes,
    # alignment and the integrity of all untouched modules.
    lidos=modulos(b)
    exigir(lidos.keys()==fontes.keys(),tr('Inconsistent shader list', 'Catálogo de shaders inconsistente'))
    for n,(i,a,k) in lidos.items():
        if n in novos:
            exigir(a>=pos and a%16==0 and a+k<=pos+tamanho and b[a:a+k]==novos[n],n)
        else:
            exigir((i,a,k)==fontes[n] and original[a:a+k]==b[a:a+k],n)
    for rva in locais:
        a=pos+rel(b,rva-dt+4,dt)-base
        exigir(pos<=a and b[a:a+4]==af,tr('Could not verify the anisotropic filtering limit', 'Falhou a releitura do limite AF'))
    return bytes(b)
