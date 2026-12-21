// Only the simulation accesses slots. The menu reads a mask instead of the actor.
extern Q fn_2726e4(Q *);
static short reservas[11];
static U salvo, morto, instante_morte, dono;
static Q corpo_anterior;
static void zerar_reservas(void){
    salvo=morto=0;corpo_anterior=0;
    PUBLICAR(arsenal_atual,0);PUBLICAR(arma_atual,0);
}
static void guardar(Q ator){
    for(U i=0;i<11;i++){
        short v=MUNICAO(ator,i);
        reservas[i]=v<0?0:v>capacidade[i]?capacidade[i]:v;
    }
    salvo=1;dono=JOGADOR;corpo_anterior=ator;
}
static void apos_morte(Q ator,U agora){
    if(!salvo || morto || corpo_anterior!=ator || dono!=JOGADOR)return;
    morto=1;instante_morte=agora;
}
static void recuperar(Q ator,U agora){
    if(!morto)return;
    morto=0;
    if(!salvo || dono!=JOGADOR || agora-instante_morte>45000)return;
    U n=0;
    for(U i=0;i<11;i++){
        short v=MUNICAO(ator,i);
        if(v>=0 && reservas[i]>v){MUNICAO(ator,i)=reservas[i];n++;}
    }
    if(n){CONTAR(restauracoes);notificar(207);}
}
static int equipar(Q ator,U i){
    // The special skin path in 2726e4 needs the full animation context.
    // In that case, refill ammo and let the game handle switching.
    if(VAL(unsigned char,VAL(Q,ator+0x18)+0x4bc) && VAL(unsigned char,ator+0xa84))return 0;
    Q r[36];
    r[0]=ator;r[1]=armas_id[i];
    fn_2726e4(r);
    return VAL(U,ator+0x604)==armas_id[i];
}
static void inventario(Q ator,U agora,U flags,U id){
    if(flags&CONSERVAR)recuperar(ator,agora);
    U unico=id>=ESCOLHER && id<ESCOLHER+11, n=0, mask=0;
    U atual=VAL(U,ator+0x604);
    for(U i=0;i<11;i++){
        int v=MUNICAO(ator,i);
        int continuo=(flags&CONTINUA) && (v>0 || armas_id[i]==atual);
        int repor=(v>0 && ((flags&AMMO)||id==53)) || id==80 ||
                   continuo || (unico && id==ESCOLHER+i);
        if(repor && v>=0 && v<capacidade[i]){
            MUNICAO(ator,i)=capacidade[i];n++;
        }
        if(MUNICAO(ator,i)>0)mask|=1u<<i;
    }
    if(unico){
        U i=id-ESCOLHER;
        int ok=(mask&(1u<<i)) && equipar(ator,i);
        notificar(ok?209:(mask&(1u<<i))?206:200);
        if(ok||n)CONTAR(acoes);
        registrar(ok?TR("Weapon selected","Arma selecionada"):TR("Weapon switch unavailable","Troca indisponivel"),id);
    }else if(id==80||id==53){
        if(n)CONTAR(acoes);
        notificar(n?202:205);registrar(n?TR("Applied","Aplicado"):TR("Nothing to refill","Sem valor a repor"),id);
    }
    PUBLICAR(arma_atual,VAL(U,ator+0x604));
    PUBLICAR(arsenal_atual,mask);
    if(flags&CONSERVAR)guardar(ator);
}
