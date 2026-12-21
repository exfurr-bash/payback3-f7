// Os índices pertencem à tabela usada pela busca do jogador em 25dea8.
// Não guardar um ponteiro para desreferenciar mais tarde. Conferir a
// entrada atual da tabela e a identidade a cada uso.
#define LIMITE_OBJETOS 4096
#define ULTIMO_INDICE VAL(int,0x9d0134)
#define ENTRADA(i) VAL(Q,0x339f1a8u+8u*(i))
#define MAX_ESCOLTA 6
typedef struct {Q ator, modelo; U indice, hp, tipo;} Protegido;
static Protegido grupo[MAX_ESCOLTA];
static U instante_grupo;
static int valido(Q a){return a>=0x400000 && a<0x4fff000 && !(a&3);}
static Q pessoa_local(void){
    U j=JOGADOR;
    if(j>=16)return 0;
    int i=VAL(short,0x33a31b0u+256*j+0xc0);
    return i>=0 && i<LIMITE_OBJETOS && i<=ULTIMO_INDICE ? ENTRADA(i):0;
}
static void esquecer_grupo(void){
    for(U i=0;i<MAX_ESCOLTA;i++)grupo[i].ator=0;
    PUBLICAR(total_grupo,0);
}
static int mesmo(Protegido *p){
    if(!p->ator || (int)p->indice>ULTIMO_INDICE || ENTRADA(p->indice)!=p->ator)return 0;
    Q a=p->ator;
    return VAL(Q,a+0x18)==p->modelo && TIPO(a)==p->tipo && VIDA(a)>0;
}
static int escoltado(Q a){
    if(!LER(total_grupo) || LER(limpar_grupo) || REDE>=2 || !pc_enabled ||
       pc_modal || JOGADOR>=16 || sessao_local!=LER(troca_rede))return 0;
    for(U i=0;i<MAX_ESCOLTA;i++)if(grupo[i].ator==a && mesmo(grupo+i))return 1;
    return 0;
}
static void monitorar_grupo(U agora){
    if(TROCAR(limpar_grupo,0))esquecer_grupo();
    if(!LER(total_grupo) || agora-instante_grupo<180)return;
    instante_grupo=agora;
    U total=0;
    for(U i=0;i<MAX_ESCOLTA;i++){
        Protegido *p=grupo+i;
        if(!mesmo(p)){p->ator=0;continue;}
        U hp=(U)VIDA(p->ator);
        if(hp<p->hp)VIDA(p->ator)=(short)p->hp;
        else p->hp=hp;
        total++;
    }
    PUBLICAR(total_grupo,total);
}
static void marcar(Q ator,U pessoa){
    Q eu=pessoa_local(), melhor=0;
    int fim=ULTIMO_INDICE;
    U indice=0;
    float menor=pessoa?144.f:324.f;
    if(fim<0 || fim>=LIMITE_OBJETOS){notificar(212);return;}
    for(int i=0;i<=fim;i++){
        Q a=ENTRADA(i);
        if(!valido(a) || a==eu || a==stride_actor || !valido(VAL(Q,a+0x18)) ||
           TIPO(a)!=pessoa || VIDA(a)<=0)continue;
        unsigned char papel=VAL(unsigned char,a+0x7e4);
        if(papel!=1 && papel!=2)continue;
        float x=VAL(float,a+0x1cc)-VAL(float,ator+0x1cc);
        float y=VAL(float,a+0x1d0)-VAL(float,ator+0x1d0);
        float z=VAL(float,a+0x1d4)-VAL(float,ator+0x1d4);
        float d=x*x+y*y+z*z;
        if(d<menor){menor=d;melhor=a;indice=(U)i;}
        if(a==ator && !pessoa){melhor=a;indice=(U)i;break;}
    }
    if(!melhor){CONTAR(falhas_grupo);notificar(212);return;}
    Protegido *livre=0;
    for(U i=0;i<MAX_ESCOLTA;i++){
        if(grupo[i].ator==melhor){notificar(213);return;}
        if(!grupo[i].ator)livre=&grupo[i];
    }
    if(!livre){notificar(214);return;}
    livre->indice=indice;livre->tipo=pessoa;livre->hp=(U)VIDA(melhor);
    livre->modelo=VAL(Q,melhor+0x18);livre->ator=melhor;
    PUBLICAR(total_grupo,LER(total_grupo)+1);
    CONTAR(acoes);notificar(pessoa?215:216);
}
