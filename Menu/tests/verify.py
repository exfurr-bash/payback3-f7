"""Isolated Linux x64 test. Accepts one or more game directories."""
from pathlib import Path
from tempfile import TemporaryDirectory
from subprocess import run
from struct import unpack_from
import sys
base=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(base))
import build as m

def verify(folder):
    with TemporaryDirectory() as tmp:
        t=Path(tmp)
        for filename in ('libpayback3.so','Payback 3.exe'):
            (t/filename).symlink_to((folder/filename).resolve())
        m.install(t)
        b=(t/m.OUTPUT_NAME).read_bytes()
        if (folder/m.OUTPUT_NAME).exists():
            assert (folder/m.OUTPUT_NAME).read_bytes()==b
        pe=m.u32(b,60)+4
        sections,names,_=m.read_sections(b,pe)
        ext={n:sections[i]['rva']+v for n,i,v in names.values() if i>0}
        sec={s['name']:s for s in sections[1:]}
        code=sec[b'.mod']
        beta=ext['pc_directions']==0x2f940
        data=sec[b'.mconst']
        rva,n=unpack_from('<II',b,pe+20+112+24)
        assert n%12==0
        pos=data['pos']+rva-data['rva']
        previous_end=0
        for j in range(pos,pos+n,12):
            start,end,unwind=unpack_from('<III',b,j)
            assert previous_end<=start<end
            previous_end=end
            if start>=code['rva']:
                assert data['rva']<=unwind<rva
        def target(rva,size=5):
            i=sec[b'.text']['pos']+rva-sec[b'.text']['rva']
            return rva+size+unpack_from('<i',b,i+size-4)[0]
        if beta:assert code['rva']<=target(0x3d952,7)<data['rva']
        imports="""pc_directions __wrap_arm_call __imp_GetTickCount __imp_GetForegroundWindow
        __imp_GetModuleHandleW __imp_GetProcAddress window pc_enabled pc_modal fn_379bc4 fn_37e9d4
        wnd pc_cursor look_locked __imp_GetKeyState __imp_GetWindowRect __imp_GetCapture
        __imp_ReleaseCapture __imp_SetCapture __imp_SetCursor __imp_LoadCursorW __imp_fmaxf
        __imp_fminf __imp_fmaf __imp_floorf __imp_floor __imp_fma __imp_truncf __imp_ceilf
        fn_258020 fn_258504 fn_25962c fn_1ccb40 fn_259078 fn_466284 fn_467018 fn_291248
        fn_377eb0 fn_37e838 fn_25c340 fn_25c560 fn_37e91c __imp_getenv __imp___acrt_iob_func
        __imp_fflush __imp_fwrite stride_actor drive_actor walk_held sprint_held frames
        fn_3ffce0 fn_2b3344 fn_247d1c fn_2b5790 fn_25dea8 fn_2a3af4 fn_2e9dd4""".split()
        end={k:ext[k] for k in imports}
        for label,original,updated in [
            ('tornado',0x28e7b1,0x298cf1),('tiro',0x429ea5,0x464b85),
            ('impacto',0x2328fe,0x23ce3e),('batida',0x393932,0x3ce612),
            ('dano_area',0xbcc4dc,0x2cb15c),('dano_extra',0x3c2a84,0x3fd764)]:
            destination=target(updated if beta else original)
            assert code['rva']<=destination<data['rva']
            end[label]=destination
        end['constantes']=data['rva']
        assert target(0x10ba5b2 if beta else 0x1080d72,6)==code['rva']
        end.update(registro=0x3dfc5 if beta else 0x37711,ceu=0xa74d7a if beta else 0xa0aeba,
            entrada=0x25d936 if beta else 0x2533f6,moeda=code['rva'],mvar=sec[b'.mvar']['rva'],
            ler_saldo=0x4a697a if beta else 0x46bc9a,despesa=0x4a9f23 if beta else 0x46f243,
            corrida=target(0x30a2e if beta else 0x2b268,7),andar=target(0x30a1f if beta else 0x2b259,6))
        (t/'simbolos').write_text(''.join(f'{k} {0x140000000+v:x}\n' for k,v in end.items()))
        run(['gcc','-O2','-fPIE','-pie',str(base/'tests/harness.c'),'-o',str(t/'teste'),'-lm'],check=True)
        run([str(t/'teste')],cwd=t,check=True)
if __name__=='__main__':
    if not sys.argv[1:]:
        sys.exit('Provide the game directory for integration tests.')
    for arg in sys.argv[1:]:verify(Path(arg).resolve())
