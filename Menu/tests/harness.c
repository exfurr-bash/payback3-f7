#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <setjmp.h>
#include <sys/mman.h>
#include <stdlib.h>
typedef uint64_t Q;
typedef uint32_t U;
typedef uint16_t W;
#define MS __attribute__((ms_abi))
#define V(t,p) (*(t *)(uintptr_t)(p))
static U tick=10000,foco=1,spend_events,timer_checks;
static Q contexto[104] __attribute__((aligned(16)));
static unsigned char pilha[65536] __attribute__((aligned(16)));
typedef Q (MS *Func)(Q *);
typedef void (MS *Mov)(U,Q,void *);
typedef Q (MS *Premio)(Q *,Q);
static Func adicionar,saldo;
static Mov movimento;
static U MS relogio(void) {return tick;}
static Q MS frente(void){return foco;}
static Q MS handle(const W *s){return 1;}
#include <math.h>
static Q buscar(char *nome);
static U encerrar_proxima,escolhido,menus,itens,ativos,tempo_visto,amostras,tela,destroi,passou;
static U modificador;
static short MS estado(int i){return i==modificador?-32768:0;}
static U MS retangulo(Q h,int *r){r[0]=100;r[1]=50;r[2]=1300;r[3]=850;return 1;}
static Q MS criar_menu(void){return ++menus;}
static U rain_language,checked_language;
static int MS item(Q h,U f,Q id,W *nome){
 assert(h && ((f==0x800) || (nome && *nome)));
 if(!(f&16) && id==14) rain_language=nome[0]=='R'?1:nome[0]=='C'?2:0;
 if(!(f&16) && (id==146 || id==147) && (f&8))checked_language=id;
 if(id==escolhido && !(f&16)){assert(!(f&3));ativos++;}
 itens++;return 1;
}
static U MS exibir(Q h,U f,int x,int y,Q w,Q n){
 assert(x==700 && y==450 && w==1 && !n && f==0x196);
 assert(!V(U,buscar("look_locked")));
 assert(itens>=2);tela++;
 if(encerrar_proxima==2){encerrar_proxima=0;return 0;}
 if(encerrar_proxima)encerrar_proxima=2;
 return escolhido;
}
static int MS destruir(Q h){destroi++;return 1;}
static Q MS cursor(Q c){return 0;}
static Q MS captura(void){return 0;}
static Q MS carregar(Q i,Q c){return c;}
static void MS travar(Q h,int b){V(U,buscar("look_locked"))=b;}
static Q MS encaminhar(Q h,U m,Q w,Q l){passou++;return 77;}
static float MS minimo(float a,float b){return fminf(a,b);}
static float MS maximo(float a,float b){return fmaxf(a,b);}
static float MS fundir(float a,float b,float c){return fmaf(a,b,c);}
static double MS fundird(double a,double b,double c){return fma(a,b,c);}
static double MS piso(double a){return floor(a);}
static float MS pisof(float a){return floorf(a);}
static float MS teto(float a){return ceilf(a);}
static float MS truncar(float a){return truncf(a);}
static jmp_buf fim_tempo,fim_tiro;
static int verificar_tiro;
static Q MS processar(Q*c){
 tempo_visto=V(U,0x9d00f8);amostras=0;
 if(!setjmp(fim_tempo)){((Func)buscar("fn_25962c"))(c);abort();}
 assert(amostras==9);
 return 177;
}
typedef struct {char key[32];U valor;} Preferencia;
static Preferencia ini[22];
static int n_ini,simular_erro;
static U MS ler_ini(const char *sec,const char*k,int padrao,const char *nome){
 assert(!strcmp(nome,".\\PB3-F7.ini"));
 for(int i=0;i<n_ini;i++)if(!strcmp(ini[i].key,k))return ini[i].valor;
 return padrao;
}
static int MS salvar_ini(const char *sec,const char*k,const char*v,const char *nome){
 assert(!strcmp(nome,".\\PB3-F7.ini"));if(simular_erro)return 0;
 int i=0;while(i<n_ini && strcmp(ini[i].key,k))i++;
 if(i==n_ini){assert(i<22&&strlen(k)<32);strcpy(ini[i].key,k);n_ini++;}
 ini[i].valor=strtoul(v,0,10);return 1;
}
static void * MS proc(Q k,const char*s){
 if(!strcmp(s,"GetPrivateProfileIntA"))return ler_ini;
 if(!strcmp(s,"WritePrivateProfileStringA"))return salvar_ini;
 if(!strcmp(s,"CreatePopupMenu"))return criar_menu;if(!strcmp(s,"AppendMenuW"))return item;if(!strcmp(s,"DestroyMenu"))return destruir;if(!strcmp(s,"TrackPopupMenuEx"))return exibir;abort();}
