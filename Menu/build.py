"""Link the COFF object only to verified builds. Requires Python 3.9+."""
from pathlib import Path
from typing import NamedTuple
if __package__:
    from .pb3_i18n import tr
else:
    from pb3_i18n import tr
from hashlib import sha256
from struct import unpack_from, pack_into, pack
import sys

HERE = Path(__file__).resolve().parent
BUILDS = {
    '36c9ccf44cfb236a1d4ec546d0d6eacfbaa323c903629346178b4d8d86cfca69':
        'original',
    '86bb79ba0d6cb42c82e8459b79aac5c79ce93a91f08b47a457333e618eb11005':
        '1.2.1 Beta',
    '8eebf3117f90c99d9815f168c63110e3a30ba596d663399555a2eaef40ac3d80':
        '1.3 Beta',
    '9a77e9c9c6878435b4721299a92fb10caaa562afce2c6c0ef08e4fea05f2c362':
        '1.4 Beta',
}
LIB = '17e571656d1f77fe43420866f4258c3ba33bc453cdf74734c7e92627ca841774'
OUTPUT_NAME = 'Payback 3 - Menu.exe'

class Layout(NamedTuple):
    obj: str
    tornado_shift: int
    weather_shift: int
    proximity: tuple
    window: int
    directions: int
    walk: tuple
    sprint: tuple


# Only 1.2.1 needs the memstream shim. Version 1.3 has a native fix.
LAYOUTS = {
    'original': Layout('menu.obj', 0, 0, (0xbcdc9b, 0xbcdf54), 0x37711, 0x2533f6,
                       (0x2b259, 0x2bba0, 0x2be00),
                       (0x2b268, 0x2b2b8, 0x2b2d0, 0x2bbc2, 0x2be0e)),
    '1.2.1 Beta': Layout('menu-beta.obj', 0x39840, 0x69ec0, (0x2cc91b, 0x2ccbd4),
                         0x3dfc5, 0x25d936, (0x30a1f, 0x31a88, 0x31b60),
                         (0x30a2e, 0x30a7a, 0x30a92, 0x31a9b, 0x31b6e)),
    '1.3 Beta': Layout('menu-1.3.obj', 0x3e440, 0xb57c0, (0x3305db, 0x330894),
                       0x42915, 0x2c1634, (0x32a1f, 0x33aa8, 0x33b80),
                       (0x32a2e, 0x32a7a, 0x32a92, 0x33ac2, 0x33b8e)),
    # The 1.4 linker moved body_3ffce0 before the weather routines.
    '1.4 Beta': Layout('menu-1.4.obj', -0xb9db80, 0x11f800, (0x33523b, 0x3354f4),
                       0x470db, 0x2c6289, (0x33d11, 0x34df3, 0x34ec8),
                       (0x33d22, 0x33d6c, 0x33d84, 0x34e08, 0x34ed8)),
}

class ViewLayout(NamedTuple):
    selector: int
    signature: str
    reports: tuple

VIEW_LAYOUTS = {
    '1.3 Beta': ViewLayout(0x18225, '77c7e60fb0201e91d626fbd81fc1e304030b82a5b98d62f1b99076dd5ba86493',
                           (0xa8d4, 0xb0c5)),
    '1.4 Beta': ViewLayout(0x19fa5, 'd292c3957587de9ddc87d2e613ba564dcdf745a7dd1576a1566a51a0b01048bd',
                           (0xb5bc, 0xbe30)),
}

# The weather routines moved together relative to their original RVAs.
CALLS = {
    'eventos_ceu': (0x65962c, [0xa0aeba,0xb808bd,0xb880b0,0xb8ac68,0xb91a24]),
    'eventos_previsao': (0x658020, [0xa1647d,0xa16855,0xa16996,0xa04efa]),
    'eventos_chuva': (0x5ccb40, [0xa16acb]),
}

