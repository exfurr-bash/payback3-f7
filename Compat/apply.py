#!/usr/bin/env python3
"""Patch only the import dispatcher of two verified 1.2.1 Beta binaries."""
from pathlib import Path
from hashlib import sha256
from struct import unpack_from, pack_into, pack
import argparse
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from Menu.pb3_i18n import tr

HERE=Path(__file__).resolve().parent
KNOWN={
 '86bb79ba0d6cb42c82e8459b79aac5c79ce93a91f08b47a457333e618eb11005':'original',
 '0b50276c0a9f9c31f3a67e5a580bc370ebd0561c0bbe3b6a88686da2e32f942a':'mod',
}
LIB='17e571656d1f77fe43420866f4258c3ba33bc453cdf74734c7e92627ca841774'
def check(ok,msg):
    if not ok: raise ValueError(msg)
def u32(b,p): return unpack_from('<I',b,p)[0]
def align(x,n): return (x+n-1)&-n

def sections(b,p):
    _,n,_,table,total,op,_=unpack_from('<HHIIIHH',b,p)
    start=p+20+op; ss=[None]
    for i in range(n):
        name,vs,rva,raw,pos,rel,_,num,_,flags=unpack_from('<8sIIIIIIHHI',b,start+i*40)
        ss.append(dict(name=name.rstrip(b'\0'),vs=vs,rva=rva,raw=raw,pos=pos,rel=rel,num=num,flags=flags))
    sym={}; i=0
    while i<total:
        name,val,sec,_,_,aux=unpack_from('<8sIhHBB',b,table+i*18)
        if name[:4]==bytes(4):
            j=table+total*18+u32(name,4); name=b[j:b.index(0,j)]
        sym[i]=(name.rstrip(b'\0').decode('ascii','replace'),sec,val); i+=1+aux
    return ss,sym,start+n*40

def patch(exe,obj):
    kind=KNOWN.get(sha256(exe).hexdigest()); check(kind,tr('Unknown executable. A verified 1.2.1 Beta build is required.', 'Executável desconhecido: somente beta 1.2.1 com hash verificado.'))
    b=bytearray(exe); pe=u32(b,60)+4; op=pe+20
    ss,syms,header=sections(b,pe)
    ext={name:ss[idx]['rva']+val for name,idx,val in syms.values() if idx>0 and ss[idx]['name']==b'.text'}
    check(ext.get('imports')==0x1cc90,tr('Unexpected dispatcher', 'Dispatcher inesperado'))
    check(unpack_from('<II',b,op+32)==(4096,512),tr('Unexpected alignment', 'Alinhamento inesperado'))
    check(header+120<=u32(b,op+60) and not any(b[header:header+120]),tr('No free space in the PE headers', 'Sem espaço nos cabeçalhos PE'))
    check(obj[:2]==b'\x64\x86',tr('Expected an x64 COFF object', 'Objeto não é COFF x64'))
    parts,names,_=sections(obj,0)
    exdir=op+112+3*8; old_rva,old_size=unpack_from('<II',b,exdir)
    sec=next(s for s in ss[1:] if s['rva']<=old_rva and old_rva+old_size<=s['rva']+s['raw'])
    old_off=sec['pos']+old_rva-sec['rva']; old=bytes(b[old_off:old_off+old_size]); check(len(old)%12==0,tr('Invalid exception table', 'Tabela de exceções inválida'))
    base=u32(b,op+56)
    groups=[(b'.msfix',[b'.text'],0x60000020),(b'.msconst',[b'.rdata',b'.xdata',b'.pdata'],0x40000040),(b'.msvar',[b'.data',b'.bss'],0xc0000040)]
    for i,(name,types,flags) in enumerate(groups):
        pos=align(len(b),512); b.extend(bytes(pos-len(b)))
        for typ in types:
            for s in parts[1:]:
                if s['name']!=typ: continue
                b.extend(bytes(-len(b)%16))
                if typ==b'.pdata':
                    pack_into('<II',b,exdir,base+len(b)-pos,len(old)+s['raw']); b.extend(old)
                s['new']=len(b); s['rva']=base+len(b)-pos
                b.extend(obj[s['pos']:s['pos']+s['raw']] if s['pos'] else bytes(s['raw']))
        size=len(b)-pos; b.extend(bytes(-len(b)%512))
        pack_into('<8sIIIIIIHHI',b,header+i*40,name,size,base,len(b)-pos,pos,0,0,0,0,flags)
        field=op+(4 if i==0 else 8); pack_into('<I',b,field,u32(b,field)+len(b)-pos)
        base+=align(size,4096)
    pack_into('<H',b,pe+2,len(ss)-1+len(groups)); pack_into('<I',b,op+56,base); pack_into('<I',b,op+64,0)
    def resolve(i):
        name,idx,val=names[i]
        if idx==0: return ext[name]
        check(idx>0 and 'new' in parts[idx],tr('Unexpected COFF section', 'Seção COFF inesperada'))
        return parts[idx]['rva']+val
    for s in parts[1:]:
        if 'new' not in s: continue
        for i in range(s['num']):
            off,idx,typ=unpack_from('<IIH',obj,s['rel']+i*10); where=s['new']+off
            value=resolve(idx)+u32(b,where)
            if 4<=typ<=9: value-=s['rva']+off+typ
            else: check(typ==3,tr('Unsupported COFF relocation', 'Relocação COFF não suportada'))
            pack_into('<I',b,where,value&0xffffffff)
    new=next(resolve(i) for i,(name,idx,val) in names.items() if name=='memstream_import' and idx>0)
    # Replace only LEA r8, [rip+imports] passed to arm_process_open.
    rva=0x3d952; off=ss[1]['pos']+rva-ss[1]['rva']
    check(b[off:off+7]==b'\x4c\x8d\x05'+pack('<i',ext['imports']-rva-7),tr('Unexpected registration point', 'Ponto de registro inesperado'))
    pack_into('<i',b,off+3,new-rva-7)
    return kind,b

def main():
    p=argparse.ArgumentParser(description=tr(__doc__,'Aplica a correção de compatibilidade à beta 1.2.1.'))
    p.add_argument('folder', metavar=tr('GAME_DIR','PASTA_DO_JOGO'), help=tr('Folder containing version 1.2.1 Beta', 'Pasta da versão 1.2.1 Beta'))
    p.add_argument('--legacy-mod','--mod-antigo',dest='legacy_mod',action='store_true',help=tr('Apply to the pre-F7 mod', 'Aplicar ao Mod anterior ao F7'))
    a=p.parse_args()
    d=Path(a.folder).resolve(); src=d/('Payback 3.exe' if not a.legacy_mod else 'Payback 3 - Mod.exe')
    dest=d/('Payback 3 - Compat.exe' if not a.legacy_mod else 'Payback 3 - Mod Fix.exe')
    try:
        check(sha256((d/'libpayback3.so').read_bytes()).hexdigest()==LIB,tr('Unrecognized libpayback3.so', 'libpayback3.so desconhecida'))
        kind,data=patch(src.read_bytes(),(HERE/'memstream.obj').read_bytes())
        check(not dest.is_symlink(),tr('The destination is a symlink.', 'O destino é um link.'))
        if dest.exists(): check(dest.read_bytes()==data,tr('Destination differs. Existing file preserved.', 'O destino já existe e é diferente; não será sobrescrito'))
        else:
            with dest.open('xb') as f:f.write(data)
        print('OK:',kind,dest,sha256(data).hexdigest())
    except (OSError,ValueError,KeyError) as e: p.exit(1, tr('ERROR: ','ERRO: ')+str(e)+'\n')
if __name__=='__main__':main()
