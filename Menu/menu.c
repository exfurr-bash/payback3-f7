// Local extension for the supported x64 port builds.
typedef unsigned int U;
typedef unsigned long long Q;
typedef unsigned short W;
typedef void *Handle;
#define VAL(tipo, endereco) (*(volatile tipo *)(Q)(endereco))

extern Q __wrap_arm_call(Q *, Q);
extern volatile U pc_modal;
extern Handle volatile window;
extern U GetTickCount(void);
extern Handle GetForegroundWindow(void);
extern Handle GetModuleHandleW(const W *);
extern void *GetProcAddress(Handle, const char *);

extern Q wnd(Handle, U, Q, Q);
extern void pc_cursor(Handle, int);
extern volatile int look_locked;
extern int GetWindowRect(Handle, int *);
extern Handle GetCapture(void);
extern short GetKeyState(int);
extern int ReleaseCapture(void);
extern Handle SetCapture(Handle);
extern Handle LoadCursorW(Handle, const W *);
extern Handle SetCursor(Handle);
typedef Handle (*CriarMenu)(void);
typedef int (*Adicionar)(Handle,U,Q,const W *);
typedef int (*Destruir)(Handle);
typedef U (*Mostrar)(Handle,U,int,int,Handle,void *);
typedef int (*Avisar)(Handle,const W *,const W *,U);
#define LER(a) __atomic_load_n(&(a),__ATOMIC_ACQUIRE)
#define PUBLICAR(a,v) __atomic_store_n(&(a),(v),__ATOMIC_RELEASE)
#define CICLO 10368000u
#define HORA 432000u
#define RELOGIO VAL(U,0x9d00f8)
#define REDE VAL(U,0x3038bdc)
#define MARCA(x) ((x)?8u:0u)
#define SUBMENU 16u
#define LINHA 0x800u
#define TITULO 3u
#define F7 0x76u

// One shared value for the window and the simulation.
// Bits 0..7 weather, 8..15 time, 16..23 event, 32..63 start time in ms.
static Q escolha;
static U em_rede, menu_aberto;
U saldo_normal, pronto;

#ifdef BETA
#include "memstream.c"
#endif
extern void pc_directions(U, Q, unsigned char *);
extern volatile U frames, pc_enabled, sprint_held, walk_held;
extern volatile Q drive_actor, stride_actor;
extern Handle __acrt_iob_func(U);
extern Q fwrite(const void *,Q,Q,Handle);
extern int fflush(Handle);
extern char *getenv(const char *);

#define TROCAR(a,v) __atomic_exchange_n(&(a),(v),__ATOMIC_ACQ_REL)
#define PE 1u
#define CARRO 2u
#define AMMO 4u
#define ANDAR 8u
#define CORRER 16u
#define REGEN 32u
#define OFICINA 64u
#define GOD 128u
#define BLINDADO 256u
#define RAPIDO 512u
#define HITKILL 1024u
#define TURBO 2048u
#define VELOZ 4096u
#define DOBRO 8192u
#define JOGADOR VAL(U,0x339efe0)
#define TORNADO VAL(unsigned char,0x48a4000)
#define CONTAGEM VAL(int,0x9d4374)
#define PREVISAO VAL(int,0x48a3ff4)
#define TIPO(a) VAL(unsigned char,VAL(Q,(a)+0x18)+0x41)
#define VIDA(a) VAL(short,(a)+0x600)
#define MUNICAO(a,i) VAL(short,(a)+0x608+(i)*2)
#define QUARTO (HORA/4)
static U ajustes, detalhar, fps, ultimo_ceu, natural_ceu;
static Q situacao, pedido;
static Q solicitar_tornado;
static U tornado_ativo, bloqueios, explosoes, acertos, impulsos, turbo_shift, recargas, passos;
static U origem, ultima_amostra, quadros, ultimo_log;
U mod_correr, mod_andar;
static const U duracoes[]={0,90000,180000,120000,180000,120000,150000};
static const U horas[]={0,6*HORA,9*HORA,12*HORA,17*HORA+HORA*3/4,19*HORA,0};
static U evento(Q v) { return (U)(v>>16)&255; }
static U decorrido(Q v,U agora) { return agora-(U)(v>>32); }
static U minuto(U h) {return (h%CICLO)/(HORA/60);}
static U hora_marcada(U t) {return t<7 ? horas[t] : (t-7)*QUARTO;}
static U tipo(Q s, U agora) {return s && decorrido(s,agora)<1500 ? (U)s&3 : 0;}
static U pontos(Q s){return ((U)s>>2)&32767;}
static U limite(Q s){return ((U)s>>17)&32767;}

static U portuguese;
#define TR(en,pt) (LER(portuguese) ? (pt) : (en))
#include "preferences.c"