static U logs;
static char ultimo[900];
static Q MS arquivo(U n){assert(n==2);return 42;}
static Q MS escrever(char *p,Q a,Q b,Q f){
 assert(a==1 && b<sizeof ultimo && f==42);memcpy(ultimo,p,b);ultimo[b]=0;
 assert(!strncmp(ultimo,"[PB3]",5) && p[b-1]=='\n');logs++;
 if(getenv("LOGS"))fputs(ultimo,stderr);
 return b;
}
static int MS flush(Q h){return 0;}
static char *MS ambiente(const char *k){assert(!strcmp(k,"PB3_MENU_DEBUG"));return "0";}
static int eixo,terreno=1,radio,chamadas_dano,tentativas;
static int linha_livre=1;
static Q pessoa;
static void MS comandos(U a,Q b,void *c){V(int,0x338ff90)=eixo;}
static Q MS arm(Q*c,Q dest){
 switch(dest){
 case 0x9027b4:V(float,(Q)c+0x110)=linha_livre?1.0f:0.0f;return c[0];
 case 0x5c5148:return c[0]=1;
 case 0x5c5628:case 0x7c75cc:case 0x733630:return 0;
 case 0x7ffce0:return ((Func)buscar("fn_3ffce0"))(c);
 case 0x647bc8:return c[0]=tick;
 case 0x65dea8:return ((Func)buscar("fn_25dea8"))(c);
 case 0x8af88c:tentativas++;V(float,(Q)c+0x110)=terreno?3.0f:0.0f;return c[0];
 case 0x8af944:V(float,(Q)c+0x110)=9.0f;return c[0];
 case 0x5be638:assert(c[0]==2);return 0;
 case 0x5be4a8:assert(c[0]==8);radio++;return 0;
 case 0x9a8130:return c[0]=0x711000;
 case 0x6f3e10:return c[0]=pessoa;
 case 0x65e9bc:return c[0]=1;
 case 0x686a98:case 0x65ca84:if(verificar_tiro)longjmp(fim_tiro,1);return 0;
 case 0x6a2774:case 0x6a4338:return 0;
 case 0x6a2a6c:case 0x6a2f78:case 0x6e9b6c:case 0x7cd034:chamadas_dano++;return c[0]=90;
 case 0x777eb0:return ((Func)buscar("fn_377eb0"))(c);
 case 0x77e838:return ((Func)buscar("fn_37e838"))(c);
 case 0x50e00c:spend_events++;return 0;
 case 0x6885e0:timer_checks++;return 0;
 case 0x50ce6c:return c[0]=0;
 case 0x65962c:return processar(c);
 case 0x658020:return ((Func)buscar("fn_258020"))(c);
 case 0x658504:return ((Func)buscar("fn_258504"))(c);
 case 0x659078:return ((Func)buscar("fn_259078"))(c);
 case 0x5ccb40:amostras++;return ((Func)buscar("fn_1ccb40"))(c);
 case 0x9a86e0:V(float,(Q)c+0x110)=cosf(V(float,(Q)c+0x110));return c[0];
 case 0x9a8750:V(float,(Q)c+0x110)=fmodf(V(float,(Q)c+0x110),V(float,(Q)c+0x120));return c[0];
 case 0x9a8730:V(float,(Q)c+0x110)=sinf(V(float,(Q)c+0x110));return c[0];
 case 0x9a86f0:V(float,c[0])=sinf(V(float,(Q)c+0x110));V(float,c[1])=cosf(V(float,(Q)c+0x110));return c[0];
 case 0x866284:return ((Func)buscar("fn_466284"))(c);
 case 0x867018:return ((Func)buscar("fn_467018"))(c);
 case 0x7006d4:longjmp(fim_tempo,1);
 case 0x50b1d0:return c[0]=0x12345;
 case 0x779bc4:assert(c[0]==0xa5);return adicionar(c);
 case 0x77e9d4:return saldo(c);
 default:fprintf(stderr,"Unexpected call %lx\n",dest);abort();
 }
}
struct Sim {char nome[48];Q endereco;};
static struct Sim syms[128];
static Q buscar(char *nome){for(int i=0;syms[i].endereco;i++)if(!strcmp(nome,syms[i].nome))return syms[i].endereco;fprintf(stderr,"Missing %s\n",nome);abort();}
static void stub(char *nome,void *f){
 Q p=buscar(nome);
 if(!strncmp(nome,"__imp_",6))V(Q,p)=(Q)f;
 else {unsigned char op[]={0x48,0xb8,0,0,0,0,0,0,0,0,0xff,0xe0};memcpy(op+2,&f,8);memcpy((void*)p,op,12);}
}
static void reiniciar(void){memset((void*)buscar("mvar"),0,0x1000);tick+=3000;}
typedef Q (MS *Janela)(Q,U,Q,Q);
static Janela janela;
static Premio ceu;
static void clicar(U id){
 rain_language=checked_language=0;itens=0;ativos=0;escolhido=id;U antes=tela;
 assert(janela(1,0x100,0x76,0)==0);
 assert(tela==antes+1 && ativos==1);
 assert(V(U,buscar("look_locked"))==1);
 assert(janela(1,0x101,0x76,0)==0);
 assert(janela(1,0x100,0x76,1u<<30)==0 && tela==antes+1);
}
static float rodar(U hora){
 memset(contexto,0,sizeof(contexto));
 contexto[31]=(Q)pilha+32768;contexto[32]=0x800000;
 V(U,0x9d00f8)=4320000;V(U,0x9d00f4)=4320000;
 V(unsigned char,0x3440581)=1;
 V(Q,0x9bf328)=0x700000;V(Q,0x9bf420)=0x700100;V(Q,0x9bfe88)=0x700200;
 V(float,0x700104)=10.0;V(U,0x339efe0)=0xffffffff;
 assert(ceu(contexto,0x65962c)==177);
 assert(V(U,0x9d00f8)==4320000 && V(U,0x9d00f4)==4320000);
 assert(tempo_visto==hora);
 return V(float,0x339ef1c);
}
static void testar(){
 Q j=buscar("registro"),a=buscar("ceu");
 janela=(Janela)(j+7+V(int32_t,j+3));ceu=(Premio)(a+5+V(int32_t,a+1));
 V(U,buscar("look_locked"))=1;
 assert(janela(1,0x100,'A',0)==77 && passou==1);
 FILE *so=fopen("libpayback3.so","rb");assert(so);assert(fread((void*)0x400000,1,0xa669c,so)==0xa669c);fclose(so);
 contexto[0]=0x701000;contexto[31]=(Q)pilha+32768;contexto[32]=0x800000;V(float,(Q)contexto+0x110)=1;V(U,(Q)contexto+0x140)=0x40113617;
 ((Func)buscar("fn_466284"))(contexto);memcpy((void*)0x700000,(void*)0x701010,12);
 float natural=rodar(4320000);assert(isfinite(natural));
 float p[8];
 for(U i=0;i<=7;i++){
    clicar(10+i);p[i]=rodar(4320000);
    printf("mode %d | rain %.4f | coverage %.4f | cloud base %.1f\n",i,p[i],V(float,0x700200),V(float,0x700214));
    fflush(stdout);
 }
 assert(p[0]==natural && p[1]==0 && p[2]==0 && p[3]>0 && p[3]<0.15 && p[4]>0.15 && p[4]<0.48 && p[5]>0.48);
 clicar(15); U horas[]={4320000,2592000,3888000,5184000,7668000,8208000,0};
 for(U h=0;h<=6;h++){clicar(20+h);assert(rodar(horas[h])==p[5]);if(h==3)assert(V(unsigned char,0x339ef14)==0);if(h==6)assert(V(unsigned char,0x339ef14)==1);printf("time %d, night %d, light %.3f\n",h,V(unsigned char,0x339ef14),V(float,0x339ef18));}
 assert(p[6]==0 && p[7]==0);
 clicar(35);rodar(16*432000);tick+=60000;rodar(18*432000);tick+=60000;rodar(0);
 clicar(36);rodar(4*432000);tick+=150000;rodar(0);
 clicar(28);rodar(10368000-108000);clicar(29);rodar(0);clicar(44);rodar(23*432000);clicar(45);rodar(0);
 clicar(20);rodar(4320000);clicar(27);rodar(4320000);
 clicar(24);clicar(14);assert(rodar(7668000)==p[4]);
 clicar(31);assert(rodar(7668000)==0);tick+=11000;assert(rodar(7668000)==p[3]);tick+=14000;assert(rodar(7668000)==p[4]);
 tick+=45000;assert(rodar(7668000)==p[3]);tick+=11000;assert(rodar(7668000)==0);tick+=9000;assert(rodar(7668000)==p[4]);
 clicar(32);tick+=45000;assert(rodar(0)==p[5]);clicar(30);assert(rodar(7668000)==p[4]);
 clicar(33);tick+=60000;assert(rodar(2808000)==0);tick+=60000;assert(rodar(7668000)==p[4]);
 clicar(34);tick+=90000;assert(rodar(7776000)==p[4]);tick+=90000;assert(rodar(7668000)==p[4]);
 clicar(40);assert(rodar(4320000)==natural);
 modificador=0x10;
 for(U k=1;k<=8;k++){janela(1,0x100,0x76,0);assert(rodar(4320000)==p[k%8]);}
 modificador=0;clicar(15);clicar(26);modificador=0x11;janela(1,0x100,0x76,0);assert(rodar(4320000)==natural);modificador=0;
 clicar(15);clicar(26);V(U,0x3038bdc)=3;assert(rodar(4320000)==natural);clicar(41);assert(itens==2);
 V(U,0x3038bdc)=0;assert(rodar(4320000)==natural);
 tick=0xfffffff0u;clicar(32);tick+=60000;assert(rodar(0)==p[5]);tick+=120000;assert(rodar(4320000)==natural);
 printf("OK: F7, %u menus, six times of day, six events, reset, online lockout and timer wraparound.\n",tela);
 n_ini=0;reiniciar();tick=10000;V(U,0x339efe0)=0;
}
 #define HP V(short,a+0x600)
 #define AM(i) V(short,a+0x608+(i)*2)
 #define PASSO() movimento(0,a,0)
