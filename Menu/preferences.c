// Per-installation settings shared by all F7 executables.
// The game engine never writes these values to Payback.ini.
#define PROTECAO (1u<<14)
#define IMPACTO (1u<<15)
#define OFICINA_ENTRADA (1u<<16)
#define CONSERVAR (1u<<17)
#define CONTINUA (1u<<18)
#define MOTOR (3u<<19)
#define MAX_AJUSTES ((1u<<21)-1)
#define HABILITAR (GOD|PROTECAO)
#define VEICULO_SEGURO (BLINDADO|PROTECAO)
#define PERFIL ".\\PB3-F7.ini"
#define NATALHOS 8u
#define FREIO 91u
#define SOCORRO 90u
#define ESCOLHER 120u
#define INICIO_TECLAS 150u
static const U teclas[]={0x70,0x71,0x72,0x73,0x74,0x77,0x78,0x7b};
static const char chaves[][4]={"F1","F2","F3","F4","F5","F8","F9","F12"};
static const W rotulo_tecla[][12]={L"Ctrl+F1",L"Ctrl+F2",L"Ctrl+F3",L"Ctrl+F4",L"Ctrl+F5",L"Ctrl+F8",L"Ctrl+F9",L"Ctrl+F12"};
static U atalho[NATALHOS], escolher_tecla, suprimir, frente_pressionada, re_pressionada;
static U manter_aberto, reabrir, falha_ini, aviso_id, aviso_tempo, reparos, freios, restauracoes, aceleracoes;
static U arsenal_atual, arma_atual, estado_motor, acoes, alvo_pedido;
static U troca_rede, limpar_arsenal;
static const U armas_id[]={5,1,2,3,4,14,100,101,13,104,105};
static void notificar(U id){
    PUBLICAR(aviso_id,id);
    PUBLICAR(aviso_tempo,GetTickCount());
}
typedef U (*LerIni)(const char *,const char *,int,const char *);
typedef int (*GravarIni)(const char *,const char *,const char *,const char *);
static LerIni ler_ini;
static GravarIni gravar_ini;
static int permitido(U id){
#ifdef MODERN_PORT
    if(id==105)return 1;
#endif
    return (id>=10&&id<=18)||(id>=20&&id<=36)||(id>=40&&id<=45&&id!=41)||
       (id>=50&&id<=57)||(id>=60&&id<=62)||id==70||id==71||
       (id>=80&&id<=88)||(id>=90&&id<=104)||(id>=120&&id<131)||
       (id>=140&&id<=145);
}
static void ler_preferencias(void){
    Handle k=GetModuleHandleW(L"kernel32.dll");
    if(k){
        ler_ini=(LerIni)GetProcAddress(k,"GetPrivateProfileIntA");
        gravar_ini=(GravarIni)GetProcAddress(k,"WritePrivateProfileStringA");
    }
    if(!ler_ini||!gravar_ini){PUBLICAR(falha_ini,1);return;}
    PUBLICAR(portuguese,ler_ini("F7","Language",0,PERFIL)==1);
    U a=ler_ini("F7","Opcoes",0,PERFIL)&MAX_AJUSTES;
    if(a&PROTECAO)a&=~(GOD|BLINDADO|PE|CARRO|REGEN|OFICINA);
    if((a&MOTOR)&&(a&TURBO))a&=~TURBO;
    PUBLICAR(ajustes,a);
    PUBLICAR(manter_aberto,!!ler_ini("F7","ManterAberto",0,PERFIL));
    PUBLICAR(saldo_normal,!!ler_ini("F7","SaldoReal",0,PERFIL));
    U v=ler_ini("F7","Ambiente",0,PERFIL);
    if((v&255)<8 && (v>>8)<103)PUBLICAR(escolha,v);
    if(ler_ini("F7","Relatorio",0,PERFIL))PUBLICAR(detalhar,1);
    for(U i=0;i<NATALHOS;i++){
        U id=ler_ini("Atalhos",chaves[i],i==5?SOCORRO:i==6?FREIO:0,PERFIL);
        PUBLICAR(atalho[i],permitido(id)?id:0);
    }
}
static int escrever(const char *grupo,const char *nome,U n){
    char d[12];char *p=d+11;*p=0;
    do{*--p=(char)('0'+n%10);n/=10;}while(n);
    return gravar_ini && gravar_ini(grupo,nome,p,PERFIL);
}
static void salvar_preferencias(void){
    int ok=escrever("F7","Opcoes",LER(ajustes));
    ok&=escrever("F7","SaldoReal",LER(saldo_normal));
    ok&=escrever("F7","Ambiente",(U)LER(escolha)&65535);
    PUBLICAR(falha_ini,!ok);
}
static void vincular(U i,U id){
    if(i>=NATALHOS)return;
    PUBLICAR(atalho[i],id);
    PUBLICAR(falha_ini,!escrever("Atalhos",chaves[i],id));
    notificar(id?203:204);
}
static void teclas_livres(void){
    PUBLICAR(frente_pressionada,0);PUBLICAR(re_pressionada,0);suprimir=0;
}
static U cancelar_giro, giros, total_grupo, falhas_grupo, limpar_grupo;