// Fixed UTF-16 arrays avoid absolute pointers in the embedded COFF data.
typedef struct {U id; W en[52], pt[52];} Opcao;
static const Opcao opcoes[]={
    {10,L"Automatic",L"Automático"},
    {11,L"Clear skies",L"Sol e céu limpo"},
    {12,L"Cloudy",L"Nublado"},
    {13,L"Drizzle",L"Garoa"},
    {14,L"Rain",L"Chuva"},
    {15,L"Thunderstorm",L"Tempestade"},
    {16,L"Fog",L"Neblina"},
    {17,L"Partly cloudy",L"Poucas nuvens"},
    {18,L"Start a tornado",L"Iniciar tornado"},
    {20,L"Natural cycle",L"Ciclo natural"},
    {21,L"06:00   Dawn",L"06h00   Amanhecer"},
    {22,L"09:00   Morning",L"09h00   Manhã"},
    {23,L"12:00   Noon",L"12h00   Meio-dia"},
    {24,L"17:45   Late afternoon",L"17h45   Fim de tarde"},
    {25,L"19:00   Dusk",L"19h00   Anoitecer"},
    {26,L"00:00   Midnight",L"00h00   Meia-noite"},
    {27,L"Freeze time at the current quarter hour",L"Fixar hora atual (blocos de 15 min)"},
    {28,L"Back 15 minutes",L"Voltar 15 min"},
    {29,L"Forward 15 minutes",L"Avançar 15 min"},
    {30,L"Stop event",L"Parar evento"},
    {31,L"Summer rain   (90 s)",L"Chuva de verão   (90 s)"},
    {32,L"Midnight storm   (3 min)",L"Temporal à meia-noite   (3 min)"},
    {33,L"Sunrise   (2 min)",L"Nascer do sol   (2 min)"},
    {34,L"A day in three minutes   (3 min)",L"Um dia em três minutos   (3 min)"},
    {35,L"Sunset   (2 min)",L"Pôr do sol   (2 min)"},
    {36,L"Foggy morning   (2 min 30 s)",L"Madrugada com neblina   (2 min 30 s)"},
    {40,L"Reset weather and time\tCtrl + F7",L"Restaurar clima e hora\tCtrl + F7"},
    {41,L"Close\tEsc",L"Fechar\tEsc"},
    {42,L"Infinite coins",L"Moedas infinitas"},
    {43,L"Disable all mods",L"Desativar todos os mods"},
    {44,L"Back 1 hour",L"Voltar 1 hora"},
    {45,L"Forward 1 hour",L"Avançar 1 hora"},
    {50,L"Heal now",L"Curar agora"},
    {51,L"Keep health full",L"Manter vida cheia"},
    {52,L"Regenerate 5 HP per second",L"Regenerar 5 pontos por segundo"},
    {53,L"Refill nonempty ammo reserves",L"Repor reservas não vazias"},
    {54,L"Keep ammo full",L"Manter munição cheia"},
    {55,L"Repair now",L"Reparar agora"},
    {56,L"Keep vehicle health full",L"Manter resistência cheia"},
    {57,L"Repair gradually",L"Reparar aos poucos"},
    {60,L"Normal pace",L"Ritmo normal"},
    {61,L"Always run",L"Sempre correr"},
    {62,L"Always walk",L"Sempre caminhar"},
    {70,L"Print status to the terminal",L"Mostrar estado no terminal"},
    {71,L"Log status every 3 seconds",L"Relatório a cada 3 segundos"},
    {80,L"Give all weapons",L"Dar todas as armas"},
    {81,L"No weapon cooldown",L"Sem intervalo entre disparos"},
    {82,L"One-hit kills",L"Hitkill nos disparos"},
    {83,L"God mode on foot",L"God mode a pé"},
    {84,L"Vehicle god mode",L"God mode do veículo"},
    {85,L"Super speed   (hold Shift)",L"Supervelocidade   (segure Shift)"},
    {86,L"Normal speed",L"Velocidade normal"},
    {87,L"1.5× speed",L"Velocidade 1,5×"},
    {88,L"2× speed",L"Velocidade 2×"},
    {90,L"Quick help • heal or repair",L"Socorro • curar ou reparar"},
    {91,L"Brake now",L"Frear agora"},
    {92,L"God mode on foot and in vehicles",L"God mode a pé e no veículo"},
    {93,L"Impact protection",L"Proteção contra impactos"},
    {94,L"Repair on entry",L"Reparar ao entrar"},
    {95,L"Restore weapons on respawn",L"Recuperar armas ao renascer"},
    {96,L"Continuous ammo",L"Munição contínua"},
    {97,L"Stock acceleration",L"Aceleração original"},
    {98,L"1.5× acceleration",L"Aceleração 1,5×"},
    {99,L"2× acceleration",L"Aceleração 2×"},
    {100,L"3× acceleration",L"Aceleração 3×"},
    {101,L"Protect the nearest person",L"Proteger pessoa mais próxima"},
    {102,L"Protect the current or nearest vehicle",L"Proteger veículo atual ou próximo"},
    {103,L"End all escorts",L"Encerrar todas as escoltas"},
    {212,L"No eligible target nearby",L"Nenhum alvo elegível por perto"},
    {213,L"This target is already protected",L"Este alvo já está protegido"},
    {214,L"Escort full • up to 6 targets",L"Escolta cheia • até 6 alvos"},
    {215,L"Person added to escort",L"Pessoa adicionada à escolta"},
    {216,L"Vehicle added to escort",L"Veículo adicionado à escolta"},
    {104,L"Try to flip the vehicle upright",L"Tentar desvirar o veículo"},
#ifdef MODERN_PORT
    {105,L"Center vehicle camera",L"Centralizar câmera do veículo"},
#endif
    {217,L"Vehicle is already upright",L"O veículo já está em pé"},
    {218,L"Stop the vehicle before flipping it",L"Pare o veículo para desvirar"},
    {219,L"Turning the vehicle upright…",L"Reposicionando sobre as rodas…"},
    {220,L"Vehicle is back on its wheels",L"Veículo de volta às rodas"},
    {221,L"Could not flip the vehicle here",L"Não foi possível desvirar aqui"},
    {120,L"Weapon 05 • 250",L"Arma 05 • 250"},
    {121,L"Weapon 01 • 100",L"Arma 01 • 100"},
    {122,L"Weapon 02 • 500",L"Arma 02 • 500"},
    {123,L"Weapon 03 • 100",L"Arma 03 • 100"},
    {124,L"Weapon 04 • 500",L"Arma 04 • 500"},
    {125,L"Weapon 14 • 50",L"Arma 14 • 50"},
    {126,L"Weapon 100 • 5",L"Arma 100 • 5"},
    {127,L"Weapon 101 • 4800",L"Arma 101 • 4800"},
    {128,L"Weapon 13 • 100",L"Arma 13 • 100"},
    {129,L"Weapon 104 • 50",L"Arma 104 • 50"},
    {130,L"Weapon 105 • 400",L"Arma 105 • 400"},
    {140,L"Reset player settings",L"Restaurar jogador"},
    {141,L"Reset weapon settings",L"Restaurar armas"},
    {142,L"Reset vehicle settings",L"Restaurar veículo"},
    {143,L"Reset shortcuts",L"Restaurar atalhos"},
    {144,L"Cancel pending requests",L"Cancelar pedidos pendentes"},
    {145,L"Keep F7 open after each action",L"Manter F7 aberto após cada ação"},
    {158,L"Cancel assignment",L"Cancelar associação"},
    {159,L"Remove this shortcut",L"Remover este atalho"},
    {200,L"This action needs local control",L"Sem controle local para esta ação"},
    {201,L"Request expired • try again",L"Pedido expirou • tente novamente"},
    {202,L"Applied",L"Aplicado"},
    {203,L"Shortcut assigned",L"Atalho atribuído"},
    {204,L"Shortcut removed",L"Atalho removido"},
    {205,L"No changes needed",L"Sem alteração necessária"},
    {206,L"Ammo added • switch weapons manually",L"Munição entregue • troque de arma"},
    {207,L"Inventory restored",L"Inventário recuperado"},
    {208,L"Vehicle repaired on entry",L"Reparo ao entrar aplicado"},
    {209,L"Weapon equipped",L"Seleção de arma concluída"},
    {210,L"Request canceled • control changed",L"Pedido cancelado • controle mudou"},
    {211,L"Action pending • please wait",L"Ação pendente • aguarde um instante"},
    {0,L"",L""},
};
static const W *nome(U id) {
    const Opcao *p=opcoes;
    while(p->id && p->id!=id) ++p;
    return TR(p->en,p->pt);
}
typedef struct {char b[896]; U n;} Linha;
static void letra(Linha *l,char x) {if(l->n<sizeof l->b-1) l->b[l->n++]=x;}
static void texto(Linha *l,const char *s){while(*s) letra(l,*s++);}
static void titulo(Linha *l,U id){
    const W *s=nome(id);
    for(;*s && *s!=9;s++){
        if(*s<128) letra(l,(char)*s);
        else if(*s<2048){letra(l,(char)(192|(*s>>6)));letra(l,(char)(128|(*s&63)));}
        else {letra(l,(char)(224|(*s>>12)));letra(l,(char)(128|((*s>>6)&63)));letra(l,(char)(128|(*s&63)));}
    }
}
static void numero(Linha *l,U n) {
    char d[10]; U i=0;
    do {d[i++]=(char)('0'+n%10);n/=10;} while(n);
    while(i) letra(l,d[--i]);
}
static void campo(Linha *l,const char *s,U n){texto(l,s);numero(l,n);}
static U condicoes(Q v,U agora,U *hora);
static void registrar(const char *motivo,U id){
    Linha linha,*l=&linha; l->n=0;
    U agora=GetTickCount(), h=LER(natural_ceu), flags=LER(ajustes);
    Q s=LER(situacao),v=LER(escolha);
    U t=tipo(s,agora),rede=LER(em_rede);
    U clima=condicoes(v,agora,&h),m=minuto(h);
    campo(l,"[PB3] +",agora-LER(origem));texto(l,"ms ");texto(l,motivo);
    if(id){texto(l," / ");titulo(l,id);}
    if(rede) texto(l,TR(" | online, mods paused"," | online, mods bloqueados"));
    else {
        texto(l,t==PE?TR(" | on foot"," | a pe"):t==CARRO?TR(" | vehicle"," | veiculo"):TR(" | no local control"," | sem controle local"));
        if(t){campo(l," HP=",pontos(s));campo(l,"/",limite(s));}
        texto(l,TR(" | weather="," | clima="));titulo(l,10+clima);
        campo(l,TR(" time="," hora="),m/60);letra(l,':');if(m%60<10) letra(l,'0');numero(l,m%60);
        if(evento(v)){texto(l,TR(" event="," evento="));titulo(l,30+evento(v));}
        texto(l,LER(saldo_normal)?TR(" | coins=regular"," | moedas=normais"):
                                 TR(" | coins=native-unlimited"," | moedas=infinitas-nativas"));
        texto(l,(flags&HABILITAR)?TR(" health=god"," vida=god"):(flags&PE)?TR(" health=full"," vida=cheia"):(flags&REGEN)?TR(" health=regen"," vida=regen"):TR(" health=normal"," vida=normal"));
        campo(l,TR(" ammo="," municao="),!!(flags&AMMO));
        texto(l,(flags&VEICULO_SEGURO)?TR(" repair=god"," reparo=god"):(flags&CARRO)?TR(" repair=full"," reparo=total"):(flags&OFICINA)?TR(" repair=gradual"," reparo=gradual"):TR(" repair=off"," reparo=off"));
        texto(l,TR(" pace="," ritmo="));titulo(l,(flags&CORRER)?61:(flags&ANDAR)?62:60);
        campo(l," | god=",!!(flags&HABILITAR));campo(l,TR(" armored="," blindado="),!!(flags&VEICULO_SEGURO));
        campo(l,TR(" blocks="," bloqueios="),LER(bloqueios));campo(l,TR(" explosions_blocked="," explosoes_bloqueadas="),LER(explosoes));
        campo(l," hitkill=",!!(flags&HITKILL));
        campo(l,TR(" hits="," acertos="),LER(acertos));campo(l,TR(" no_cooldown="," sem_espera="),!!(flags&RAPIDO));
        campo(l,TR(" reloads="," recargas="),LER(recargas));
        campo(l,TR(" speed_pct="," velocidade_pct="),flags&DOBRO?200:flags&VELOZ?150:100);
        campo(l,TR(" steps="," passos="),LER(passos));campo(l," turbo=",!!(flags&TURBO));
        campo(l," turbo_shift=",LER(turbo_shift));
        campo(l,TR(" boosts="," impulsos="),LER(impulsos));
        campo(l,TR(" accelerations="," aceleracoes="),LER(aceleracoes));campo(l,TR(" brakes="," freios="),LER(freios));campo(l,TR(" flips="," desvirados="),LER(giros));
        campo(l,TR(" repairs="," reparos="),LER(reparos));campo(l,TR(" inventories="," inventarios="),LER(restauracoes));
        campo(l,TR(" actions="," acoes="),LER(acoes));campo(l,TR(" weapon_id="," arma_id="),LER(arma_atual));
        campo(l,TR(" escort="," escolta="),LER(total_grupo));campo(l,TR(" no_target="," sem_alvo="),LER(falhas_grupo));
        campo(l,TR(" engine="," motor="),LER(estado_motor));campo(l,TR(" notice="," aviso="),LER(aviso_id));
        campo(l,TR(" save_failed="," gravacao_falhou="),LER(falha_ini));campo(l," tornado=",LER(tornado_ativo));
    }
    campo(l," | fps=",LER(fps));campo(l," debug=",LER(detalhar));
    l->b[l->n++]='\n';
    Handle err=__acrt_iob_func(2);
    if(err){fwrite(l->b,1,l->n,err); fflush(err);}
}
static void iniciar(void){
    if(LER(pronto)==2)return;
    U zero=0;
    if(!__atomic_compare_exchange_n(&pronto,&zero,1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return;
    PUBLICAR(origem,GetTickCount());
    const char *p=getenv("PB3_MENU_DEBUG");
    PUBLICAR(detalhar,p && p[0]=='1');
    ler_preferencias();
    PUBLICAR(pronto,2);
#ifdef BETA_14
    registrar(TR("Beta 1.4 / F7","Menu beta 1.4 / F7"),0);
#elif defined(MODERN_PORT)
    registrar(TR("Beta 1.3 / F7","Menu beta 1.3 / F7"),0);
#elif defined(BETA)
    registrar(TR("Beta 1.2.1 + memstream / F7","Menu beta 1.2.1 + memstream / F7"),0);
#else
    registrar(TR("Original build / F7","Menu original / F7"),0);
#endif
}
static void rede(U online){
    if(online!=LER(em_rede)){
        PUBLICAR(total_grupo,0);
        PUBLICAR(limpar_grupo,1);PUBLICAR(cancelar_giro,1);
        PUBLICAR(em_rede,online);
        __atomic_fetch_add(&troca_rede,1,__ATOMIC_RELEASE);
        PUBLICAR(limpar_arsenal,1);PUBLICAR(aviso_id,0);
        PUBLICAR(situacao,0); PUBLICAR(pedido,0); PUBLICAR(escolha,0);
        PUBLICAR(solicitar_tornado,0);PUBLICAR(tornado_ativo,0);
        registrar(online?TR("Joined an online room","Entrada na sala"):TR("Returned to local play","Retorno ao modo local"),0);
    }
}
static void amostrar(U agora){
    Q acao=LER(pedido);
    if(acao && decorrido(acao,agora)>1500 && decorrido(acao,agora)<0x80000000u &&
       __atomic_compare_exchange_n(&pedido,&acao,0,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))notificar(201);
    Q pendente=LER(solicitar_tornado);
    if(pendente && decorrido(pendente,agora)>=1500 && decorrido(pendente,agora)<0x80000000u &&
       __atomic_compare_exchange_n(&solicitar_tornado,&pendente,0,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))
        registrar(TR("Tornado request expired","Pedido de tornado expirou"),18);
    if(!ultima_amostra){ultima_amostra=ultimo_log=agora;quadros=frames;}
    U dt=agora-ultima_amostra;
    if(dt>=1000){
        U f=frames;
        PUBLICAR(fps,(U)(((Q)(f-quadros)*1000+dt/2)/dt));
        ultima_amostra=agora;quadros=f;
    }
    if(LER(detalhar) && agora-ultimo_log>=3000){ultimo_log=agora;registrar(TR("Status","Estado"),0);}
}
// The engine uses one field for player and vehicle health. Only the original
// control callback receives the actor pointer. The window reads numeric snapshots.
static const short capacidade[]={250,100,500,100,500,50,5,4800,100,50,400};
static Q ultimo_ator;
static U ultimo_tipo, pulso, maior_vida, ultimo_impulso;
static float velocidade_anterior;
static U sessao_local,sequencia,vida_a_pe;
static Q pessoa_a_pe;
#define CONTAR(x) __atomic_fetch_add(&(x),1,__ATOMIC_RELAXED)
#include "escort.c"
#ifdef BETA_14
#include "gamepad.c"
#include "gamepad_motion.c"
static PadSettings pad_cfg;
static U pad_slot,pad_timer;
#endif
#include "gameplay.c"
#include "coins.c"
#include "inventory.c"
#include "recovery.c"
#ifdef MODERN_PORT
#include "view.c"
#endif
static void tratar(Q ator,U t,U agora,U flags){
    int hp=VIDA(ator);
    if(TROCAR(limpar_arsenal,0) || !(flags&CONSERVAR))zerar_reservas();
    if(sessao_local!=LER(troca_rede)){
        sessao_local=LER(troca_rede);ultimo_ator=0;pessoa_a_pe=0;zerar_reservas();esquecer_grupo();
    }
    if(hp<=0){
        if(t==PE && (flags&CONSERVAR))apos_morte(ator,agora);
        PUBLICAR(situacao,0);PUBLICAR(pedido,0);ultimo_ator=0;return;
    }
    U entrada=ultimo_ator!=ator || ultimo_tipo!=t;
    if(entrada){
        ultimo_ator=ator;ultimo_tipo=t;pulso=agora;maior_vida=(U)hp;
        resgate=0;ultimo_impulso=agora;velocidade_anterior=-1;
        PUBLICAR(estado_motor,0);
        PUBLICAR(sequencia,LER(sequencia)+1);
        if(TROCAR(pedido,0))notificar(210);
    }
    if((U)hp>maior_vida)maior_vida=(U)hp;
    if(t==PE && pessoa_a_pe==ator && vida_a_pe>maior_vida)maior_vida=vida_a_pe;
    int max=t==PE?125:VAL(short,ator+0x602);
    if(max<(int)maior_vida) max=(int)maior_vida;
    if(t==PE){pessoa_a_pe=ator;vida_a_pe=(U)max;}
    Q cmd=TROCAR(pedido,0);
    U id=decorrido(cmd,agora)<=1500 ? (U)cmd : 0;
    if(cmd && !id)notificar(201);
    if(id && LER(alvo_pedido)!=LER(sequencia)){notificar(210);id=0;}
    monitorar_grupo(agora);
    if(id==101 || id==102){marcar(ator,id==101);registrar(TR("Escort","Escolta"),id);}
    U curou_motorista=0;
    if(id==SOCORRO && t==CARRO && pessoa_a_pe && pessoa_local()==pessoa_a_pe){
        Q p=pessoa_a_pe;
        if(valido(p) && valido(VAL(Q,p+0x18)) && TIPO(p)==1 && VAL(Q,p+0x648)==ator &&
           VIDA(p)>0 && (U)VIDA(p)<vida_a_pe){
            VIDA(p)=(short)vida_a_pe;curou_motorista=1;
        }
    }
    int encher=(t==PE && id==50)||(t==CARRO && id==55)||id==SOCORRO;
    int oficina=entrada && t==CARRO && (flags&OFICINA_ENTRADA);
    int alvo=hp;
    if(encher || oficina || (flags&t) || (flags&(t==PE?HABILITAR:VEICULO_SEGURO))) alvo=max;
    else if(agora-pulso>=1000 && (flags&(t==PE?REGEN:OFICINA))){
        alvo=hp+(t==PE?5:(max+19)/20);
        if(alvo>max) alvo=max;
    }
    if(agora-pulso>=1000)pulso=agora;
    if(alvo>hp) VIDA(ator)=(short)alvo;
    if(t==CARRO && alvo>hp){
        CONTAR(reparos);
        if(oficina)notificar(208);
    }
    if(t==PE)inventario(ator,agora,flags,id);
#ifdef MODERN_PORT
    if(t==CARRO && id==105)center_view(ator,agora);
#endif
    if(TROCAR(cancelar_giro,0))resgate=0;
    if(t==CARRO && id!=FREIO && (id==104 || resgate)){
        desvirar(ator,agora,id==104);
        ultimo_impulso=agora;velocidade_anterior=-1;
        if(id==104 || !resgate)registrar(TR("Flip vehicle","Desvirar"),104);
    }else if(t==CARRO && id==FREIO){
        resgate=0;
        VAL(float,ator+0x210)=0;VAL(float,ator+0x218)=0;
        velocidade_anterior=0;ultimo_impulso=agora;
        CONTAR(freios);CONTAR(acoes);notificar(202);
        PUBLICAR(estado_motor,0);registrar(TR("Brake applied","Freio aplicado"),id);
    }else movimento_local(ator,t,agora,flags);
    PUBLICAR(situacao,((Q)agora<<32)|((U)max<<17)|((U)alvo<<2)|t);
    if(encher){
        if(alvo>hp || curou_motorista)CONTAR(acoes);
        notificar(alvo>hp || curou_motorista?202:205);
        registrar((alvo>hp || curou_motorista)?TR("Applied","Aplicado"):TR("Nothing to refill","Sem valor a repor"),id);
    }
}
void mod_comandos(U jogador,Q ator,unsigned char *entrada){
    int local=jogador<16 && jogador==VAL(U,0x339efe0) && ator && pc_enabled && !pc_modal;
    if(local)iniciar();
    U flags=local && REDE<2 && LER(pronto)==2 ? LER(ajustes) : 0;
    // Only the movement reads in pc_directions use these copies.
    // The port's window retains control of the real keyboard state.
    mod_andar=(flags&ANDAR)?1:walk_held;
    mod_correr=(flags&ANDAR)?0:(flags&CORRER)?1:sprint_held;
#ifdef MODERN_PORT
#ifdef BETA_14
    U keys=key_mask;
    Q motion=local?LER(pad_axes):0;
    mod_keys=keys|pad_mask(motion);
    pad_offset=pad_angle(motion,keys);
#endif
    driving_input(jogador,ator,entrada,local);
#ifdef BETA_14
    if(motion)pad_analog(motion,ator,keys);
#endif
#else
    pc_directions(jogador,ator,entrada);
#endif
    if(!local)return;
    rede(REDE>=2);
    if(LER(em_rede)||pc_modal)return;
    U t=ator==stride_actor?PE:ator==drive_actor?CARRO:0;
    if(t==PE && (flags&CONSERVAR) && VIDA(ator)<=0)apos_morte(ator,GetTickCount());
    if(!t || VAL(unsigned char,ator+0x7e4)!=2 || !VAL(Q,ator+0x18)
       || TIPO(ator)!=(t==PE) || (t==PE && VAL(Q,ator+0x648))){
        PUBLICAR(situacao,0); PUBLICAR(pedido,0);return;
    }
    tratar(ator,t,GetTickCount(),flags);
}
static Q vigente(U agora) {
    Q v=LER(escolha);
    U e=evento(v);
    if(e && decorrido(v,agora)>=duracoes[e] && decorrido(v,agora)<0x80000000u){
        Q manual=v&65535;
        if(__atomic_compare_exchange_n(&escolha,&v,manual,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){
            registrar(TR("Event ended","Evento encerrado"),30+e);return manual;
        }
    }
    return v;
}
static void selecionar(U id){
    if(!id || id==41 || LER(em_rede) || LER(pronto)!=2)return;
    U agora=GetTickCount(),a=LER(ajustes);
    Q v=LER(escolha)&65535;
    if((id==146 || id==147) && !escolher_tecla){
        PUBLICAR(portuguese,id==147);
        PUBLICAR(falha_ini,!escrever("F7","Language",LER(portuguese)));
        return;
    }
#ifdef BETA_14
    if(id>=220 && id<=225 && !escolher_tecla){
        static const U speeds[]={540,960,1500,2200};
        if(id<224)pad_cfg.speed=speeds[id-220];
        else if(id==224)pad_cfg.invert^=1;
        else {pad_cfg.dead=7849;pad_cfg.right_dead=8689;pad_cfg.threshold=30;
              pad_cfg.speed=960;pad_cfg.pointer=1050;pad_cfg.invert=0;}
        int ok=escrever("Gamepad","LookSpeed",pad_cfg.speed);
        ok&=escrever("Gamepad","InvertY",pad_cfg.invert);
        if(id==225){
            ok&=escrever("Gamepad","LeftDeadzone",pad_cfg.dead);
            ok&=escrever("Gamepad","RightDeadzone",pad_cfg.right_dead);
            ok&=escrever("Gamepad","TriggerThreshold",pad_cfg.threshold);
            ok&=escrever("Gamepad","CursorSpeed",pad_cfg.pointer);
        }
        PUBLICAR(falha_ini,!ok);return;
    }
#endif
    if(id>=INICIO_TECLAS && id<INICIO_TECLAS+NATALHOS){
        escolher_tecla=id-INICIO_TECLAS+1;return;
    }
    if(id==158){escolher_tecla=0;return;}
    if(escolher_tecla){
        if(id==159 || permitido(id)){
            vincular(escolher_tecla-1,id==159?0:id);
            escolher_tecla=0;
        }
        return;
    }
    if(!permitido(id))return;
    if(id==145){
        PUBLICAR(manter_aberto,!LER(manter_aberto));
        PUBLICAR(falha_ini,!escrever("F7","ManterAberto",LER(manter_aberto)));
        return;
    }
    if(id==70 || id==71){
        if(id==71){
            PUBLICAR(detalhar,!LER(detalhar));
            PUBLICAR(falha_ini,!escrever("F7","Relatorio",LER(detalhar)));
        }
        registrar("Terminal",id);return;
    }
#ifdef MODERN_PORT
    int center_camera=id==105;
#else
    int center_camera=0;
#endif
    if(id==90 || id==91 || id==50 || id==53 || id==55 || id==80 ||
        id==101 || id==102 || id==104 || center_camera || (id>=120 && id<=130)){
        U t=tipo(LER(situacao),agora);
        if(!t || ((id==55||id==91||id==104||center_camera)&&t!=CARRO) ||
           ((id==50||id==53||id==80||id>=120)&&t!=PE)){
            notificar(200);registrar(TR("No suitable player control","Sem controle apropriado"),id);return;
        }
        PUBLICAR(alvo_pedido,LER(sequencia));
        PUBLICAR(pedido,((Q)agora<<32)|id);
        registrar(TR("Local request","Pedido local"),id);return;
    }
    if(id==18){
        if(!tipo(LER(situacao),agora)||LER(tornado_ativo)||LER(solicitar_tornado)){
            notificar(200);return;
        }
        PUBLICAR(solicitar_tornado,((Q)agora<<32)|id);
        registrar("Menu",id);return;
    }
    if(id==103){PUBLICAR(limpar_grupo,1);PUBLICAR(total_grupo,0);notificar(202);return;}
    if(id==143){
        for(U i=0;i<NATALHOS;i++)vincular(i,i==5?SOCORRO:i==6?FREIO:0);
        notificar(202);return;
    }
    if(id==43 || id==142 || id==144)PUBLICAR(cancelar_giro,1);
    if(id==144){PUBLICAR(pedido,0);PUBLICAR(solicitar_tornado,0);notificar(202);return;}
    if(id==42)PUBLICAR(saldo_normal,!LER(saldo_normal));
    else if(id==43){
        PUBLICAR(ajustes,0);PUBLICAR(escolha,0);PUBLICAR(pedido,0);PUBLICAR(saldo_normal,1);
        PUBLICAR(solicitar_tornado,0);PUBLICAR(limpar_arsenal,1);
        PUBLICAR(limpar_grupo,1);PUBLICAR(total_grupo,0);
    }else if(id>=50){
        if(id==51)a=(a&~(REGEN|GOD|PROTECAO))^PE;
        else if(id==52)a=(a&~(PE|GOD|PROTECAO))^REGEN;
        else if(id==54)a=(a&~CONTINUA)^AMMO;
        else if(id==56)a=(a&~(OFICINA|BLINDADO|PROTECAO))^CARRO;
        else if(id==57)a=(a&~(CARRO|BLINDADO|PROTECAO))^OFICINA;
        else if(id==81)a^=RAPIDO;
        else if(id==82)a^=HITKILL;
        else if(id==83)a=(a&~(PE|REGEN|PROTECAO))^GOD;
        else if(id==84)a=(a&~(CARRO|OFICINA|PROTECAO))^BLINDADO;
        else if(id==85)a=(a&~MOTOR)^TURBO;
        else if(id>=86&&id<=88)a=(a&~(VELOZ|DOBRO))|(id==87?VELOZ:id==88?DOBRO:0);
        else if(id>=60&&id<=62)a=(a&~(ANDAR|CORRER))|(id==61?CORRER:id==62?ANDAR:0);
        else if(id==92)a=(a&~(GOD|BLINDADO|PE|CARRO|REGEN|OFICINA))^PROTECAO;
        else if(id==93)a^=IMPACTO;
        else if(id==94)a^=OFICINA_ENTRADA;
        else if(id==95){a^=CONSERVAR;PUBLICAR(limpar_arsenal,1);}
        else if(id==96)a=(a&~AMMO)^CONTINUA;
        else if(id>=97 && id<=100)a=(a&~(TURBO|MOTOR))|((id-97)<<19);
        else if(id==140)a&=~(PE|GOD|REGEN|ANDAR|CORRER|DOBRO|VELOZ|IMPACTO|PROTECAO);
        else if(id==141){a&=~(AMMO|CONTINUA|HITKILL|RAPIDO|CONSERVAR);PUBLICAR(limpar_arsenal,1);}
        else if(id==142)a&=~(CARRO|BLINDADO|OFICINA|OFICINA_ENTRADA|TURBO|MOTOR|PROTECAO);
        else return;
        PUBLICAR(ajustes,a);
    }else{
        if(id>=10 && id<=17)v=(v&0xff00)|(id-10);
        else if(id>=20 && id<=26)v=(v&255)|((id-20)<<8);
        else if((id>=27 && id<=29)||id==44||id==45){
            U t=(U)(v>>8),h=(t && id!=27)?hora_marcada(t):LER(ultimo_ceu);
            U passos=id==28?95:id==29?1:id==44?92:id==45?4:0;
            v=(v&255)|((7+(h/QUARTO+passos)%96)<<8);
        }else if(id>=31 && id<=36)v|=((Q)agora<<32)|((id-30)<<16);
        else if(id==40){v=0;PUBLICAR(solicitar_tornado,0);}
        else if(id!=30)return;
        PUBLICAR(escolha,v);
    }
    salvar_preferencias();
    notificar(0);
    registrar("Menu",id);
}
static W *palavra(W *p,const W *s){while(*s)*p++=*s++;return p;}
static W *digitos(W *p,U n,U min) {
    W d[10];U i=0;
    do{d[i++]=(W)('0'+n%10);n/=10;}while(n||i<min);
    while(i)*p++=d[--i];
    return p;
}
#ifdef MODERN_PORT
#include "photo.c"

const W f7_credit[] = L"Ported by HalkPorts.games (+ tweaked and modded by exfurr)";
extern int SetWindowPos(Handle,Handle,int,int,int,int,U);
int position_credit(Handle h,Handle after,int x,int y,int width,int height,U flags){
    // The port sizes the text from the height of this single-line window.
    // Leave the font, corner, timing and all other windows unchanged.
    if(height>0 && height<=36)width=18*height;
    return SetWindowPos(h,after,x,y,width,height,flags);
}
#endif
static W *relogio(W *p,U m,W divisor){
    p=digitos(p,m/60,2);*p++=divisor;
    return digitos(p,m%60,2);
}
static void aviso(Handle h, Handle lib) {
    registrar(TR("Could not open F7","Erro ao abrir F7"),0);
    Avisar msg=(Avisar)GetProcAddress(lib,"MessageBoxW");
    if(msg) msg(h,TR(L"Could not open the F7 menu.",L"Não foi possível abrir o menu F7."),L"Payback 3",0x30);
}
static int opcao(Adicionar item,Handle m,U id,U f){
    W linha[96],*p=palavra(linha,nome(id));
    if(escolher_tecla)f=0;
    else for(U i=0;i<NATALHOS;i++)if(LER(atalho[i])==id){
        *p++=9;p=palavra(p,rotulo_tecla[i]);break;
    }
    *p=0;
    return item(m,f,id,linha);
}
static void menu(Handle h) {
    Handle lib=GetModuleHandleW(L"user32.dll");
    if (!lib) {registrar(TR("Could not find user32","Falha ao localizar user32"),0);return;}
    CriarMenu criar=(CriarMenu)GetProcAddress(lib,"CreatePopupMenu");
    Adicionar item=(Adicionar)GetProcAddress(lib,"AppendMenuW");
    Destruir destruir=(Destruir)GetProcAddress(lib,"DestroyMenu");
    Mostrar mostrar=(Mostrar)GetProcAddress(lib,"TrackPopupMenuEx");
    int rect[4];
    if (!criar || !item || !destruir || !mostrar || !GetWindowRect(h,rect)) {
        aviso(h,lib); return;
    }
    if(LER(detalhar))registrar(TR("F7 opened","F7 aberto"),0);
    Handle raiz=criar(),sub=0;
    if(!raiz){aviso(h,lib);return;}
    U agora=GetTickCount(), id=0, ok=0;
    Q v=vigente(agora),s=LER(situacao);
    U c=(U)v&255,t=(U)(v>>8)&255,e=evento(v),a=LER(ajustes);
    U ator=tipo(s,agora);
    W linha[136],*p;
#define ITEM(m,f,n,s) do { if(!item(m,f,(Q)(n),s)) goto fim; } while(0)
#define ABRIR() do{ sub=criar(); if(!sub)goto fim; }while(0)
#define FECHAR(label) do{ITEM(raiz,SUBMENU,sub,label);sub=0;}while(0)
#define SEPARAR(m) ITEM(m,LINHA,0,0)
#define ACAO(m,i,f) do {if(!opcao(item,m,i,f))goto fim;}while(0)
#define OP(i,f) ACAO(sub,i,f)
#define CAB(t) ITEM(sub,TITULO,0,t)
    if(LER(em_rede)){
        ITEM(raiz,TITULO,0,TR(L"Online   •   Mods paused",L"Online   •   Mods suspensos"));
    }else{
        U pe=ator==PE?0:TITULO,car=ator==CARRO?0:TITULO;
        p=palavra(linha,ator==PE?TR(L"ON FOOT    ",L"A PÉ    "):ator==CARRO?TR(L"VEHICLE    ",L"VEÍCULO    "):TR(L"WAITING FOR GAME    ",L"AGUARDANDO PARTIDA    "));
        if(ator){
            p=digitos(p,pontos(s),1);*p++='/';p=digitos(p,limite(s),1);
            p=palavra(p,L"    •    ");
        }
        p=relogio(p,minuto(LER(ultimo_ceu)),TR(':','h'));p=palavra(p,L"    •    ");
        p=digitos(p,LER(fps),1);p=palavra(p,L" FPS");*p=0;
        ITEM(raiz,TITULO,0,linha);
        if(escolher_tecla){
            p=palavra(linha,rotulo_tecla[escolher_tecla-1]);
            p=palavra(p,TR(L"   →   choose an action",L"   →   escolha uma ação"));*p=0;
            ITEM(raiz,TITULO,0,linha);
            ITEM(raiz,0,159,nome(159));ITEM(raiz,0,158,nome(158));
        }else if(LER(falha_ini))ITEM(raiz,TITULO,0,TR(L"Could not save preferences",L"Não foi possível salvar as preferências"));
        else if(LER(aviso_id) && agora-LER(aviso_tempo)<7000){
            U aviso_atual=LER(aviso_id);
            if(aviso_atual)ITEM(raiz,TITULO,0,nome(aviso_atual));
        }else if(LER(pedido))ITEM(raiz,TITULO,0,nome(211));
        else if(ator==CARRO && (a&(MOTOR|TURBO))){
            U codigo=LER(estado_motor);
            ITEM(raiz,TITULO,0,codigo==3?TR(L"Boost active",L"Impulso ativo"):codigo==4?TR(L"Speed limit reached",L"Limite de velocidade atingido"):
                 codigo==5?TR(L"Waiting for the simulation",L"Aguardando a simulação"):codigo==2?TR(L"Gain speed to activate",L"Ganhe velocidade para ativar"):
                 a&TURBO?TR(L"Turbo ready   •   hold Shift",L"Turbo pronto   •   segure Shift"):TR(L"Extra acceleration   •   W or ↑",L"Aceleração extra   •   W ou ↑"));
        }else if(ator)ITEM(raiz,TITULO,0,(a&PROTECAO)?TR(L"Player and vehicle protection active",L"Proteção conjunta ativa"):nome(10+c));
        SEPARAR(raiz);
        ACAO(raiz,90,ator?0:TITULO);
        if(ator==CARRO || escolher_tecla)ACAO(raiz,91,car);
        ACAO(raiz,92,MARCA(a&PROTECAO));
        SEPARAR(raiz);
        ABRIR();
        OP(50,pe);OP(83,MARCA(a&GOD));OP(51,MARCA(a&PE));OP(52,MARCA(a&REGEN));
        OP(93,MARCA(a&IMPACTO));
        SEPARAR(sub);CAB(TR(L"Movement",L"Movimento"));
        OP(60,MARCA(!(a&(ANDAR|CORRER))));OP(61,MARCA(a&CORRER));OP(62,MARCA(a&ANDAR));
        SEPARAR(sub);
        OP(86,MARCA(!(a&(VELOZ|DOBRO))));OP(87,MARCA(a&VELOZ));OP(88,MARCA(a&DOBRO));
        SEPARAR(sub);OP(140,0);
        FECHAR(TR(L"&Player",L"&Jogador"));
        ABRIR();
        OP(80,pe);OP(53,pe);
        SEPARAR(sub);
        OP(95,MARCA(a&CONSERVAR));OP(96,MARCA(a&CONTINUA));OP(54,MARCA(a&AMMO));
        OP(81,MARCA(a&RAPIDO));OP(82,MARCA(a&HITKILL));
        SEPARAR(sub);OP(141,0);
        FECHAR(TR(L"&Weapons and ammo",L"&Armas e munição"));
        ABRIR();
        if(ator==PE){
            p=palavra(linha,TR(L"Equipped   •   ID ",L"Em uso   •   ID "));p=digitos(p,LER(arma_atual),1);*p=0;CAB(linha);
            CAB(TR(L"Weapon ID • capacity",L"Código da arma • capacidade"));
        }else CAB(TR(L"Available on foot",L"Disponível a pé"));
        for(U i=0;i<11;i++)OP(120+i,pe|MARCA(ator==PE && LER(arma_atual)==armas_id[i]));
        FECHAR(TR(L"&Equip a weapon",L"&Equipar uma arma"));
        ABRIR();
        OP(55,car);OP(104,car);OP(94,MARCA(a&OFICINA_ENTRADA));
#ifdef MODERN_PORT
        OP(105,car);
#endif
        OP(84,MARCA(a&BLINDADO));OP(56,MARCA(a&CARRO));OP(57,MARCA(a&OFICINA));
        SEPARAR(sub);CAB(TR(L"Choose an acceleration mode",L"Escolha um modo de aceleração"));
        OP(97,MARCA(!(a&(TURBO|MOTOR))));
        for(U i=1;i<=3;i++)OP(97+i,MARCA(((a&MOTOR)>>19)==i));
        OP(85,MARCA(a&TURBO));
        SEPARAR(sub);OP(142,0);
        FECHAR(TR(L"&Vehicle",L"&Veículo"));
        ABRIR();
        CAB(TR(L"Move closer before marking a target",L"Aproxime-se do alvo antes de marcar"));
        OP(101,ator?0:TITULO);OP(102,ator?0:TITULO);
        SEPARAR(sub);OP(103,LER(total_grupo)?0:TITULO);
        p=palavra(linha,TR(L"Escort    ",L"Escolta    "));p=digitos(p,LER(total_grupo),1);p=palavra(p,L"/6");*p=0;
        FECHAR(linha);
        SEPARAR(raiz);
        ABRIR();
        for(U i=0;i<8;i++)OP(10+i,MARCA(c==i));
        SEPARAR(sub);
        OP(18,(!ator||LER(tornado_ativo)||LER(solicitar_tornado)?TITULO:0)|MARCA(LER(tornado_ativo)));
        FECHAR(TR(L"Wea&ther\tShift+F7",L"&Clima\tShift+F7"));
        ABRIR();OP(20,MARCA(!t));OP(27,MARCA(t>=7));SEPARAR(sub);
        OP(44,0);OP(28,0);OP(29,0);OP(45,0);SEPARAR(sub);
        for(U i=1;i<=6;i++)OP(20+i,MARCA(t==i));
        FECHAR(TR(L"Time of da&y",L"&Horário do céu"));
        ABRIR();
        for(U i=1;i<=6;i++)OP(30+i,MARCA(e==i));
        FECHAR(TR(L"Timed eve&nts",L"Eventos &temporários"));
        if(e || escolher_tecla){
            U ms=decorrido(v,agora);
            U falta=(duracoes[e]-(ms<duracoes[e]?ms:0)+999)/1000;
            p=palavra(linha,TR(L"Stop event   ",L"Parar evento   "));p=relogio(p,falta,':');*p=0;
            ITEM(raiz,0,30,linha);
        }
        ITEM(raiz,0,40,nome(40));SEPARAR(raiz);
        ACAO(raiz,42,MARCA(!LER(saldo_normal)));
        if(!escolher_tecla){
            ABRIR();CAB(LER(manter_aberto)?TR(L"Choose a key, then an action",L"Escolha a tecla, depois a ação"):TR(L"Choose a key, then reopen F7 to assign it",L"Escolha a tecla e abra F7 para atribuir"));
            for(U i=0;i<NATALHOS;i++){
                U acao=LER(atalho[i]);
                p=palavra(linha,rotulo_tecla[i]);p=palavra(p,L"    ");
                p=palavra(p,acao?nome(acao):TR(L"Unassigned",L"Livre"));*p=0;
                ITEM(sub,0,INICIO_TECLAS+i,linha);
            }
            SEPARAR(sub);OP(143,0);SEPARAR(sub);
            OP(145,MARCA(LER(manter_aberto)));CAB(TR(L"Preferences saved automatically",L"Preferências salvas automaticamente"));
            FECHAR(TR(L"&Shortcuts and preferences",L"Atalhos e &preferências"));
#ifdef BETA_14
            if(pad_timer){
                ABRIR();
                CAB(pad_slot?TR(L"XInput connected",L"Controle XInput conectado"):
                             TR(L"Waiting for XInput controller",L"Aguardando controle XInput"));
                CAB(TR(L"Back   •   F7        Start   •   Pause",L"Back   •   F7        Start   •   Pausa"));
                CAB(TR(L"A   •   Jump / drift        Y   •   Enter / exit",L"A   •   Pular / derrapar        Y   •   Entrar / sair"));
                CAB(TR(L"X   •   Interact        B   •   Passenger / special",L"X   •   Interagir        B   •   Passageiro / especial"));
                CAB(TR(L"LT / RT   •   Aim / fire or brake / accelerate",L"LT / RT   •   Mirar / atirar ou frear / acelerar"));
                CAB(TR(L"LB / RB   •   Weapons or aim / fire in vehicle",L"LB / RB   •   Armas ou mirar / atirar no veículo"));
                CAB(TR(L"Back + Start   •   Free cursor        RT   •   Click",L"Back + Start   •   Cursor livre        RT   •   Clique"));
                SEPARAR(sub);
                CAB(TR(L"Right stick sensitivity",L"Sensibilidade do analógico direito"));
                ITEM(sub,MARCA(pad_cfg.speed==540),220,TR(L"Low",L"Baixa"));
                ITEM(sub,MARCA(pad_cfg.speed==960),221,TR(L"Normal",L"Normal"));
                ITEM(sub,MARCA(pad_cfg.speed==1500),222,TR(L"High",L"Alta"));
                ITEM(sub,MARCA(pad_cfg.speed==2200),223,TR(L"Very high",L"Muito alta"));
                ITEM(sub,MARCA(pad_cfg.invert),224,TR(L"Invert vertical look",L"Inverter câmera vertical"));
                SEPARAR(sub);
                ITEM(sub,0,225,TR(L"Reset gamepad settings",L"Restaurar ajustes do controle"));
                FECHAR(TR(L"Gamepad",L"Controle"));
            }
#endif
        }
        ABRIR();
        p=palavra(linha,TR(L"Boosts ",L"Impulsos "));p=digitos(p,LER(impulsos),1);p=palavra(p,TR(L"   •   Accelerations ",L"   •   Acelerações "));
        p=digitos(p,LER(aceleracoes),1);p=palavra(p,TR(L"   •   Brakes ",L"   •   Freios "));p=digitos(p,LER(freios),1);*p=0;
        CAB(linha);
        p=palavra(linha,TR(L"Blocks ",L"Bloqueios "));p=digitos(p,LER(bloqueios),1);p=palavra(p,TR(L"   •   Repairs ",L"   •   Reparos "));
        p=digitos(p,LER(reparos),1);p=palavra(p,TR(L"   •   Restores ",L"   •   Recuperações "));p=digitos(p,LER(restauracoes),1);*p=0;
        CAB(linha);
        if(ator==CARRO && (a&TURBO) && LER(turbo_shift) && !LER(impulsos))
            CAB(TR(L"Shift detected • no boost yet",L"Shift recebido • sem impulso até agora"));
        if(a&HITKILL && !LER(acertos))CAB(TR(L"One-hit kills • no shots affected yet",L"Hitkill • nenhum disparo aplicado ainda"));
        if(ator==PE && (a&CONTINUA) && !LER(arsenal_atual))CAB(TR(L"Equip a weapon first",L"Equipe uma arma primeiro"));
        SEPARAR(sub);OP(70,0);OP(71,MARCA(LER(detalhar)));OP(144,0);
        FECHAR(TR(L"&Diagnostics",L"&Diagnóstico"));
        if(!escolher_tecla){
            ABRIR();
            ITEM(sub,MARCA(!LER(portuguese)),146,L"English");
            ITEM(sub,MARCA(LER(portuguese)),147,L"Português (Brasil)");
            FECHAR(L"&Language / Idioma");
        }
        SEPARAR(raiz);ACAO(raiz,43,0);
    }
#undef CAB
#undef ACAO
    ITEM(raiz,0,41,nome(41));
#undef OP
#undef SEPARAR
#undef FECHAR
#undef ABRIR
#undef ITEM
    ok=1;
    int preso=look_locked, captura=GetCapture()==h;
    if (preso) pc_cursor(h,0);
    if (captura) ReleaseCapture();
    Handle antigo=SetCursor(LoadCursorW(0,(const W *)32512));
    // TPM_RETURNCMD | TPM_NONOTIFY | TPM_CENTERALIGN | TPM_VCENTERALIGN | TPM_RIGHTBUTTON
    id=mostrar(raiz,0x196,(rect[0]+rect[2])/2,(rect[1]+rect[3])/2,h,0);
    if (GetForegroundWindow()==h) {
        SetCursor(antigo);
        if (captura && !GetCapture()) SetCapture(h);
        if (preso && !pc_modal) pc_cursor(h,1);
        if(!id || id==41)escolher_tecla=0;
        else if(!LER(em_rede)){
            selecionar(id);
            reabrir=LER(manter_aberto) && !pc_modal && h==window && id!=43;
        }
    }
fim:
    if (raiz) destruir(raiz);
    if (sub) destruir(sub);
    if (!ok) aviso(h,lib);
}
#ifdef BETA_14
#include "gamepad_win.c"
#endif
Q eventos_janela(Handle h,U msg,Q tecla,Q info) {
#ifdef BETA_14
    if(h && h==window && pad_window(h,msg,tecla))return 0;
#endif
    if(msg==1 || (msg==0x100 && h==window)) iniciar();
    if(msg==0x10 && h==window && LER(pronto)) registrar(TR("Close requested","Fechamento solicitado"),0);
    if(h==window && h && (msg==8 || msg==0x1c || msg==0x10)){
        teclas_livres();escolher_tecla=0;
    }
    if(h==window && h && (msg==0x100 || msg==0x101)){
        int down=msg==0x100;
        if(tecla=='W'||tecla==0x26)PUBLICAR(frente_pressionada,down);
        if(tecla=='S'||tecla==0x28)PUBLICAR(re_pressionada,down);
        int primeiro=down && !(info & (1u<<30)) && !menu_aberto && GetForegroundWindow()==h;
        if(tecla==F7){
            if(primeiro){
                if(!escolher_tecla && GetKeyState(0x11)<0)selecionar(40);
                else if(!escolher_tecla && GetKeyState(0x10)<0 && !LER(em_rede))
                    selecionar(10+((U)(LER(escolha)&255)+1)%8);
                else {
                    menu_aberto=1;
                    teclas_livres();
                    if(LER(em_rede))escolher_tecla=0;
                    do{
                        reabrir=0;menu(h);
                    }while(reabrir && GetForegroundWindow()==h && !LER(em_rede));
                    menu_aberto=0;
                }
            }
            return 0;
        }
        for(U i=0;i<NATALHOS;i++){
            if(tecla!=teclas[i])continue;
            if(suprimir&(1u<<i)){
                if(!down)suprimir&=~(1u<<i);
                return 0;
            }
            U id=LER(atalho[i]);
            if(id && primeiro && !escolher_tecla && !LER(em_rede) &&
               GetKeyState(0x11)<0 && !pc_modal && pc_enabled){
                suprimir|=1u<<i;
                selecionar(id);return 0;
            }
            break;
        }
    }
    return wnd(h,msg,tecla,info);
}
// The forecast is an array of eight floats. The engine handles
// lighting, shadows, particles, altitude and sound.
// Fog, strength, phase, gain, start/end coverage, blend, cloud type.
static const float perfis[][8]={
    {0,0,0,0,0,0,0,0},
    {0.00f,0,0,0.45f,0.015f,0.015f,0,0.28f},
    {0.14f,0,0,0.65f,0.44f,0.44f,0,0.58f},
    {0.20f,0.06f,0.85f,0.80f,0.43f,0.77f,0.85f,0.25f},
    {0.27f,0.44f,1,0.93f,0.45f,0.92f,1,0.25f},
    {0.40f,0.88f,1,0.96f,0.45f,1,1,0.18f},
    {0.57f,0,0,0.66f,0.55f,0.55f,0,0.58f},
    {0.04f,0,0,0.50f,0.19f,0.19f,0,0.28f}
};
typedef struct { Q *ctx; U clima; } Quadro;
static Quadro quadro;
static U condicoes(Q v,U agora,U *hora) {
    U c=(U)v&255, t=(U)(v>>8)&255, e=evento(v), ms=decorrido(v,agora);
    if(t) *hora=hora_marcada(t);
    if(ms>=0x80000000u)ms=0;
    if(e && ms>=duracoes[e]) e=0;
    if(e==1) {
        if(ms<10000) return 2;
        if(ms<20000 || ms>=65000) return ms>=80000?1:3;
        return 4;
    }
    if(e==2) {
        *hora=0;
        if(ms<15000 || ms>=165000) return 2;
        if(ms<35000 || ms>=145000) return 4;
        return 5;
    }
    if(e==3) { *hora=5*HORA+(U)((Q)ms*3*HORA/120000); return 1; }
    if(e==4) *hora=(6*HORA+(U)((Q)ms*CICLO/180000))%CICLO;
    if(e==5) { *hora=16*HORA+(U)((Q)ms*4*HORA/120000); return 7; }
    if(e==6) { *hora=4*HORA+(U)((Q)ms*4*HORA/150000); return ms<105000?6:7; }
    return c;
}
Q eventos_ceu(Q *ctx,Q destino) {
    if(destino!=0x65962c)return __wrap_arm_call(ctx,destino);
    iniciar();
    rede(REDE>=2);
    U agora=GetTickCount(),natural=RELOGIO,hora=natural;
    Q v=LER(em_rede)?0:vigente(agora);
    U clima=condicoes(v,agora,&hora);
    PUBLICAR(ultimo_ceu,hora);
    PUBLICAR(natural_ceu,natural);
    amostrar(agora);
    if(!v)return __wrap_arm_call(ctx,destino);
    // Keep the absolute mission clock at 0x9d00f4 untouched.
    Quadro anterior=quadro;
    quadro=(Quadro){ctx,clima};
    if(hora!=natural) RELOGIO=hora;
    Q resposta=__wrap_arm_call(ctx,destino);
    if(hora!=natural) RELOGIO=natural;
    quadro=anterior;
    return resposta;
}
Q eventos_previsao(Q *ctx,Q destino) {
    float *saida=(float *)ctx[1];
    Q resposta=__wrap_arm_call(ctx,destino);
    if(destino==0x658020 && quadro.ctx==ctx && quadro.clima && saida && REDE<2) {
        const float *p=perfis[quadro.clima];
        for(U i=0;i<8;i++) saida[i]=p[i];
    }
    return resposta;
}
Q eventos_chuva(Q *ctx,Q destino) {
    Q resposta=__wrap_arm_call(ctx,destino);
    if(destino==0x5ccb40 && quadro.ctx==ctx && quadro.clima>=3 && quadro.clima<=5 && REDE<2) {
        // Adjust only the player sample and keep the eight neighboring samples.
        float *peso=(float *)((unsigned char *)ctx+0x110);
        if(*peso<0.96f) *peso=0.96f;
    }
    return resposta;
}
