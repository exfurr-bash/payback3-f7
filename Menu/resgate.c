// A base local da transformação está em +78..+b7 (35edc4).
// A velocidade de um ponto em 2a94c0 usa omega x raio + velocidade;
// +21c e +224 são as componentes X/Z da velocidade angular.
static U resgate, inicio_resgate, ultima_rotacao;
static void desvirar(Q a,U agora,int iniciar){
    if(!iniciar && !resgate)return;
    float x=VAL(float,a+0x88),y=VAL(float,a+0x8c),z=VAL(float,a+0x90);
    float u=VAL(float,a+0x210),v=VAL(float,a+0x218),vertical=VAL(float,a+0x214);
    float d=x*x+z*z,n=d+y*y;
    if(!(n>.96f && n<1.04f && u*u+v*v<.0064f && vertical*vertical<.04f)){
        notificar(218);resgate=0;return;
    }
    if(iniciar){
        if(y>.32f){notificar(217);return;}
        resgate=1;inicio_resgate=agora;ultima_rotacao=agora-17;
        notificar(219);
    }
    if(y>.8f){
        VAL(float,a+0x21c)=0;VAL(float,a+0x224)=0;
        resgate=0;CONTAR(giros);CONTAR(acoes);notificar(220);return;
    }
    if(agora-inicio_resgate>2000){resgate=0;notificar(221);return;}
    if(agora-ultima_rotacao<12)return;
    ultima_rotacao=agora;
    float ax=-z,az=x;
    if(d<.0064f){
        // Perfeitamente de cabeça para baixo. Usar o eixo longitudinal.
        ax=VAL(float,a+0x98);az=VAL(float,a+0xa0);
        d=ax*ax+az*az;
        if(!(d>.6f && d<1.04f)){resgate=0;notificar(218);return;}
    }
    float k=(y>.35f?.022f:.058f)/__builtin_sqrtf(d);
    if(iniciar && vertical>-.02f && vertical<.02f)VAL(float,a+0x214)=.055f;
    VAL(float,a+0x21c)=ax*k;
    VAL(float,a+0x224)=az*k;
}
