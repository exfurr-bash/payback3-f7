#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
typedef uint32_t U;
typedef uint64_t Q;
typedef uint16_t W;
#include "../gamepad.c"
static int gas_axis,steer_axis,heading;
static Q stride_actor=1,drive_actor=2;
#define VAL(t,address) (*(address==0x338ff90?&gas_axis:address==0x338ff98?&steer_axis:&heading))
#include "../gamepad_motion.c"

static PadState state;
static PadSettings config={7849,8689,30,960,1050,0};
static U now=0xfffffef0;
static PadFrame step(U mode,PadSample input,U elapsed){
    PadFrame f={0};
    now+=elapsed;
    pad_frame(&state,&config,&input,mode,now,&f);
    return f;
}
static PadFrame press(U mode,U b){
    return step(mode,(PadSample){.buttons=b},16);
}
int main(void){
    assert(pad_limit(-1,0,240)==0&&pad_limit(255,0,240)==240);
    PadFrame f;
    PadSample held={.rt=255,.ly=32000};
    f=step(PAD_UI,held,10);
    assert(!f.actions&&!f.motion&&!state.mode);
    press(PAD_UI,0);
    f=press(PAD_UI,PAD_A|PAD_DOWN);
    assert(f.actions==(PAD_BIT(PAD_SELECT)|PAD_BIT(PAD_MENU_DOWN))&&!f.repeat);
    assert(!step(PAD_UI,(PadSample){.buttons=PAD_DOWN},380).repeat);
    assert(step(PAD_UI,(PadSample){.buttons=PAD_DOWN},16).repeat);
    assert(!press(PAD_UI,PAD_DOWN).repeat);
    press(PAD_UI,0);
    f=step(PAD_UI,(PadSample){.lx=-32000,.rx=32767,.ry=-14000},16);
    assert(f.actions==PAD_BIT(PAD_MENU_LEFT)&&f.dx>0&&f.dy>0);
    press(PAD_MAP,0);
    f=step(PAD_MAP,(PadSample){.buttons=PAD_A|PAD_RB,.rt=255},16);
    assert(f.actions==(PAD_BIT(PAD_SELECT)|PAD_BIT(PAD_CLICK)|PAD_BIT(PAD_ZOOM_IN)));
    assert(step(PAD_MAP,(PadSample){.lt=170},16).actions==PAD_BIT(PAD_CLEAR));
    press(PAD_MAP,PAD_BACK);assert(press(PAD_MAP,0).menu);
    press(PAD_POPUP,0);
    assert(press(PAD_POPUP,PAD_B).actions==PAD_BIT(PAD_CANCEL));
    assert(press(PAD_POPUP,PAD_RIGHT).actions==PAD_BIT(PAD_MENU_RIGHT));
    press(PAD_FOOT,0);
    f=step(PAD_FOOT,(PadSample){.lx=5500,.ly=-5500,.rx=6000,.ry=6100,.rt=30},16);
    assert(!f.actions&&!pad_mask(f.motion)&&!f.dx&&!f.dy);
    f=step(PAD_FOOT,(PadSample){.lx=13000,.ly=25000,.rx=-32768,.ry=21000,
        .rt=240,.lt=40,.buttons=PAD_A|PAD_LS},16);
    assert(f.dx<0&&f.dy<0&&f.actions==(PAD_BIT(PAD_JUMP)|PAD_BIT(PAD_AIM)|
        PAD_BIT(PAD_FIRE)|PAD_BIT(PAD_SPRINT)));
    pad_axes=f.motion;
    mod_keys=pad_mask(pad_axes);assert(mod_keys==6);
    assert(pad_angle(pad_axes,0)>250&&pad_angle(pad_axes,0)<300);
    assert(!pad_angle(pad_axes,4));
    heading=480;gas_axis=-256;pad_analog(pad_axes,1,0);assert(gas_axis< -100&&gas_axis> -256);
    gas_axis=-256;pad_analog(pad_axes,1,1);assert(gas_axis==-256);
    assert(press(PAD_FOOT,PAD_BACK|PAD_START).actions==PAD_BIT(PAD_FREE));
    assert(!press(PAD_FOOT,0).menu);
    assert(press(PAD_FOOT,PAD_BACK|PAD_RB).actions==PAD_BIT(PAD_SONG));
    assert(!press(PAD_FOOT,PAD_RB).actions);
    assert(!press(PAD_FOOT,PAD_RB).actions);
    press(PAD_FOOT,0);
    assert(press(PAD_FOOT,PAD_RB).actions==PAD_BIT(PAD_NEXT));
    f=step(PAD_CAR,held,16); // never turn fire into gas_axis while changing seats
    assert(!f.actions&&!pad_mask(f.motion));
    press(PAD_CAR,0);
    f=step(PAD_CAR,(PadSample){.lx=-20000,.rt=142,.buttons=PAD_A|PAD_RS|PAD_RB},16);
    assert(f.center&&f.actions==(PAD_BIT(PAD_DRIFT)|PAD_BIT(PAD_FIRE)));
    assert(pad_mask(f.motion)==0x4050&&!press(PAD_CAR,PAD_RS).center);
    gas_axis=-256;steer_axis=-256;pad_analog(f.motion,2,0);
    assert(gas_axis>=-130&&gas_axis<=-124&&steer_axis< -100&&steer_axis> -160);
    gas_axis=256;steer_axis=256;pad_analog(f.motion,2,0xf0);assert(gas_axis==256&&steer_axis==256);
    assert(pad_mask(pad_motion(PAD_CAR,0,200,255,255))==0x10c0);
    assert(pad_mask(pad_motion(PAD_CAR,0,-200,255,0))==0x2080);
    config.invert=1;
    f=step(PAD_CAR,(PadSample){.ry=32767},1000);
    assert(f.dy>0&&f.dy<=49); // no camera leap after a stall
    state.mode=PAD_IDLE;
    assert(!step(PAD_FOOT,held,20).actions);
    press(PAD_FOOT,0);
    assert(step(PAD_FOOT,held,20).actions==PAD_BIT(PAD_FIRE));
    puts("OK: gamepad controls, dead zones, context changes, timing, analog motion and reconnect.");
}
