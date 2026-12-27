// Only the simulation thread touches the engine axes. The UI publishes one
// atomic stick/trigger snapshot and never reads a player or vehicle pointer.
extern volatile U key_mask;
extern float atan2f(float,float);
U mod_keys;
static Q pad_axes;
int pad_offset;
// The port computes the eight-way heading in eax relative to the camera in
// ebx. Keep its wrap, body turn, aiming and slope handling, changing only
// the angular error *before* smoothing. Leaf routine, no stack or ABI calls.
__attribute__((naked)) void pad_heading(void){
    __asm__("leal 11520(%rbx,%rax),%edx\n"
            "addl pad_offset(%rip),%edx\n"
            "retq");
}
static int pad_angle(Q m,U keys){
    if(pad_mode(m)!=PAD_FOOT || (keys&15))return 0;
    int x=pad_x(m),y=pad_y(m);
    if(!x&&!y)return 0;
    int dx=!!(mod_keys&2)-!!(mod_keys&1),dy=!!(mod_keys&4)-!!(mod_keys&8);
    float delta=atan2f((float)-x,(float)y)-atan2f((float)-dx,(float)dy);
    int angle=(int)(delta*916.73247f);
    return (angle+8640)%5760-2880;
}
static int pad_scale(int value,int amount){
    return value*amount/255;
}
static void pad_analog(Q m,Q actor,U keys){
    int x=pad_x(m),y=pad_y(m);
    if(pad_mode(m)==PAD_CAR && actor==drive_actor){
        // Respect the selected steering strength and the game's burnout (both
        // triggers). Aircraft use a separate heading and altitude calculation.
        if(x && !(keys&0x30)){
            int steer=VAL(int,0x338ff98);
            if(steer>=-256 && steer<=256)VAL(int,0x338ff98)=pad_scale(steer,pad_abs(x));
        }
        int power=pad_rt(m)-pad_lt(m);
        if(power && !(keys&0xc0) && (!pad_rt(m)||!pad_lt(m))){
            int gas=VAL(int,0x338ff90);
            if(gas==256||gas==-256)VAL(int,0x338ff90)=pad_scale(gas,pad_abs(power));
        }
    }
    if(pad_mode(m)!=PAD_FOOT || actor!=stride_actor || (keys&15) || (!x&&!y))return;
    int speed=VAL(int,0x338ff90),angle=VAL(int,0x9d00c8);
    if(speed>=0 || speed< -256 || angle<0 || angle>=5760)return;
    int radius=(int)__builtin_sqrtf((float)(x*x+y*y));
    VAL(int,0x338ff90)=pad_scale(speed,radius>255?255:radius);
}
