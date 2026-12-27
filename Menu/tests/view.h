// Exercise the linked scale selector, input wrapper and the port's real
// pc_camera. The keyboard/mouse sampler is stubbed by the common harness.
static int mouse_locked;
static void MS mouse_acquire(Q lock){
    assert(lock==buscar("mouse_lock") && !mouse_locked);
    mouse_locked=1;
}
static void MS mouse_release(Q lock){
    assert(lock==buscar("mouse_lock") && mouse_locked);
    mouse_locked=0;
}
static void test_view(int v14){
    #define PORT(key) V(U,buscar(#key))
    typedef float (MS *Scale)(float,float);
    Scale scale=(Scale)buscar("scale");
    PORT(scene_percent)=88;
    for(U native=0;native<=1;native++){
        PORT(native_scale)=native;
        V(U,0x46643d0)=0;
        for(U p=25;p<100;p++){
            V(U,0x46643d4)=p;
            assert(fabsf(scale(.88f,1.f)-p/100.f)<.00001f);
            assert(PORT(render_percent)==p && PORT(scene_percent)==88);
        }
        V(U,0x46643d4)=100;
        assert(scale(.88f,1.f)==(native?1.f:.88f));
        V(U,0x46643d0)=1;
        V(U,0x46643d4)=55;
        assert(scale(.88f,.78f)==(native?.78f:.88f));
        assert(scale(.88f,NAN)==(native?1.f:.88f));
        V(U,0x46643d0)=0;
        V(U,0x46643d4)=0;
        assert(scale(.88f,.1f)==(native?1.f:.88f));
    }
    puts("OK: Fixed 25-99% scene scale, native and adaptive modes, DRS and frame diagnostics.");

    const Q a=0x1a30000, camera=0x33a31b0;
    V(Q,buscar("drive_actor"))=a;
    V(Q,buscar("stride_actor"))=0;
    V(Q,a+0x18)=0x1a40000;
    V(uint8_t,0x1a40000+0x41)=0;
    V(uint8_t,a+0x7e4)=2;
    HP=V(short,a+0x602)=400;
    V(U,0x339efe0)=V(U,0x3038bdc)=0;
    V(U,0x9d03cc)=4320;
    PORT(orbit_active)=0;
    PORT(vehicle_look)=tick-3000;
    PASSO();
    assert(!PORT(orbit_active) && PORT(vehicle_look)==tick-3000);
    V(short,a+4)=5700;
    PORT(orbit_yaw)=340;
    PORT(orbit_pitch)=4510;
    PORT(orbit_active)=1;
    PASSO();
    // Keep a 400-unit offset through a wrap, a turn in each direction and
    // several times the original timeout. Render with the real PC routine.
    U headings[]={50,1600,480,5750};
    for(int i=0;i<4;i++){
        tick+=4000;
        V(short,a+4)=headings[i];
        PORT(look_tick)=tick;
        PASSO();
        assert(PORT(orbit_yaw)==(headings[i]+400)%5760);
        assert(PORT(vehicle_look)==tick);
        if(v14){
            // 1.4 returns two values through pointers. Pending mouse input
            // must affect this frame without being consumed or accumulated.
            Q yaw=0,pitch=0;
            typedef void (MS *Render)(Q,Q*,Q*);
            Render render=(Render)buscar("pc_camera");
            PORT(look_locked)=1;
            V(U,buscar("options")+0x64)=0;
            PORT(mouse_dx)=12;
            PORT(mouse_dy)=0;
            for(int j=0;j<2;j++){
                render(camera,&yaw,&pitch);
                assert(yaw==(4320+5760-PORT(orbit_yaw)+12)%5760 && pitch==4510);
                assert(!mouse_locked && PORT(mouse_dx)==12);
            }
            PORT(mouse_dx)=0;
        }else ((void (MS *)(Q))buscar("pc_camera"))(camera);
        assert(V(U,camera+0xec)==(4320+5760-PORT(orbit_yaw))%5760);
        assert(V(U,camera+0xf0)==4510);
    }
    PORT(aim_down)=1;
    V(short,a+4)=150;
    PASSO();
    assert(PORT(orbit_yaw)==390);
    PORT(aim_down)=0;
    V(short,a+4)=250;
    PASSO();
    assert(PORT(orbit_yaw)==490);
    clicar(105);
    PASSO();
    assert(tick-PORT(vehicle_look)>=3000);
    PORT(vehicle_returning)=1;
    tick+=100;
    PASSO();
    assert(tick-PORT(vehicle_look)>=3000);
    PORT(vehicle_returning)=0;
    PASSO();
    tick+=33;
    V(U,0x3038bdc)=2;
    V(short,a+4)=400;
    PASSO();
    assert(PORT(orbit_yaw)==490 && PORT(vehicle_look)!=tick);
    V(U,0x3038bdc)=0;
    V(Q,buscar("drive_actor"))=0;
    PASSO();
    assert(PORT(orbit_yaw)==490 && PORT(vehicle_look)!=tick);
    puts("OK: Vehicle camera, angle wrap, aiming, manual centering, online and exit guards.");
    #undef PORT
}