X30_PREFIXES = [bytes.fromhex(s) for s in ('48c783f0000000','48c781f0000000','49c780f0000000')]
HOOKS = [
    ('explosao',0x9027b4,[0x6a3ba0]),
    ('colisao',0x6a2a6c,[0x6a2a1c,0x6a2c98]),
    ('colisao',0x6a2f78,[0x75be50]),
    ('colisao',0x6e9b6c,[0x6e9b64]),
    ('colisao',0x7cd034,[0x7481e4,0x748298,0x7cd3b0,0x7cd710,0x7cd728]),
    ('disparo',0x9a8130,[0x6b36c8,0x6b5840]),
    ('tornado_atualizar',0x7ffce0,[0x6c5d14]),
    ('tornado_jogador',0x65dea8,[0x7ffd60]),
    ('tornado_clima',0x65896c,[0x80109c]),
]
# Only reads from the local game UI, interruption timer and spending logic.
# Offsets are relative to the translated function symbols.
# Each pair describes the source and destination of a single MOVZX byte load.
COIN_READS = [
    ('fn_290838', 0x317, 'rax_edx'),       # HUD
    ('fn_291248', 0x1c, 'rax_edx'),        # affordability
    ('fn_2912c8', 0x1c, 'rax_edx'),
    ('body_292d1c', 0x3f2, 'rax_edx'),
    ('fn_292fe4', 0x75, 'rdx_r8d'),
    ('fn_37e838', 0x87, 'direct_r9d'),     # spend
    ('fn_302af8', 0x6f, 'rax_eax'),
    ('body_30bc5c', 0x553, 'rax_edx'),
    ('body_30bc5c', 0x74d, 'rax_edx'),
    ('fn_2885b4', 0x20, 'rdx_r8d'),       # interruption eligibility
    ('body_28871c', 0x225, 'r10_eax'),    # timer update
    ('fn_288948', 0x61, 'r8_r10d'),
    ('fn_290698', 0x312, 'rcx_r8d'),      # countdown overlay
    ('body_2db5dc', 0x99a, 'rdx_ecx'),
    ('body_2dd0a0', 0x3b04, 'rdx_ecx'),
    ('body_2dd0a0', 0x1f0d0, 'rdx_ecx'),
    ('body_28b498', 0x394, 'rax_eax'),    # local reward and prompt flow
    ('body_28b498', 0xb15, 'rax_eax'),
    ('body_28b498', 0xec0, 'r9_r9d'),
    ('body_28b498', 0x7e22, 'r8_edx'),
    ('body_28b498', 0xdde7, 'rax_edx'),
    ('body_28b498', 0x157a8, 'rax_edx'),
]

def coin_reads(version):
    for name, offset, registers in COIN_READS:
        if version == '1.4 Beta' and name == 'body_30bc5c' and offset == 0x74d:
            offset = 0x771
        yield name, offset, registers

def coin_load(registers):
    """Encode MOVZX r32, byte ptr [base + offset] for site verification."""
    source, dest = registers.split('_')
    if source == 'direct':
        return bytes.fromhex('44 0f b6 0c 25') + pack('<I', 0x466bc83)
    base = {'rax':0, 'rcx':1, 'rdx':2, 'r8':8, 'r9':9, 'r10':10}[source]
    reg = {'eax':0, 'ecx':1, 'edx':2, 'r8d':8, 'r9d':9, 'r10d':10}[dest]
    rex = 0x40 | ((reg >> 3) << 2) | (base >> 3)
    modrm = 0x80 | ((reg & 7) << 3) | (base & 7)
    prefix = bytes([rex]) if rex != 0x40 else b''
    return prefix + bytes([0x0f, 0xb6, modrm]) + pack('<I', 0x79cb)

def require(ok, message):
    if not ok:
        raise ValueError(message)

def align(x, block):
    return (x+block-1) & -block

def u32(b, p):
    return unpack_from('<I', b, p)[0]

def read_sections(b, p):
    _, n, _, table, total, op, _ = unpack_from('<HHIIIHH', b, p)
    start = p+20+op
    section_list = [None]
    for i in range(n):
        name, size, rva, raw_size, pos, rel, _, relocation_count, _, _ = unpack_from(
            '<8sIIIIIIHHI', b, start+i*40)
        section_list.append(dict(name=name.rstrip(b'\0'), size=size, rva=rva,
                          pos=pos, raw_size=raw_size, rel=rel, relocation_count=relocation_count))
    symbols = {}
    i = 0
    while i < total:
        name, value, sec, _, _, aux = unpack_from('<8sIhHBB', b, table+i*18)
        if name[:4] == bytes(4):
            j = table+total*18+u32(name, 4)
            name = b[j:b.index(0, j)]
        symbols[i] = (name.rstrip(b'\0').decode('ascii', 'replace'), sec, value)
        i += 1+aux
    return section_list, symbols, start+n*40

