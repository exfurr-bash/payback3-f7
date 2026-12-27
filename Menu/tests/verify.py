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
        version=m.BUILDS[m.sha256((folder/'Payback 3.exe').read_bytes()).hexdigest()]
        layout=m.LAYOUTS[version]
        build_index=('original', '1.2.1 Beta', '1.3 Beta', '1.4 Beta').index(version)
        v14=version=='1.4 Beta'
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
        if v14:
            assert code['rva']<=target(0x34e6d)<data['rva']
            assert sec[b'.mvar']['rva']<=target(0x32db1,6)<sec[b'.mvar']['rva']+sec[b'.mvar']['size']
            assert b'XInputGetState\0' in b[data['pos']:data['pos']+data['size']]
        if version=='1.2.1 Beta':
            assert code['rva']<=target(0x3d952,7)<data['rva']
        elif version in m.VIEW_LAYOUTS:
            # Check the text actually passed to DrawTextW, not just its presence.
            label=target(ext['credit_proc']+0x14d,7)
            credit='Ported by HalkPorts.games (+ tweaked and modded by exfurr)\0'.encode('utf-16le')
            assert data['rva']<=label and label+len(credit)<=data['rva']+data['size']
            at=data['pos']+label-data['rva']
            assert b[at:at+len(credit)]==credit
            assert code['rva']<=target(ext['startup_credit']+0x231,6)<data['rva']
            # Keep the native save implementation registered in wmain.
            site,callback=(0x46a58,0x20830) if v14 else (0x422af,0x1e430)
            assert target(site,7)==callback
            # Both photo buttons, in SDR and HDR, use one local writer.
            sites=(0x653525,0x653395,0x65324e,0x6530ce) if v14 else (0x5e94e5,0x5e9355,0x5e920e,0x5e908e)
            photo=target(sites[0])
            assert code['rva']<=photo<data['rva']
            assert all(target(site)==photo for site in sites[1:])
        imports="""pc_directions __wrap_arm_call __imp_GetTickCount __imp_GetForegroundWindow
        __imp_GetModuleHandleW __imp_GetProcAddress window pc_enabled pc_modal fn_379bc4 fn_37e9d4
        wnd pc_cursor look_locked __imp_GetKeyState __imp_GetWindowRect __imp_GetCapture
        __imp_ReleaseCapture __imp_SetCapture __imp_SetCursor __imp_LoadCursorW __imp_fmaxf
        __imp_fminf __imp_fmaf __imp_floorf __imp_floor __imp_fma __imp_truncf __imp_ceilf
        fn_258020 fn_258504 fn_25962c fn_1ccb40 fn_259078 fn_466284 fn_467018 fn_291248
        fn_2885b4 fn_28871c fn_288948 fn_377eb0 fn_37e838 fn_25c340 fn_25c560 fn_37e91c __imp_getenv __imp___acrt_iob_func
        __imp_fflush __imp_fwrite stride_actor drive_actor walk_held sprint_held frames
        fn_3ffce0 fn_2b3344 fn_247d1c fn_2b5790 fn_25dea8 fn_2a3af4 fn_2e9dd4""".split()
        end={k:ext[k] for k in imports}
        if v14:
            for name in ('__imp_AcquireSRWLockExclusive','__imp_ReleaseSRWLockExclusive',
                         'mouse_dx','mouse_dy','mouse_lock','options'):
                end[name]=ext[name]
        if version in m.VIEW_LAYOUTS:
            scale=target(0x19fa8 if v14 else 0x18228)
            assert code['rva']<=scale<data['rva']
            percent=target(0xb5bc if v14 else 0xa8d4,6)
            assert percent==target(0xbe30 if v14 else 0xb0c5,6) and percent!=ext['scene_percent']
            assert sec[b'.mvar']['rva']<=percent<sec[b'.mvar']['rva']+sec[b'.mvar']['size']
            end.update(scale=scale,render_percent=percent)
            for name in ('native_scale scene_percent orbit_active orbit_yaw orbit_pitch '
                         'vehicle_look vehicle_returning aim_down aim_active drive_fire '
                         'motion_reset look_tick pc_camera').split():
                end[name]=ext[name]
        for label,*sites in [
            ('tornado',0x28e7b1,0x298cf1,0x2fc9b8,0x301618),('tiro',0x429ea5,0x464b85,0x50f585,0x5795a5),
            ('impacto',0x2328fe,0x23ce3e,0x2a0b3e,0x2a577e),('batida',0x393932,0x3ce612,0x4322e2,0x436f22),
            ('dano_area',0xbcc4dc,0x2cb15c,0x32ee1c,0x333a7c),('dano_extra',0x3c2a84,0x3fd764,0x461464,0x4660a4)]:
            destination=target(sites[build_index])
            assert code['rva']<=destination<data['rva']
            end[label]=destination
        end['constantes']=data['rva']
        assert target(0x1080d72+layout.tornado_shift,6)==code['rva']
        # The old balance and purchase hooks must be gone. The native
        # branches themselves remain in charge of both operations.
        assert target((0x46bc9a,0x4a697a,0x55137a,0x5bb39a)[build_index])==ext['__wrap_arm_call']
        assert target((0x46f243,0x4a9f23,0x554923,0x5be963)[build_index])==ext['__wrap_arm_call']
        readers={}
        for symbol, offset, registers in m.coin_reads(version):
            reader=target(ext[symbol]+offset)
            assert code['rva']<=reader<data['rva']
            assert readers.setdefault(registers,reader)==reader
            # The fallback must perform exactly the original byte read.
            at=code['pos']+reader-code['rva']
            assert m.coin_load(registers)+bytes.fromhex('9d c3') in b[at:at+64]
        assert len(set(readers.values()))==len(readers)
        end.update(registro=layout.window,ceu=0xa0aeba+layout.weather_shift,
            entrada=layout.directions,codigo=code['rva'],mvar=sec[b'.mvar']['rva'],
            corrida=target(layout.sprint[0],7),andar=target(layout.walk[0],7 if v14 else 6))
        (t/'simbolos').write_text(''.join(f'{k} {0x140000000+v:x}\n' for k,v in end.items()))
        run(['gcc','-O2','-fPIE','-pie',str(base/'tests/harness.c'),'-o',str(t/'teste'),'-lm'],check=True)
        run([str(t/'teste'),version],cwd=t,check=True)
if __name__=='__main__':
    if not sys.argv[1:]:
        sys.exit('Provide the game directory for integration tests.')
    for arg in sys.argv[1:]:verify(Path(arg).resolve())
