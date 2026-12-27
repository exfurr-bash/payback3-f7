// Poll on the window thread, including TrackPopupMenu's nested message loop.
// All button messages target this game's own window. No global input hooks.
extern Handle LoadLibraryExW(const W *,Handle,U);
extern int FreeLibrary(Handle);
extern Q SetTimer(Handle,Q,U,void (*)(Handle,U,Q,U));
extern int KillTimer(Handle,Q);
extern int PostMessageW(Handle,U,Q,Q);
extern U MapVirtualKeyW(U,U);
extern int GetCursorPos(int *),SetCursorPos(int,int),ScreenToClient(Handle,int *),
           ClientToScreen(Handle,int *),GetClientRect(Handle,int *);
extern void AcquireSRWLockExclusive(Q *), ReleaseSRWLockExclusive(Q *);
extern Q mouse_lock;
extern volatile int mouse_dx,mouse_dy;
extern volatile U bindings[],look_tick,look_free,chat_seen;
extern const U bind_default[];
extern int map_active(void);
typedef U (*PadRead)(U,PadSample *);
static PadRead pad_read;
static PadState pad_state;
static U pad_started,pad_next_scan,pad_busy;
static Q pad_held;
static unsigned char pad_keys[256],pad_real[256];

static void pad_log(const char *what,U n){
    if(!LER(detalhar))return;
    Linha l;l.n=0;
    texto(&l,"[PB3] XInput ");texto(&l,what);campo(&l," ",n);letra(&l,'\n');
    Handle err=__acrt_iob_func(2);
    if(err){fwrite(l.b,1,l.n,err);fflush(err);}
}
static U pad_binding(U i,int popup){
    if(i==PAD_CLICK)return 1;
    if(i==PAD_RIGHT_CLICK)return 2;
    if(popup)return i==PAD_CANCEL?27:bind_default[i];
    U v=bindings[i];
    return v?v:bind_default[i];
}
static Q pad_point(Handle h,int x,int y){
    int p[2]={0,0},r[4];
    if(!GetCursorPos(p)||!ScreenToClient(h,p))return 0;
    if((x||y)&&GetClientRect(h,r)&&r[2]>0&&r[3]>0){
        p[0]=pad_limit(p[0]+x,0,r[2]-1);
        p[1]=pad_limit(p[1]+y,0,r[3]-1);
        if(ClientToScreen(h,p))SetCursorPos(p[0],p[1]);
        return 0;
    }
    return (W)p[0]|((Q)(W)p[1]<<16);
}
static void pad_send(Handle h,U key,int down,int popup){
    if(key==1||key==2||key==4||key==5||key==6){
        U msg=key==1?0x201:key==2?0x204:key==4?0x207:0x20b;
        U flags=key==1?1:key==2?2:key==4?16:key==5?32:64;
        wnd(h,msg+!down,(down?flags:0)|(key>=5?(key-4)<<16:0),pad_point(h,0,0));
    }else{
        Q info=1u|(MapVirtualKeyW(key,0)<<16)|(down?0:0xc0000000u);
        if(key>=0x21&&key<=0x2e)info|=1u<<24;
        if(popup){
            // A menu consumes WM_KEYDOWN, not the game's normal input path.
            if(down)PostMessageW(h,0x100,key,info);
        }else wnd(h,down?0x100:0x101,key,info);
    }
}
static void pad_buttons(Handle h,Q wanted,U mode,U repeat){
    int popup=mode==PAD_POPUP;
    if(!repeat&&pad_held==wanted)return;
    unsigned char keys[256];
    for(U k=0;k<256;k++)keys[k]=0;
    for(U i=0;i<PAD_ACTION_COUNT;i++)if(wanted&PAD_BIT(i)){
        U key=pad_binding(i,popup);
        if(key && key<256)keys[key]=1;
    }
    for(U k=1;k<256;k++)if(pad_keys[k]&&!keys[k]){
        pad_keys[k]=0;
        if(!pad_real[k]&&!popup)pad_send(h,k,0,0);
    }
    for(U k=1;k<256;k++)if(keys[k]&&(!pad_keys[k]||repeat)){
        if(pad_keys[k]){
            U nav=PAD_MENU_UP;
            while(nav<=PAD_MENU_RIGHT && (!(wanted&PAD_BIT(nav)) || pad_binding(nav,popup)!=k))nav++;
            if(nav>PAD_MENU_RIGHT)continue;
        }
        if(!pad_real[k]){
            if(pad_keys[k]&&!popup)pad_send(h,k,0,0);
            pad_send(h,k,1,popup);
        }
        pad_keys[k]=1;
    }
    pad_held=wanted;
}
static void pad_reset(Handle h){
    PUBLICAR(pad_axes,0);
    pad_buttons(h,0,pad_state.mode,0);
    pad_state.mode=PAD_IDLE;
}
static U pad_context(void){
    if(menu_aberto)return PAD_POPUP;
    U chat=chat_seen;
    if(!pc_enabled || pc_modal || (chat && GetTickCount()-chat<1000))return PAD_UI;
    if(map_active())return PAD_MAP;
    if(look_free)return PAD_POINTER;
    U tick=look_tick;
    // Read the clock after the simulation timestamp. A new frame can land
    // during the XInput call, even if the two threads differ by only 1 ms.
    if(!tick || GetTickCount()-tick>=750)return PAD_UI;
    return drive_actor?PAD_CAR:PAD_FOOT;
}
static void pad_poll(Handle h,U now){
    if(GetForegroundWindow()!=h){
        if(pad_state.mode)pad_reset(h);
        return;
    }
    PadSample v;
    if(!pad_slot){
        if(pad_next_scan && (int)(now-pad_next_scan)<0)return;
        pad_next_scan=now+1000;
        for(U i=0;i<4;i++)if(!pad_read(i,&v)){
            pad_slot=i+1;
            pad_log(TR("connected, player","conectado, jogador"),pad_slot);
            break;
        }
        if(!pad_slot)return;
    }else if(pad_read(pad_slot-1,&v)){
        pad_log(TR("disconnected, player","desconectado, jogador"),pad_slot);
        pad_slot=0;pad_next_scan=now+250;pad_reset(h);return;
    }
    U mode=pad_context();
    now=GetTickCount();
    if(mode!=pad_state.mode&&pad_state.mode){
        pad_buttons(h,0,pad_state.mode,0);
        static const char en[][16]={"","menus","on foot","vehicle","pointer","F7","map"};
        static const char pt[][16]={"","menus","a pé","veículo","cursor","F7","mapa"};
        pad_log(TR(en[mode],pt[mode]),pad_slot);
    }
    PadFrame f={0};
    pad_frame(&pad_state,&pad_cfg,&v,mode,now,&f);
    PUBLICAR(pad_axes,f.motion);
    pad_buttons(h,f.actions,mode,f.repeat);
    if(f.menu)PostMessageW(h,0x100,F7,1);
    if(f.center && !LER(em_rede))selecionar(105);
    if(f.dx||f.dy){
        if(mode==PAD_FOOT||mode==PAD_CAR){
            AcquireSRWLockExclusive(&mouse_lock);
            mouse_dx+=f.dx; mouse_dy+=f.dy;
            ReleaseSRWLockExclusive(&mouse_lock);
        }else if(!menu_aberto && GetForegroundWindow()==h)pad_point(h,f.dx,f.dy);
    }
}
static void pad_event(Handle h,U message,Q id,U time){
    (void)message;(void)time;
    if(!h||window!=h||id!=pad_timer||pad_busy)return;
    pad_busy=1;
    pad_poll(h,GetTickCount());
    pad_busy=0;
}
static U pad_option(const char *name,int value,int low,int high){
    return (U)pad_limit(ler_ini?(int)ler_ini("Gamepad",name,value,PERFIL):value,low,high);
}
static void pad_start(Handle h){
    pad_started=1;
    if(!pad_option("Enabled",1,0,1))return;
    pad_cfg.dead=pad_option("LeftDeadzone",7849,0,30000);
    pad_cfg.right_dead=pad_option("RightDeadzone",8689,0,30000);
    pad_cfg.threshold=pad_option("TriggerThreshold",30,0,240);
    pad_cfg.speed=pad_option("LookSpeed",960,50,5000);
    pad_cfg.pointer=pad_option("CursorSpeed",1050,50,5000);
    pad_cfg.invert=pad_option("InvertY",0,0,1);
    static const W dlls[][20]={L"xinput1_4.dll",L"xinput1_3.dll",L"xinput9_1_0.dll"};
    for(U i=0;i<3;i++){
        Handle lib=LoadLibraryExW(dlls[i],0,0x800); // LOAD_LIBRARY_SEARCH_SYSTEM32
        if(!lib)continue;
        pad_read=(PadRead)GetProcAddress(lib,"XInputGetState");
        if(pad_read){
            pad_timer=(U)SetTimer(h,0x504233,12,pad_event);
            if(pad_timer)return;
        }
        FreeLibrary(lib);
    }
    pad_log(TR("unavailable","indisponível"),0);
}
static int pad_window(Handle h,U msg,Q key){
    if(!pad_started && (msg==0x18||msg==0xf) && LER(pronto)==2)pad_start(h);
    if(!pad_timer)return 0;
    if(msg==8 || msg==0x10 || msg==2 || (msg==0x1c&&!key)){
        pad_reset(h);
        for(U i=0;i<256;i++)pad_real[i]=0;
        if(msg==2){KillTimer(h,pad_timer);pad_timer=0;}
    }
    if(menu_aberto)return 0;
    // If the same key is held on two devices, the last release wins.
    int down=msg==0x100;
    if(msg!=0x100 && msg!=0x101){
        if(msg==0x201||msg==0x202)key=1;
        else if(msg==0x204||msg==0x205)key=2;
        else if(msg==0x207||msg==0x208)key=4;
        else if(msg==0x20b||msg==0x20c)key=(key>>16)==1?5:6;
        else return 0;
        down=msg&1;
    }
    if(key>=256 || key==F7)return 0;
    pad_real[key]=(unsigned char)down;
    return pad_keys[key];
}
