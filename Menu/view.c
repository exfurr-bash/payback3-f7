// Windows 1.3 and 1.4 Beta. Keep the graphics settings and PC governor separate.
extern volatile U native_scale;
U f7_render_percent = 100;
float f7_scale(float pc, float requested){
    U native = native_scale;
    float result = native ? 1.0f : pc;
    if(pc_enabled){
        // The game's graphics settings live at 0x46642b8. During loading
        // the renderer also requests transient scales unrelated to the slider.
        U drs = VAL(U,0x46643d0), percent = VAL(U,0x46643d4);
        if(!drs && percent >= 25 && percent < 100)
            result = (float)percent * 0.01f;
        else if(drs && native && requested >= 0.25f && requested <= 1.0f)
            result = requested;
    }
    PUBLICAR(f7_render_percent,(U)(result * 100.0f + 0.5f));
    return result;
}

extern volatile U orbit_active, orbit_yaw, vehicle_look, vehicle_returning;
extern volatile U aim_down, aim_active, drive_fire, motion_reset;
#define TURN 5760u  // 16 units per degree
static Q view_car;
static U view_offset;

static int driving_view(Q actor){
    return actor && drive_actor==actor && orbit_active && !motion_reset &&
        !vehicle_returning && controle(actor)==CARRO;
}

static U heading(Q actor){
    return (VAL(short,actor+4) + 5760) % 5760;
}
// The port stores a world yaw. Carry the offset from the car's own heading
// across a turn, then let pc_directions apply fresh mouse and aiming input.
static void driving_input(U player, Q actor, unsigned char *input, int local){
    if(local && actor==view_car && driving_view(actor)){
        if(!aim_active && !aim_down && !drive_fire)
            orbit_yaw = (heading(actor) + view_offset) % TURN;
        vehicle_look = GetTickCount();
    }
    pc_directions(player,actor,input);
    if(player!=VAL(U,0x339efe0))return;
    view_car=0;
    if(local && driving_view(actor)){
        view_offset = (orbit_yaw + TURN - heading(actor)) % TURN;
        view_car=actor;
    }
}
static void center_view(Q actor,U now){
    if(driving_view(actor)){
        // Let the existing one-second return animation run to completion.
        view_car=0;
        vehicle_look=now-3000u;
    }
}