#include "gameplay.h"
#include "ux.h"
#include "view.h"
int main(int argc,char**argv){
 FILE*f=fopen("simbolos","r");assert(f);
 for(int i=0;i<127 && fscanf(f,"%47s %lx",syms[i].nome,&syms[i].endereco)==2;i++){}
 fclose(f);
 Q base=0x140000000;size_t size=0x3000000;
 assert(mmap((void*)base,size,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0)==(void*)base);
 assert(mmap((void*)0x400000,0x5000000,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0)==(void*)0x400000);
 f=fopen("Payback 3 - Menu.exe","rb");assert(f);unsigned char h[1536];assert(fread(h,1,sizeof(h),f)==sizeof(h));
 for(int i=0;i<23;i++){
  unsigned char*s=h+0x188+i*40;
  U rva=V(U,s+12), n=V(U,s+16), p=V(U,s+20);
  if(p && n){assert(rva+n<size);fseek(f,p,SEEK_SET);assert(fread((void*)(base+rva),1,n,f)==n);}
 }
 fclose(f);
 stub("pc_directions",comandos);stub("__wrap_arm_call",arm);
 int v14=argc>1 && !strcmp(argv[1],"1.4 Beta");
 if(v14){
  stub("__imp_AcquireSRWLockExclusive",mouse_acquire);
  stub("__imp_ReleaseSRWLockExclusive",mouse_release);
 }
 stub("__imp_GetTickCount",relogio);stub("__imp_GetForegroundWindow",frente);
 stub("__imp_GetModuleHandleW",handle);
 stub("__imp_GetProcAddress",proc);stub("__imp___acrt_iob_func",arquivo);
 stub("__imp_fflush",flush);stub("__imp_fwrite",escrever);stub("__imp_getenv",ambiente);
 stub("__imp_GetKeyState",estado);stub("wnd",encaminhar);stub("pc_cursor",travar);stub("__imp_GetWindowRect",retangulo);
 stub("__imp_GetCapture",captura);stub("__imp_ReleaseCapture",captura);stub("__imp_SetCapture",cursor);stub("__imp_SetCursor",cursor);stub("__imp_LoadCursorW",carregar);
 stub("__imp_fmaf",fundir);stub("__imp_fma",fundird);stub("__imp_fminf",minimo);stub("__imp_fmaxf",maximo);stub("__imp_floorf",pisof);stub("__imp_floor",piso);stub("__imp_truncf",truncar);stub("__imp_ceilf",teto);
 // Derive the executable range from the loaded PE section table.
 assert(!memcmp(h+0x188,".text",5));
 U text_rva=V(U,h+0x188+12),text_size=V(U,h+0x188+8);
 assert(text_rva==0x1000 && text_size<size-text_rva);
 assert(!mprotect((void*)(base+text_rva),text_size,PROT_READ|PROT_EXEC));
 assert(!mprotect((void*)buscar("codigo"),buscar("constantes")-buscar("codigo"),5));
 Q p=buscar("entrada");
 movimento=(Mov)(p+5+V(int32_t,p+1));
 adicionar=(Func)buscar("fn_379bc4");saldo=(Func)buscar("fn_37e9d4");
 V(Q,buscar("window"))=1;V(U,buscar("pc_enabled"))=1;V(unsigned char,0x466e530)=1;

 testar();
 Func leitura=(Func)buscar("fn_377eb0"),gasto=(Func)buscar("fn_37e838");
 Func sem_pausa=(Func)buscar("fn_2885b4"),temporizador=(Func)buscar("fn_28871c");
 Func aviso_pausa=(Func)buscar("fn_288948");
 Func pode=(Func)buscar("fn_291248");
 memset(contexto,0,sizeof(contexto));contexto[31]=(Q)pilha+32768;
 V(Q,0x9bf0a0)=0x46642b8;
 V(U,0x466bb08)=1;V(Q,0x4665f08)=0x12345;
 U *ganho=(U*)(0x4665f08+12+165*4),*gasto_real=ganho+11;
 *ganho=8;*gasto_real=6;
 #define LER_MOEDAS() (contexto[0]=165,contexto[30]=0x690970,leitura(contexto),contexto[0])
 #define GASTAR(x) (contexto[0]=x,contexto[30]=0x692f94,contexto[1]=0x45585e,gasto(contexto),contexto[0])
 #define SUFICIENTE(x) (contexto[0]=x,pode(contexto),contexto[0])
 #define SEM_PAUSA() (sem_pausa(contexto),contexto[0])
 #define NATIVO V(uint8_t,0x466bc83)
 // Uninitialized F7 must not change anything. Use the actual menu to load settings.
 assert(!NATIVO && !SEM_PAUSA());
 clicar(70);assert(strstr(ultimo,"coins=native-unlimited"));
 assert(SEM_PAUSA() && LER_MOEDAS()==2);
 assert(SUFICIENTE(1000000)==1 && SUFICIENTE(5)==1);
 for(int i=0;i<10000;i++){assert(GASTAR(1500)==1);assert(LER_MOEDAS()==2);}
 assert(spend_events==10000 && *ganho==8 && *gasto_real==6 && !NATIVO);
 // Simulate an eligible local session at the end of the native countdown.
 V(uint8_t,0x339e668)=1;V(Q,0x9bf9d0)=0x700800;V(Q,0x700800)=0x700900;V(U,0x700910)=8;
 V(U,0x3440668)=V(U,0x3440670)=5500;
 V(Q,0x3440838)=tick-16;
 temporizador(contexto);aviso_pausa(contexto);
 assert(!timer_checks && !contexto[0] && V(U,0x3440668)==5500);
 clicar(15);clicar(42);assert(strstr(ultimo,"coins=regular"));
 assert(!SEM_PAUSA());tick+=16;temporizador(contexto);
 assert(timer_checks==1 && V(U,0x3440668)==5484);
 V(uint8_t,0x3440590)=1;temporizador(contexto);assert(contexto[0]==1);
 clicar(42);temporizador(contexto);assert(!contexto[0] && timer_checks==2);
 clicar(42);V(uint8_t,0x3440590)=0;V(Q,0x700800)=0;
 V(uint8_t,0x339e668)=0;
 assert(rodar(4320000)>0.48f);
 assert(LER_MOEDAS()==2);assert(!SUFICIENTE(5));assert(!GASTAR(5));
 assert(SUFICIENTE(1));assert(GASTAR(1));assert(*gasto_real==7 && *ganho==8);assert(LER_MOEDAS()==1);
 // An already unlimited profile remains unlimited when F7 is turned off.
 NATIVO=1;assert(SEM_PAUSA() && SUFICIENTE(500) && GASTAR(500));
 assert(NATIVO==1 && *gasto_real==7);NATIVO=0;
 reiniciar();rodar(4320000);assert(!SEM_PAUSA());
 clicar(42);assert(SEM_PAUSA() && LER_MOEDAS()==1);
 V(U,0x3038bdc)=2;assert(!SEM_PAUSA() && !SUFICIENTE(50) && !GASTAR(50));V(U,0x3038bdc)=0;
 V(unsigned char,0x466e530)=0;assert(!SEM_PAUSA() && !LER_MOEDAS() && !GASTAR(50));V(unsigned char,0x466e530)=1;
 assert(SEM_PAUSA() && !NATIVO);
 contexto[0]=165;contexto[1]=3;adicionar(contexto);
 assert(*ganho==11 && *gasto_real==7 && LER_MOEDAS()==4);
 clicar(43);assert(!SEM_PAUSA() && !NATIVO && LER_MOEDAS()==4);
 puts("OK: Native unlimited mode, 10,000 spends, countdown, regular balance, saved toggle, online and inactive profile.");
 Q a=0x1a00000,modelo=0x1a10000;
 V(Q,a+0x18)=modelo;V(uint8_t,modelo+0x41)=1;V(uint8_t,a+0x7e4)=2;
 V(Q,buscar("stride_actor"))=a;V(U,0x339efe0)=0;
 U ids[]={5,1,2,3,4,14,100,101,13,104,105};
 Func slot=(Func)buscar("fn_25c340"),cap=(Func)buscar("fn_25c560");
 ((Func)buscar("fn_37e91c"))(contexto);assert(contexto[0]==125);
 short max[11];
 for(int i=0;i<11;i++){
    contexto[0]=a;contexto[1]=ids[i];slot(contexto);assert(contexto[0]==(Q)&AM(i));
    contexto[0]=ids[i];cap(contexto);max[i]=contexto[0];AM(i)=1;
 }
 HP=12;PASSO();assert(HP==12);clicar(50);PASSO();assert(HP==125);
 clicar(53);PASSO();for(int i=0;i<11;i++)assert(AM(i)==max[i]);
 AM(3)=0;AM(4)=7;clicar(54);PASSO();assert(AM(3)==0 && AM(4)==max[4]);
 HP=40;clicar(52);tick+=1000;PASSO();assert(HP==45);
 clicar(51);PASSO();assert(HP==125);
 HP=0;PASSO();assert(!HP);
 HP=25;movimento(1,a,0);assert(HP==25);
 V(U,buscar("pc_modal"))=1;PASSO();assert(HP==25);V(U,buscar("pc_modal"))=0;
 V(Q,a+0x648)=a;PASSO();assert(HP==25);V(Q,a+0x648)=0;
 clicar(61);PASSO();assert(V(U,buscar("corrida"))==1 && V(U,buscar("sprint_held"))==0);
 clicar(62);PASSO();assert(V(U,buscar("andar"))==1 && !V(U,buscar("corrida")));
 clicar(60);PASSO();assert(!V(U,buscar("andar")));
 V(Q,buscar("drive_actor"))=a;V(Q,buscar("stride_actor"))=0;V(uint8_t,modelo+0x41)=0;
 HP=100;V(short,a+0x602)=400;AM(4)=3;PASSO();assert(HP==100 && AM(4)==3);
 clicar(55);PASSO();assert(HP==400);
 clicar(57);HP=180;tick+=1000;PASSO();assert(HP==200);
 clicar(56);PASSO();assert(HP==400);
 HP=7;V(U,0x3038bdc)=2;PASSO();assert(HP==7);V(U,0x3038bdc)=0;PASSO();assert(HP==400);
 clicar(70);assert(strstr(ultimo,"HP=400/400"));
 clicar(71);U ant=logs;tick+=3100;rodar(4320000);assert(logs>ant && strstr(ultimo,"Status"));
 clicar(43);V(U,0x339efe0)=0;HP=10;PASSO();assert(HP==10 && LER_MOEDAS()==4);
 puts("OK: Health, regeneration, eleven native ammo slots, repairs, movement, diagnostics and reset.");
 testar_partida(a,modelo,max);
 testar_explosoes(a);
 testar_ux(a,modelo,max,ids);
 if(v14 || (argc>1 && !strcmp(argv[1],"1.3 Beta")))test_view(v14);
}
