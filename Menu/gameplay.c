// Included by menu.c. Only the simulation manipulates game objects.
static U controle(Q a){
    if(!a || REDE>=2 || JOGADOR>=16 || !pc_enabled || pc_modal)return 0;
    U t=a==stride_actor?PE:a==drive_actor?CARRO:0;
    if(!t || VAL(unsigned char,a+0x7e4)!=2 || !VAL(Q,a+0x18)
       || TIPO(a)!=(t==PE) || (t==PE && VAL(Q,a+0x648)) || VIDA(a)<=0)return 0;
    return t;
}
static int protegido(Q a,U flags){
    U t=controle(a);
    return escoltado(a) || (t==PE && (flags&HABILITAR)) || (t==CARRO && (flags&VEICULO_SEGURO));
}
// Explosion routine 2a3680 tests the exposure of each target in x22
// before applying impulse, death effects and direct HP loss.
// Use the covered-target result for this call only. Leave the world intact.
Q explosao(Q *ctx,Q destino){
    Q ator=ctx[22];
    Q resposta=__wrap_arm_call(ctx,destino);
    U flags=LER(ajustes);
    if(((flags&(HABILITAR|BLINDADO)) || LER(total_grupo)) && protegido(ator,flags)){
        float *exposicao=(float *)((unsigned char *)ctx+0x110);
        if(*exposicao>0.999f){
            *exposicao=0.0f;
            CONTAR(bloqueios);
            CONTAR(explosoes);
        }
    }
    return resposta;
}
// These four routines receive the victim in x0. The two damage calculations
// return zero. The other two return without applying the impact.
Q colisao(Q *ctx,Q destino){
    U flags=LER(ajustes);
    int impacto=(flags&IMPACTO) && (destino==0x6a2a6c || destino==0x7cd034 ||
                                     destino==0x6a2f78) && controle(ctx[0])==PE;
    if(impacto || (((flags&(HABILITAR|BLINDADO)) || LER(total_grupo)) && protegido(ctx[0],flags))){
        CONTAR(bloqueios);
        if(destino==0x6a2a6c || destino==0x7cd034)ctx[0]=0;
        return ctx[0];
    }
    return __wrap_arm_call(ctx,destino);
}
// Two hit paths in 2b3344 before randomized rounding.
// Preserve the original collision, effects, attribution and projectile cleanup.
Q disparo(Q *ctx,Q destino){
    Q ret=ctx[30],res=__wrap_arm_call(ctx,destino);
    U flags=LER(ajustes);
    if((!(flags&(HABILITAR|BLINDADO|HITKILL)) && !LER(total_grupo)) || REDE>=2 || !pc_enabled || pc_modal ||
       JOGADOR>=16 || (ret!=0x6b36c8 && ret!=0x6b5840))return res;
    Q alvo=ctx[20];
    if(!alvo || VIDA(alvo)<=0)return res;
    int primeiro=ret==0x6b36c8;
    U dano=0;
    if(protegido(alvo,flags)) CONTAR(bloqueios);
    else {
        if(!(flags&HITKILL) || alvo==stride_actor || alvo==drive_actor ||
           !VAL(Q,alvo+0x18) || TIPO(alvo)>1)return res;
        Q projetil=primeiro?ctx[27]:VAL(Q,ctx[31]+0xf0);
        if(!projetil || VAL(unsigned char,projetil+0x837)!=JOGADOR ||
           !(U)ctx[primeiro?21:19])return res;
        dano=(U)VIDA(alvo);
        CONTAR(acertos);
    }
    if(primeiro){ctx[21]=dano<<8;ctx[22]=dano;}
    else {
        ctx[19]=dano<<8;ctx[27]=dano;
        VAL(U,ctx[29]-0x100)=dano;
    }
    return res;
}
static void movimento_local(Q a,U t,U agora,U flags){
    if(t==PE){
        if(flags&(RAPIDO|CONTINUA)){
            if(VAL(short,a+0x678)<0){VAL(short,a+0x678)=0;CONTAR(recargas);}
            if(VAL(short,a+0x848)<0)VAL(short,a+0x848)=0;
        }
        // pc_directions writes the movement axis before 247d1c reads it.
        // Scaling the smoothed input preserves direction and rest.
        if(flags&(VELOZ|DOBRO)){
            int eixo=VAL(int,0x338ff90);
            if(eixo && eixo>=-256 && eixo<=256){
                VAL(int,0x338ff90)=eixo+(flags&DOBRO?eixo:eixo/2);
                CONTAR(passos);
            }
        }
        return;
    }
    U dt=agora-ultimo_impulso;
    ultimo_impulso=agora;
    U nivel=(flags&MOTOR)>>19;
    if(!nivel && !(flags&TURBO)){PUBLICAR(estado_motor,0);return;}
    if(!dt)return;
    // Engine reads at 1da844 and 1dd204 use 60 steps per second.
    float x=VAL(float,a+0x210),z=VAL(float,a+0x218);
    float vx=x*60.0f,vz=z*60.0f,v2=vx*vx+vz*vz;
    if(!(v2>=0.0f && v2<6400.0f)){
        velocidade_anterior=-1;PUBLICAR(estado_motor,4);return;
    }
    float v=__builtin_sqrtf(v2), anterior=velocidade_anterior;
    velocidade_anterior=v;
    if(dt>150){PUBLICAR(estado_motor,5);return;}
    float extra;
    if(nivel){
        // Amplify only the gain from the latest physics step. Never multiply
        // total speed each frame or apply a boost while braking.
#ifdef BETA_14
        U forward=LER(frente_pressionada),reverse=LER(re_pressionada);
        forward|=mod_keys&64u;reverse|=mod_keys&128u;
        if(!forward||reverse){
#else
        if(!LER(frente_pressionada)||LER(re_pressionada)){
#endif
            PUBLICAR(estado_motor,1);return;
        }
        if(anterior<0 || v<=anterior || v<0.12f){PUBLICAR(estado_motor,2);return;}
        float ganho=v-anterior,lim=.035f*(float)(dt>50?50:dt);
        if(ganho>lim)ganho=lim;
        extra=ganho*(nivel==1?.5f:nivel==2?1.f:2.f);
    }else{
        if(!sprint_held){PUBLICAR(estado_motor,1);return;}
        CONTAR(turbo_shift);
        if(v<1.f){PUBLICAR(estado_motor,2);return;}
        extra=.045f*(float)(dt>50?50:dt);
    }
    float nova=v+extra;
    if(nova>80.f)nova=80.f;
    float fator=nova/v;
    VAL(float,a+0x210)=x*fator;
    VAL(float,a+0x218)=z*fator;
    velocidade_anterior=nova;
    PUBLICAR(estado_motor,3);
    if(nivel)CONTAR(aceleracoes);else CONTAR(impulsos);
}

// Redirect a single check in 3ffce0 on the inactive branch.
// RBX holds the ARM context in both verified builds. The engine
// keeps its original random selection, terrain checks and radio.
Q *volatile contexto_tornado;
static Q *tentativa;
__asm__(".text\n"
        ".globl selecionar_tornado\n"
        "selecionar_tornado:\n"
        "cmpq %rbx, contexto_tornado(%rip)\n"
        "je tornado_armar\n"
        "jmp tornado_normal\n");
Q tornado_jogador(Q *ctx,Q destino){
    Q r=__wrap_arm_call(ctx,destino);
    if(ctx==tentativa && ctx[0] && REDE<2 && !TORNADO){
        // 25dea8 resolves index +c2 for vehicles or +c0 for people.
        Q atual=ctx[0],sentinela=VAL(Q,VAL(Q,0x9bf728)+0x4000);
        if(atual!=sentinela && (controle(atual) ||
           (controle(drive_actor)==CARRO && VAL(Q,atual+0x648)==drive_actor))){
            CONTAGEM=0;
            PREVISAO=1000;
            contexto_tornado=ctx;
        }
    }
    return r;
}
Q tornado_clima(Q *ctx,Q destino){
    if(ctx==contexto_tornado && REDE<2)return ctx[0]=4;
    return __wrap_arm_call(ctx,destino);
}
Q tornado_atualizar(Q *ctx,Q destino){
    Q cmd=TROCAR(solicitar_tornado,0);
    U agora=cmd?GetTickCount():0;
    int iniciar_agora=cmd && REDE<2 && !TORNADO && decorrido(cmd,agora)<1500 &&
                      tipo(LER(situacao),agora);
    int contagem=CONTAGEM,previsao=PREVISAO;
    if(iniciar_agora)tentativa=ctx;
    Q r=__wrap_arm_call(ctx,destino);
    if(iniciar_agora){
        tentativa=0;
        if(contexto_tornado==ctx){
            contexto_tornado=0;
            if(!TORNADO)CONTAGEM=contagem;
            PREVISAO=previsao;
        }
    }
    U ativo=REDE<2 && TORNADO;
    U antes=TROCAR(tornado_ativo,ativo);
    if(cmd && REDE<2) registrar(ativo?TR("Tornado active","Tornado ativo"):TR("Tornado unavailable or no valid terrain","Tornado indisponivel ou sem terreno"),18);
    else if(antes && !ativo && REDE<2)registrar(TR("Tornado ended","Tornado encerrado"),0);
    return r;
}
