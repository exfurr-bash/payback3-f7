// Controller mapping for the Windows 1.4 port. Pure input processing, also
// exercised by tests/gamepad.c without a window, XInput or a game installation.
enum {
    PAD_UP=1, PAD_DOWN=2, PAD_LEFT=4, PAD_RIGHT=8, PAD_START=16, PAD_BACK=32,
    PAD_LS=64, PAD_RS=128, PAD_LB=256, PAD_RB=512,
    PAD_A=4096, PAD_B=8192, PAD_X=16384, PAD_Y=32768, PAD_LT=65536, PAD_RT=131072
};
enum { PAD_IDLE, PAD_UI, PAD_FOOT, PAD_CAR, PAD_POINTER, PAD_POPUP, PAD_MAP };
// Action numbers are indices into the port's live bindings table.
enum {
    PAD_CLIMB=12, PAD_DESCEND, PAD_YAW_LEFT, PAD_YAW_RIGHT,
    PAD_STATION=16, PAD_SONG=18, PAD_RADIO=20, PAD_SPRINT=23, PAD_JUMP=25,
    PAD_FIRE, PAD_AIM, PAD_PREV, PAD_NEXT, PAD_USE, PAD_ENTER, PAD_SWAP,
    PAD_SPECIAL, PAD_HORN, PAD_RECRUIT, PAD_DISMISS, PAD_VIGILANTE=43,
    PAD_PAUSE, PAD_CLEAR, PAD_INSPECT, PAD_ZOOM_IN, PAD_ZOOM_OUT, PAD_FREE,
    PAD_MENU_UP=52, PAD_MENU_DOWN, PAD_MENU_LEFT, PAD_MENU_RIGHT, PAD_SELECT,
    PAD_CANCEL, PAD_DRIFT, PAD_CLICK, PAD_RIGHT_CLICK, PAD_ACTION_COUNT
};
#define PAD_BIT(i) (1ull<<(i))
typedef struct {
    U packet;
    W buttons;
    unsigned char lt,rt;
    short lx,ly,rx,ry;
} PadSample;
_Static_assert(sizeof(PadSample)==16,"XINPUT_STATE layout");
typedef struct {
    U dead, right_dead, threshold, speed, pointer, invert;
} PadSettings;
typedef struct {
    U mode, blocked, modifier, nav, next_repeat, tick, neutral;
    float frac_x,frac_y;
} PadState;
typedef struct {
    Q actions, motion;
    U menu, center, repeat;
    int dx,dy;
} PadFrame;
static int pad_abs(int v){return v<0?-v:v;}
static int pad_limit(int v,int low,int high){return v<low?low:v>high?high:v;}
static int pad_trigger(U v,U dead){
    return v>dead ? 1+(int)((v-dead-1)*254/(254-dead)) : 0;
}
// Radial dead zones retain the angle and normalize diagonal travel.
static void pad_stick(short sx,short sy,U dead,int *x,int *y){
    float a=(float)sx,b=(float)sy,r=__builtin_sqrtf(a*a+b*b);
    *x=*y=0;
    if(r<=dead)return;
    float gain=(r>32767?255.f:255.f*(r-dead)/(32767.f-dead))/r;
    *x=(int)(gain*a); *y=(int)(gain*b);
}
static int pad_delta(int axis,int radius,U speed,U dt,float *rem){
    if(!axis){*rem=0;return 0;}
    // Fractional pixels survive short frames. A low initial slope helps aiming.
    float px=*rem+(float)axis*(float)(radius+48)*(float)(speed*dt)/(255.f*303.f*1000.f);
    int n=(int)px; *rem=px-n;return n;
}
static U pad_direction(int x,int y,U buttons,U previous){
    if(buttons&PAD_UP)return PAD_UP;
    if(buttons&PAD_DOWN)return PAD_DOWN;
    if(buttons&PAD_LEFT)return PAD_LEFT;
    if(buttons&PAD_RIGHT)return PAD_RIGHT;
    int ax=pad_abs(x),ay=pad_abs(y),limit=previous?70:115;
    if(ax<limit && ay<limit)return 0;
    if(ay>=ax)return y>0?PAD_UP:PAD_DOWN;
    return x>0?PAD_RIGHT:PAD_LEFT;
}
static Q pad_motion(U mode,int x,int y,int lt,int rt){
    return (Q)(W)x | ((Q)(W)y<<16) | ((Q)lt<<32) | ((Q)rt<<40) | ((Q)mode<<48);
}
static int pad_x(Q m){return (short)m;}
static int pad_y(Q m){return (short)(m>>16);}
static int pad_lt(Q m){return (unsigned char)(m>>32);}
static int pad_rt(Q m){return (unsigned char)(m>>40);}
static U pad_mode(Q m){return (U)(m>>48);}
static U pad_mask(Q m){
    int x=pad_x(m),y=pad_y(m);
    if(pad_mode(m)==PAD_FOOT){
        // Use the nearest eight-way sector for the port's digital flags.
        int ax=pad_abs(x),ay=pad_abs(y);
        return (ax*100>ay*41?(x<0?1u:2u):0) | (ay*100>ax*41?(y>0?4u:8u):0);
    }
    if(pad_mode(m)!=PAD_CAR)return 0;
    U turn=x<0?1u:x>0?2u:0;
    return (turn<<4)|(turn<<PAD_YAW_LEFT)|(pad_rt(m)?64u:0)|(pad_lt(m)?128u:0)|
           (y>95?1u<<PAD_CLIMB:y< -95?1u<<PAD_DESCEND:0);
}
static void pad_frame(PadState *p,const PadSettings *cfg,const PadSample *v,U mode,U now,PadFrame *f){
    int x,y,rx,ry;
    pad_stick(v->lx,v->ly,cfg->dead,&x,&y);
    pad_stick(v->rx,v->ry,cfg->right_dead,&rx,&ry);
    int lt=pad_trigger(v->lt,cfg->threshold),rt=pad_trigger(v->rt,cfg->threshold);
    U buttons=v->buttons|(lt?PAD_LT:0)|(rt?PAD_RT:0),b=buttons;
    U dt=now-p->tick;
    p->tick=now;
    if(!p->mode){
        // A pad connected with a held trigger must not fire on its first poll.
        if(buttons||x||y||rx||ry)return;
    }
    if(mode!=p->mode){
        p->mode=mode;p->blocked=buttons;p->modifier=0;p->nav=0;
        p->neutral=!!(x||y);p->frac_x=p->frac_y=0;dt=0;
    }
    p->blocked&=buttons;
    b&=~p->blocked;
    if(p->neutral){
        if(!x&&!y)p->neutral=0;
        x=y=0;
    }
    if(dt>50)dt=50;
    int play=mode==PAD_FOOT||mode==PAD_CAR;
    int popup=mode==PAD_POPUP;
    if(!popup){
        int radius=(int)__builtin_sqrtf((float)(rx*rx+ry*ry));
        U speed=play?cfg->speed:cfg->pointer;
        if((mode==PAD_FOOT&&(b&PAD_LT))||(mode==PAD_CAR&&(b&PAD_LB)))speed=speed*55/100;
        f->dx=pad_delta(rx,radius,speed,dt,&p->frac_x);
        f->dy=pad_delta(play&&cfg->invert?ry:-ry,radius,speed,dt,&p->frac_y);
    }
#define BIND(bit,action) do { if(b&(bit))f->actions|=PAD_BIT(action); } while(0)
    if(!popup && (b&PAD_BACK)){
        if(!p->modifier)p->modifier=1;
        if(b&~PAD_BACK)p->modifier=2;
        BIND(PAD_START,PAD_FREE);
        BIND(PAD_LB,PAD_STATION); BIND(PAD_RB,PAD_SONG);
        BIND(PAD_LS,PAD_RADIO); BIND(PAD_RS,PAD_VIGILANTE);
        BIND(PAD_LT,PAD_SWAP); BIND(PAD_RT,PAD_SPECIAL);
        BIND(PAD_UP,35); BIND(PAD_RIGHT,36); BIND(PAD_DOWN,37); BIND(PAD_LEFT,38);
        BIND(PAD_A,39); BIND(PAD_B,40); BIND(PAD_X,41); BIND(PAD_Y,42);
        p->nav=0;
        return;
    }
    if(p->modifier){
        f->menu=p->modifier==1;
        p->modifier=0;
        p->blocked|=buttons;
        return;
    }
    if(play){
        f->motion=pad_motion(mode,x,y,b&PAD_LT?lt:0,b&PAD_RT?rt:0);
        BIND(PAD_START,PAD_PAUSE); BIND(PAD_X,PAD_USE); BIND(PAD_Y,PAD_ENTER);
        BIND(PAD_LS,PAD_SPRINT);
        BIND(PAD_LEFT,PAD_PREV); BIND(PAD_RIGHT,PAD_NEXT);
        if(mode==PAD_FOOT){
            BIND(PAD_A,PAD_JUMP); BIND(PAD_B,PAD_SWAP);
            BIND(PAD_LT,PAD_AIM); BIND(PAD_RT,PAD_FIRE);
            BIND(PAD_LB,PAD_PREV); BIND(PAD_RB,PAD_NEXT);
            BIND(PAD_UP,PAD_RECRUIT); BIND(PAD_DOWN,PAD_DISMISS);
            BIND(PAD_RS,PAD_SPECIAL);
        }else{
            BIND(PAD_A,PAD_DRIFT); BIND(PAD_B,PAD_SPECIAL);
            BIND(PAD_LB,PAD_AIM); BIND(PAD_RB,PAD_FIRE);
            BIND(PAD_UP,PAD_HORN); BIND(PAD_DOWN,PAD_SWAP);
            if(b&PAD_RS){f->center=1;p->blocked|=PAD_RS;}
        }
    }else{
        U nav=pad_direction(x,y,b,p->nav);
        if(nav && nav==p->nav && (int)(now-p->next_repeat)>=0){
            f->repeat=1;p->next_repeat=now+125;
        }
        if(nav!=p->nav){p->nav=nav;p->next_repeat=now+390;}
        if(nav)f->actions|=PAD_BIT(nav==PAD_UP?PAD_MENU_UP:nav==PAD_DOWN?PAD_MENU_DOWN:
                                   nav==PAD_LEFT?PAD_MENU_LEFT:PAD_MENU_RIGHT);
        if(popup){
            BIND(PAD_A,PAD_SELECT); BIND(PAD_B|PAD_BACK|PAD_START,PAD_CANCEL);
        }else{
            BIND(PAD_START|PAD_B,PAD_PAUSE);
            if(mode==PAD_POINTER){
                BIND(PAD_A,PAD_CLICK); BIND(PAD_X,PAD_SELECT);
            }else{
                BIND(PAD_A,PAD_SELECT); BIND(PAD_X,PAD_CLICK);
            }
            BIND(PAD_RT,PAD_CLICK); BIND(PAD_LT,mode==PAD_MAP?PAD_CLEAR:PAD_RIGHT_CLICK);
            BIND(PAD_Y,PAD_INSPECT);
            BIND(PAD_LB,PAD_ZOOM_OUT); BIND(PAD_RB,PAD_ZOOM_IN);
        }
    }
#undef BIND
}
