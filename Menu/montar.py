"""Link the COFF object only to the two known builds. Requires Python 3.9+."""
from pathlib import Path
if __package__:
    from .pb3_i18n import tr
else:
    from pb3_i18n import tr
from hashlib import sha256
from struct import unpack_from, pack_into, pack
import sys

AQUI = Path(__file__).resolve().parent
VERSOES = {
    '36c9ccf44cfb236a1d4ec546d0d6eacfbaa323c903629346178b4d8d86cfca69':
        'original',
    '86bb79ba0d6cb42c82e8459b79aac5c79ce93a91f08b47a457333e618eb11005':
        '1.2.1 Beta',
}
LIB = '17e571656d1f77fe43420866f4258c3ba33bc453cdf74734c7e92627ca841774'
NOME = 'Payback 3 - Menu.exe'

# Each position is a code RVA in the original build. The recompiled
# weather routines moved together in version 1.2.1.
CHAMADAS = {
    'eventos_ceu': (0x65962c, [0xa0aeba,0xb808bd,0xb880b0,0xb8ac68,0xb91a24]),
    'eventos_previsao': (0x658020, [0xa1647d,0xa16855,0xa16996,0xa04efa]),
    'eventos_chuva': (0x5ccb40, [0xa16acb]),
}

PREFIXOS_X30 = [bytes.fromhex(s) for s in ('48c783f0000000','48c781f0000000','49c780f0000000')]
INTEGRACOES = [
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
MOEDAS = {
    'moedas_consulta': (0x777eb0, [
        0x690970,0x69098c,0x6909b4,0x69127c,0x6912f4,0x692df8,0x69301c]),
    'moedas_despesa': (0x77e838, [
        0x5ab098,0x692e4c,0x692f94,0x70164c,0x7016fc,0x701784,0x701820,
        0x719360,0x719444,0x71999c,0x719b20,0x719bb0,0x71aec4,0x7f2418,
        0x7f24d8,0x7f3478]),
}

def exigir(ok, mensagem):
    if not ok:
        raise ValueError(mensagem)

def alinhar(x, bloco):
    return (x+bloco-1) & -bloco

def u32(b, p):
    return unpack_from('<I', b, p)[0]

def secoes(b, p):
    _, n, _, tabela, total, op, _ = unpack_from('<HHIIIHH', b, p)
    inicio = p+20+op
    lista = [None]
    for i in range(n):
        nome, tam, rva, bruto, pos, rel, _, quant, _, _ = unpack_from(
            '<8sIIIIIIHHI', b, inicio+i*40)
        lista.append(dict(nome=nome.rstrip(b'\0'), tam=tam, rva=rva,
                          pos=pos, bruto=bruto, rel=rel, quant=quant))
    simbolos = {}
    i = 0
    while i < total:
        nome, valor, sec, _, _, aux = unpack_from('<8sIhHBB', b, tabela+i*18)
        if nome[:4] == bytes(4):
            j = tabela+total*18+u32(nome, 4)
            nome = b[j:b.index(0, j)]
        simbolos[i] = (nome.rstrip(b'\0').decode('ascii', 'replace'), sec, valor)
        i += 1+aux
    return lista, simbolos, inicio+n*40

def montar(exe, obj):
    versao = VERSOES.get(sha256(exe).hexdigest())
    exigir(versao, tr('Unknown executable. Use an unmodified original.', 'Executável desconhecido. Use o original sem modificações.'))
    titulo = versao
    b = bytearray(exe)
    pe = u32(b, 60)+4
    op = pe+20
    secs, simbolos, cab = secoes(b, pe)
    ext = {s: secs[idx]['rva']+v for s, idx, v in simbolos.values() if idx > 0}
    # Both builds use the same register to test for an inactive tornado.
    desloc = 0x39840 if titulo == '1.2.1 Beta' else 0
    ext['tornado_normal'] = 0x1083ca8 + desloc
    ext['tornado_armar'] = 0x1083d4b + desloc
    # Check signatures without embedding executable fragments.
    for chave, tamanho, esperado in [
        ('tornado_normal', 16, 'b8ad26df3a71eaeeb01cd3a9620d26b29468148704e93158ebe5aecbbb7b85c4'),
        ('tornado_armar', 18, 'a5836d2cacf2558aba0d33b504eb9d3cf6ec7e94a3444dd3e86eb08f17f3f10d'),
    ]:
        p = ext[chave] + secs[1]['pos'] - secs[1]['rva']
        exigir(sha256(exe[p:p+tamanho]).hexdigest()==esperado, tr('Unexpected tornado routine', 'Rotina do tornado inesperada'))
    # There is also a constant named imports in the data section.
    if titulo == '1.2.1 Beta':
        ext['imports'] = next(secs[i]['rva']+v for s,i,v in simbolos.values()
                              if s=='imports' and i>0 and secs[i]['nome']==b'.text')
        exigir(ext['imports']==0x1cc90, tr('Unexpected compatibility routine', 'Rotina de compatibilidade inesperada'))
    exigir(cab+120<=u32(b,op+60) and not any(b[cab:cab+120]), tr('No space left in the header', 'Cabeçalho sem espaço'))
    exigir(unpack_from('<II', b, op+32) == (4096,512), tr('Unexpected alignment', 'Alinhamento inesperado'))
    exigir(obj[:2] == b'\x64\x86', tr('Incompatible object', 'Objeto incompatível'))
    partes, nomes, _ = secoes(obj, 0)
    base = u32(b, op+56)
    # Use RX for code, R for constants and RW for variables. Avoid RWX pages.
    grupos = [(b'.mod', [b'.text'], 0x60000020),
              (b'.mconst', [b'.rdata', b'.xdata', b'.pdata'], 0x40000040),
              (b'.mvar', [b'.data', b'.bss'], 0xc0000040)]
    diretorio = op+112+8*3
    pd = next(s for s in secs[1:] if s['nome'] == b'.pdata')
    velho = b[pd['pos']:pd['pos']+pd['tam']]
    exigir(unpack_from('<II', b, diretorio) == (pd['rva'], len(velho)), tr('Unexpected exception table', 'Tabela de exceções'))
    for i, (nome, tipos, flags) in enumerate(grupos):
        pos = alinhar(len(b),512)
        b.extend(bytes(pos-len(b)))
        for tipo in tipos:
            for s in partes[1:]:
                if s['nome'] != tipo: continue
                b.extend(bytes(-len(b)%16))
                if tipo == b'.pdata':
                    pack_into('<II', b, diretorio, base+len(b)-pos, len(velho)+s['bruto'])
                    b.extend(velho)
                s['rva'] = base+len(b)-pos
                s['novo'] = len(b)
                j, n = s['pos'], s['bruto']
                b.extend(obj[j:j+n] if j else bytes(n))
        tamanho = len(b)-pos
        b.extend(bytes(-len(b)%512))
        pack_into('<8sIIIIIIHHI', b, cab+i*40, nome, tamanho, base, len(b)-pos,
                  pos, 0, 0, 0, 0, flags)
        campo = op+(8 if i else 4)
        pack_into('<I', b, campo, u32(b,campo)+len(b)-pos)
        base += alinhar(tamanho,4096)
    pack_into('<H', b, pe+2, len(secs)-1+len(grupos))
    pack_into('<I', b, op+56, base)
    pack_into('<I', b, op+64, 0)  # Optional application checksum
    def resolver(indice):
        nome, sec, valor = nomes[indice]
        if sec == 0: return ext[nome]
        exigir(sec > 0 and 'novo' in partes[sec], tr('Unexpected COFF reference', 'Referência COFF inesperada'))
        return partes[sec]['rva']+valor
    for s in partes[1:]:
        if 'novo' not in s: continue
        for i in range(s['quant']):
            off, indice, tipo = unpack_from('<IIH', obj, s['rel']+i*10)
            onde = s['novo']+off
            valor = resolver(indice)+u32(b,onde)
            if 4 <= tipo <= 9: valor -= s['rva']+off+tipo
            else: exigir(tipo == 3, tr('Unsupported relocation', 'Relocação não suportada'))
            pack_into('<I', b, onde, valor & 0xffffffff)
    locais = {n: resolver(i) for i,(n,sec,v) in nomes.items() if sec>0 and 'novo' in partes[sec]}

    def trocar(rva, prefixo, antes, depois):
        pos = secs[1]['pos'] + rva-secs[1]['rva']
        tamanho = len(prefixo)+4
        exigir(b[pos:pos+tamanho]==prefixo+pack('<i',ext[antes]-rva-tamanho),
               tr(f'Unexpected integration point at {rva:#x}', f'Ponto de integração inesperado em {rva:#x}'))
        pack_into('<i',b,pos+len(prefixo),locais[depois]-rva-tamanho)
        return pos

    beta = titulo == '1.2.1 Beta'
    trocar(0x1080d72+desloc,b'\x0f\x84','tornado_normal','selecionar_tornado')
    # Proximity to burning vehicles also reaches 2e9b6c through tail jumps
    # that do not write a new return address to x30.
    for rva in ((0x2cc91b,0x2ccbd4) if beta else (0xbcdc9b,0xbcdf54)):
        pos = trocar(rva,b'\xe9','__wrap_arm_call','colisao')
        exigir(b'\xba'+pack('<I',0x6e9b6c) in exe[pos-24:pos], tr('Unexpected area damage routine', 'Dano de área inesperado'))
    trocar(0x3dfc5 if beta else 0x37711,b'\x48\x8d\x05','wnd','eventos_janela')
    if beta:
        trocar(0x3d952,bytes.fromhex('4c8d05'),'imports','memstream_import')
    trocar(0x25d936 if beta else 0x2533f6,b'\xe8','pc_directions','mod_comandos')
    # RIP-relative reads inside pc_directions. The keyboard and the rest
    # of the game continue to use the original input symbols.
    andar = (0x30a1f,0x31a88,0x31b60) if beta else (0x2b259,0x2bba0,0x2be00)
    correr = (0x30a2e,0x30a7a,0x30a92,0x31a9b,0x31b6e) if beta else (0x2b268,0x2b2b8,0x2b2d0,0x2bbc2,0x2be0e)
    for enderecos,antes,depois in ((andar,'walk_held','mod_andar'),(correr,'sprint_held','mod_correr')):
        for rva in enderecos:
            pos = secs[1]['pos'] + rva-secs[1]['rva']
            n = 3 if b[pos]==0x44 else 2
            exigir(b[pos+n-2]==0x8b and (b[pos+n-1]&0xc7)==5,tr('Unexpected movement input', 'Leitura de movimento inesperada'))
            trocar(rva,b[pos:pos+n],antes,depois)
    for nome,(destino,pontos) in CHAMADAS.items():
        for ponto in pontos:
            pos = trocar(ponto+(0x69ec0 if beta else 0),b'\xe8','__wrap_arm_call',nome)
            exigir(b'\xba'+pack('<I',destino) in b[pos-128:pos],
                   tr(f'Unexpected Android target at {ponto:#x}', f'Destino Android inesperado em {ponto:#x}'))

    # ARM return addresses in x30 match in both versions.
    # Check the source and destination of each call before redirecting it.
    for nome,destino,retornos in INTEGRACOES+[(n,*v) for n,v in MOEDAS.items()]:
        encontrados = []
        inicio = secs[1]['pos']
        fim = inicio + secs[1]['bruto']
        delta = secs[1]['rva'] - inicio
        instrucao = b'\xba'+pack('<I',destino)
        while (i:=exe.find(instrucao,inicio,fim)) >= 0:
            inicio = i+5
            for j in range(inicio,inicio+128):
                rva = j+delta
                if exe[j]!=232 or rva+5+unpack_from('<i',exe,j+1)[0]!=ext['__wrap_arm_call']:
                    continue
                trecho = exe[i-48:j]
                # Two consecutive calls may fit inside the same window.
                # The last write to x30 identifies the matching call.
                pos = max(trecho.rfind(prefixo) for prefixo in PREFIXOS_X30)
                if pos>=0 and pos+11<=len(trecho) and (ret:=u32(trecho,pos+7)) in retornos:
                    trocar(rva,b'\xe8','__wrap_arm_call',nome)
                    encontrados.append(ret)
                break
        extras = [0x692f94] if nome=='moedas_despesa' else []
        exigir(sorted(encontrados)==sorted(retornos+extras), tr(f'Unexpected calls in {nome} {destino:#x} {list(map(hex,encontrados))}', f'Chamadas inesperadas em {nome} {destino:#x} {list(map(hex,encontrados))}'))
    return titulo, b

def construir(pasta, objetos=AQUI):
    exigir(sha256((pasta/'libpayback3.so').read_bytes()).hexdigest()==LIB,
           tr('Unrecognized Android library.', 'Biblioteca Android desconhecida.'))
    exe = (pasta/'Payback 3.exe').read_bytes()
    nome_obj = 'menu-beta.obj' if VERSOES.get(sha256(exe).hexdigest())=='1.2.1 Beta' else 'menu.obj'
    return montar(exe, (objetos/nome_obj).read_bytes())

def instalar(pasta):
    titulo, b = construir(pasta)
    saida = pasta/NOME
    exigir(not saida.is_symlink(), tr('The destination is a symlink.', 'O destino é um link.'))
    if saida.exists():
        exigir(saida.read_bytes()==b, tr('A different mod already exists. Move it before rebuilding.', 'Já existe outra cópia do mod. Mova-a antes de recriar.'))
    else:
        with saida.open('xb') as f: f.write(b)
    print(titulo, saida, sha256(b).hexdigest())

if __name__ == '__main__':
    try:
        if len(sys.argv)!=2:
            sys.exit(tr('Usage: python3 Menu/montar.py GAME_DIR', 'Uso: python3 Menu/montar.py PASTA_DO_JOGO'))
        instalar(Path(sys.argv[1]).resolve())
    except (OSError, ValueError, KeyError) as e:
        sys.exit(tr(f'Could not build the mod. {e}', f'Não foi possível gerar o mod. {e}'))