def link_menu(exe, obj):
    version = BUILDS.get(sha256(exe).hexdigest())
    require(version, tr('Unknown executable. Use an unmodified original.', 'Executável desconhecido. Use o original sem modificações.'))
    layout = LAYOUTS[version]
    b = bytearray(exe)
    pe = u32(b, 60)+4
    op = pe+20
    secs, symbols, header = read_sections(b, pe)
    ext = {s: secs[idx]['rva']+v for s, idx, v in symbols.values() if idx > 0}
    # All supported builds use the same register to test for an inactive tornado.
    shift = layout.tornado_shift
    ext['tornado_normal'] = 0x1083ca8 + shift
    ext['tornado_armar'] = 0x1083d4b + shift
    # Check signatures without embedding executable fragments.
    for key, size, expected in [
        ('tornado_normal', 16, 'b8ad26df3a71eaeeb01cd3a9620d26b29468148704e93158ebe5aecbbb7b85c4'),
        ('tornado_armar', 18, 'a5836d2cacf2558aba0d33b504eb9d3cf6ec7e94a3444dd3e86eb08f17f3f10d'),
    ]:
        p = ext[key] + secs[1]['pos'] - secs[1]['rva']
        require(sha256(exe[p:p+size]).hexdigest()==expected, tr('Unexpected tornado routine', 'Rotina do tornado inesperada'))
    # There is also a constant named imports in the data section.
    if version == '1.2.1 Beta':
        ext['imports'] = next(secs[i]['rva']+v for s,i,v in symbols.values()
                              if s=='imports' and i>0 and secs[i]['name']==b'.text')
        require(ext['imports']==0x1cc90, tr('Unexpected compatibility routine', 'Rotina de compatibilidade inesperada'))
    require(header+120<=u32(b,op+60) and not any(b[header:header+120]), tr('No space left in the header', 'Cabeçalho sem espaço'))
    require(unpack_from('<II', b, op+32) == (4096,512), tr('Unexpected alignment', 'Alinhamento inesperado'))
    require(obj[:2] == b'\x64\x86', tr('Incompatible object', 'Objeto incompatível'))
    parts, names, _ = read_sections(obj, 0)
    base = u32(b, op+56)
    # Use RX for code, R for constants and RW for variables. Avoid RWX pages.
    groups = [(b'.mod', [b'.text'], 0x60000020),
              (b'.mconst', [b'.rdata', b'.xdata', b'.pdata'], 0x40000040),
              (b'.mvar', [b'.data', b'.bss'], 0xc0000040)]
    directory = op+112+8*3
    pd = next(s for s in secs[1:] if s['name'] == b'.pdata')
    old = b[pd['pos']:pd['pos']+pd['size']]
    require(unpack_from('<II', b, directory) == (pd['rva'], len(old)), tr('Unexpected exception table', 'Tabela de exceções'))
    for i, (name, kinds, flags) in enumerate(groups):
        pos = align(len(b),512)
        b.extend(bytes(pos-len(b)))
        for kind in kinds:
            for s in parts[1:]:
                if s['name'] != kind: continue
                b.extend(bytes(-len(b)%16))
                if kind == b'.pdata':
                    pack_into('<II', b, directory, base+len(b)-pos, len(old)+s['raw_size'])
                    b.extend(old)
                s['rva'] = base+len(b)-pos
                s['output_offset'] = len(b)
                j, n = s['pos'], s['raw_size']
                b.extend(obj[j:j+n] if j else bytes(n))
        size = len(b)-pos
        b.extend(bytes(-len(b)%512))
        pack_into('<8sIIIIIIHHI', b, header+i*40, name, size, base, len(b)-pos,
                  pos, 0, 0, 0, 0, flags)
        field = op+(8 if i else 4)
        pack_into('<I', b, field, u32(b,field)+len(b)-pos)
        base += align(size,4096)
    pack_into('<H', b, pe+2, len(secs)-1+len(groups))
    pack_into('<I', b, op+56, base)
    pack_into('<I', b, op+64, 0)  # Optional application checksum
    def resolve_symbol(index):
        name, sec, value = names[index]
        if sec == 0: return ext[name]
        require(sec > 0 and 'output_offset' in parts[sec], tr('Unexpected COFF reference', 'Referência COFF inesperada'))
        return parts[sec]['rva']+value
    for s in parts[1:]:
        if 'output_offset' not in s: continue
        for i in range(s['relocation_count']):
            off, index, kind = unpack_from('<IIH', obj, s['rel']+i*10)
            where = s['output_offset']+off
            value = resolve_symbol(index)+u32(b,where)
            if 4 <= kind <= 9: value -= s['rva']+off+kind
            else: require(kind == 3, tr('Unsupported relocation', 'Relocação não suportada'))
            pack_into('<I', b, where, value & 0xffffffff)
    locations = {n: resolve_symbol(i) for i,(n,sec,v) in names.items() if sec>0 and 'output_offset' in parts[sec]}

    def redirect(rva, prefix, before, after):
        pos = secs[1]['pos'] + rva-secs[1]['rva']
        size = len(prefix)+4
        require(b[pos:pos+size]==prefix+pack('<i',ext[before]-rva-size),
               tr(f'Unexpected integration point at {rva:#x}', f'Ponto de integração inesperado em {rva:#x}'))
        pack_into('<i',b,pos+len(prefix),locations[after]-rva-size)
        return pos

    redirect(0x1080d72+shift,b'\x0f\x84','tornado_normal','selecionar_tornado')
    # Proximity to burning vehicles also reaches 2e9b6c through tail jumps
    # that do not write a new return address to x30.
    for rva in layout.proximity:
        pos = redirect(rva,b'\xe9','__wrap_arm_call','colisao')
        require(b'\xba'+pack('<I',0x6e9b6c) in exe[pos-24:pos], tr('Unexpected area damage routine', 'Dano de área inesperado'))
    redirect(layout.window,b'\x48\x8d\x05','wnd','eventos_janela')
    if version == '1.2.1 Beta':
        redirect(0x3d952,bytes.fromhex('4c8d05'),'imports','memstream_import')
    elif version in VIEW_LAYOUTS:
        # slow_call has the PC scale in xmm0 and the game's request in xmm7.
        # Keep the existing ARM call, texture sizing and change detection.
        view = VIEW_LAYOUTS[version]
        start, size = view.selector, 17
        pos = secs[1]['pos'] + start - secs[1]['rva']
        require(sha256(exe[pos:pos+size]).hexdigest() == view.signature,
                tr('Unexpected scene scale selector', 'Seletor de escala de cena inesperado'))
        call = bytes.fromhex('0f 28 cf e8') + pack('<i', locations['f7_scale']-start-8)
        b[pos:pos+size] = (call + bytes.fromhex('0f 28 f0')).ljust(size, b'\x90')
        # Report the rendered percentage without feeding it back to the governor.
        for site in view.reports:
            redirect(site, b'\x8b\x15', 'scene_percent', 'f7_render_percent')
        # Extend only the startup attribution. Preserve the port's other strings.
        rdata = next(s for s in secs[1:] if s['name'] == b'.rdata')
        label = 'Ported by HalkPorts.games\0'.encode('utf-16le')
        at = exe.index(label, rdata['pos'], rdata['pos'] + rdata['size'])
        ext['port_credit'] = rdata['rva'] + at - rdata['pos']
        redirect(ext['credit_proc']+0x14d, b'\x48\x8d\x15', 'port_credit', 'f7_credit')
        # Convert the indirect SetWindowPos call to a direct call of equal size.
        pos = redirect(ext['startup_credit']+0x231, b'\xff\x15', '__imp_SetWindowPos', 'position_credit')
        b[pos:pos+2] = b'\x90\xe8'
    redirect(layout.directions,b'\xe8','pc_directions','mod_comandos')
    # RIP-relative reads inside pc_directions. The keyboard and the rest
    # of the game continue to use the original input symbols.
    if version == '1.4 Beta':
        # Merge controller directions only in the local PC input routine.
        redirect(0x32db1, b'\x8b\x3d', 'key_mask', 'mod_keys')
        # Refine the eight-way heading before the port applies turn smoothing.
        site = 0x34e6d
        pos = secs[1]['pos'] + site - secs[1]['rva']
        require(b[pos:pos+7] == bytes.fromhex('8d 94 03 00 2d 00 00'),
                tr('Unexpected heading calculation', 'Cálculo de direção inesperado'))
        b[pos:pos+7] = b'\xe8' + pack('<i', locations['pad_heading']-site-5) + b'\x90\x90'
    walk, sprint = layout.walk, layout.sprint
    for addresses,before,after in ((walk,'walk_held','mod_andar'),(sprint,'sprint_held','mod_correr')):
        for rva in addresses:
            pos = secs[1]['pos'] + rva-secs[1]['rva']
            n = 3 if b[pos]==0x44 else 2
            require(b[pos+n-2]==0x8b and (b[pos+n-1]&0xc7)==5,tr('Unexpected movement input', 'Leitura de movimento inesperada'))
            redirect(rva,b[pos:pos+n],before,after)
    for name,(target,points) in CALLS.items():
        for point in points:
            pos = redirect(point+layout.weather_shift,b'\xe8','__wrap_arm_call',name)
            require(b'\xba'+pack('<I',target) in b[pos-128:pos],
                   tr(f'Unexpected Android target at {point:#x}', f'Destino Android inesperado em {point:#x}'))

    # ARM return addresses in x30 match across all supported versions.
    # Check the source and destination of each call before redirecting it.
    hooks = HOOKS.copy()
    if version in VIEW_LAYOUTS:
        # Save and Share use the same Android buffer bridge. Both stay local.
        hooks += [('camera_photo', 0x50d70c, [0x50d6e8, 0x50d9f0]),
                  ('camera_photo', 0x50d380, [0x50d35c, 0x50d690])]
    for name,target,returns in hooks:
        found = []
        start = secs[1]['pos']
        end_offset = start + secs[1]['raw_size']
        delta = secs[1]['rva'] - start
        instruction = b'\xba'+pack('<I',target)
        while (i:=exe.find(instruction,start,end_offset)) >= 0:
            start = i+5
            for j in range(start,start+128):
                rva = j+delta
                if exe[j]!=232 or rva+5+unpack_from('<i',exe,j+1)[0]!=ext['__wrap_arm_call']:
                    continue
                snippet = exe[i-48:j]
                # Two consecutive calls may fit inside the same window.
                # The last write to x30 identifies the matching call.
                pos = max(snippet.rfind(prefix) for prefix in X30_PREFIXES)
                if pos>=0 and pos+11<=len(snippet) and (ret:=u32(snippet,pos+7)) in returns:
                    redirect(rva,b'\xe8','__wrap_arm_call',name)
                    found.append(ret)
                break
        require(sorted(found)==sorted(returns), tr(f'Unexpected calls in {name} {target:#x} {list(map(hex,found))}', f'Chamadas inesperadas em {name} {target:#x} {list(map(hex,found))}'))
    # Keep the original balance, profile serialization and Android callbacks.
    # Each leaf reader replaces exactly one load and returns in the same register.
    for symbol, offset, registers in coin_reads(version):
        rva = ext[symbol] + offset
        pos = secs[1]['pos'] + rva - secs[1]['rva']
        expected = coin_load(registers)
        require(b[pos:pos+len(expected)] == expected,
                tr(f'Unexpected coin read in {symbol}', f'Leitura de moedas inesperada em {symbol}'))
        dest = locations['coins_' + registers]
        b[pos:pos+len(expected)] = pack('<Bi', 0xe8, dest-rva-5).ljust(len(expected), bytes([0x90]))
    return version, b

