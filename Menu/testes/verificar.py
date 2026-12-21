"""Isolated Linux x64 test. Accepts one or more game directories."""
from pathlib import Path
from tempfile import TemporaryDirectory
from subprocess import run
from struct import unpack_from
import sys
base=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(base))
import montar as m

def teste(pasta):
    with TemporaryDirectory() as tmp:
        t=Path(tmp)
        for arquivo in ('libpayback3.so','Payback 3.exe'):
            (t/arquivo).symlink_to((pasta/arquivo).resolve())
        m.instalar(t)
        b=(t/m.NOME).read_bytes()
        if (pasta/m.NOME).exists():
            assert (pasta/m.NOME).read_bytes()==b
        pe=m.u32(b,60)+4
        secoes,nomes,_=m.secoes(b,pe)
        ext={n:secoes[i]['rva']+v for n,i,v in nomes.values() if i>0}
        sec={s['nome']:s for s in secoes[1:]}
        codigo=sec[b'.mod']
        beta=ext['pc_directions']==0x2f940
        dados=sec[b'.mconst']
        rva,n=unpack_from('<II',b,pe+20+112+24)
        assert n%12==0
        pos=dados['pos']+rva-dados['rva']
        fim=0
        for j in range(pos,pos+n,12):
            ini,lic,unwind=unpack_from('<III',b,j)
            assert fim<=ini<lic
            fim=lic
            if ini>=codigo['rva']:
                assert dados['rva']<=unwind<rva
        def alvo(rva,tam=5):
            i=sec[b'.text']['pos']+rva-sec[b'.text']['rva']
            return rva+tam+unpack_from('<i',b,i+tam-4)[0]
        if beta:assert codigo['rva']<=alvo(0x3d952,7)<dados['rva']
        usados="""pc_directions __wrap_arm_call __imp_GetTickCount __imp_GetForegroundWindow
        __imp_GetModuleHandleW __imp_GetProcAddress window pc_enabled pc_modal fn_379bc4 fn_37e9d4
        wnd pc_cursor look_locked __imp_GetKeyState __imp_GetWindowRect __imp_GetCapture
        __imp_ReleaseCapture __imp_SetCapture __imp_SetCursor __imp_LoadCursorW __imp_fmaxf
        __imp_fminf __imp_fmaf __imp_floorf __imp_floor __imp_fma __imp_truncf __imp_ceilf
        fn_258020 fn_258504 fn_25962c fn_1ccb40 fn_259078 fn_466284 fn_467018 fn_291248
        fn_377eb0 fn_37e838 fn_25c340 fn_25c560 fn_37e91c __imp_getenv __imp___acrt_iob_func
        __imp_fflush __imp_fwrite stride_actor drive_actor walk_held sprint_held frames
        fn_3ffce0 fn_2b3344 fn_247d1c fn_2b5790 fn_25dea8 fn_2a3af4 fn_2e9dd4""".split()
        end={k:ext[k] for k in usados}
        for rotulo,original,novo in [
            ('tornado',0x28e7b1,0x298cf1),('tiro',0x429ea5,0x464b85),
            ('impacto',0x2328fe,0x23ce3e),('batida',0x393932,0x3ce612),
            ('dano_area',0xbcc4dc,0x2cb15c),('dano_extra',0x3c2a84,0x3fd764)]:
            destino=alvo(novo if beta else original)
            assert codigo['rva']<=destino<dados['rva']
            end[rotulo]=destino
        end['constantes']=dados['rva']
        assert alvo(0x10ba5b2 if beta else 0x1080d72,6)==codigo['rva']
        end.update(registro=0x3dfc5 if beta else 0x37711,ceu=0xa74d7a if beta else 0xa0aeba,
            entrada=0x25d936 if beta else 0x2533f6,moeda=codigo['rva'],mvar=sec[b'.mvar']['rva'],
            ler_saldo=0x4a697a if beta else 0x46bc9a,despesa=0x4a9f23 if beta else 0x46f243,
            corrida=alvo(0x30a2e if beta else 0x2b268,7),andar=alvo(0x30a1f if beta else 0x2b259,6))
        (t/'simbolos').write_text(''.join(f'{k} {0x140000000+v:x}\n' for k,v in end.items()))
        run(['gcc','-O2','-fPIE','-pie',str(base/'testes/ensaio.c'),'-o',str(t/'teste'),'-lm'],check=True)
        run([str(t/'teste')],cwd=t,check=True)
if __name__=='__main__':
    if not sys.argv[1:]:
        sys.exit('Provide the game directory for integration tests.')
    for arg in sys.argv[1:]:teste(Path(arg).resolve())