def build_menu(folder, objects=HERE):
    require(sha256((folder/'libpayback3.so').read_bytes()).hexdigest()==LIB,
           tr('Unrecognized Android library.', 'Biblioteca Android desconhecida.'))
    exe = (folder/'Payback 3.exe').read_bytes()
    version = BUILDS.get(sha256(exe).hexdigest())
    require(version, tr('Unknown executable. Use an unmodified original.', 'Executável desconhecido. Use o original sem modificações.'))
    object_file = LAYOUTS[version].obj
    return link_menu(exe, (objects/object_file).read_bytes())

def install(folder):
    title, b = build_menu(folder)
    output = folder/OUTPUT_NAME
    require(not output.is_symlink(), tr('The destination is a symlink.', 'O destino é um link.'))
    if output.exists():
        require(output.read_bytes()==b, tr('A different mod already exists. Move it before rebuilding.', 'Já existe outra cópia do mod. Mova-a antes de recriar.'))
    else:
        with output.open('xb') as f: f.write(b)
    print(title, output, sha256(b).hexdigest())

if __name__ == '__main__':
    try:
        if len(sys.argv)!=2:
            sys.exit(tr('Usage: python3 Menu/build.py GAME_DIR', 'Uso: python3 Menu/build.py PASTA_DO_JOGO'))
        install(Path(sys.argv[1]).resolve())
    except (OSError, ValueError, KeyError) as e:
        sys.exit(tr(f'Could not build the mod. {e}', f'Não foi possível gerar o mod. {e}'))
