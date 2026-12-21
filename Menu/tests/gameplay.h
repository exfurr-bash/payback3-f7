static void limpar_contexto(void){
 memset(contexto,0,sizeof contexto);
 contexto[31]=(Q)pilha+32768;contexto[32]=0x800000;
}
static Q dano(char *nome,U destino,Q alvo){
 limpar_contexto();contexto[0]=alvo;
 return ((Premio)buscar(nome))(contexto,destino);
}
static void atirar(Q alvo,U autor){
 // Exercise the engine's damage calculation and subtraction for the first projectile type.
 Q tiro=0x1a50000;
 V(Q,0x9bf958)=0x710000;V(Q,0x710000)=0x1a60000;
 V(Q,tiro+0x18)=0x1a60000;V(uint8_t,tiro+0x837)=autor;
 V(Q,0x9bf4b8)=0x720000;
 V(float,V(Q,alvo+0x18)+0x40c)=5000;
 limpar_contexto();contexto[0]=tiro;contexto[1]=alvo;
 ((Func)buscar("fn_2b3344"))(contexto);
}
static void segundo_tiro(Q alvo,U autor,U esperado){
 limpar_contexto();
 Q tiro=0x1a50000;
 V(uint8_t,tiro+0x837)=autor;
 contexto[20]=alvo;contexto[30]=0x6b5840;
 contexto[19]=6<<8;contexto[27]=6;contexto[29]=contexto[31]+0x2a0;
 V(U,contexto[29]-0x100)=6;
 V(Q,contexto[31]+0xf0)=tiro;
 assert(((Premio)buscar("tiro"))(contexto,0x9a8130)==0x711000);
 assert(contexto[19]==(esperado<<8) && contexto[27]==esperado);
 assert(V(U,contexto[29]-0x100)==esperado);
}
static void outro_impacto(Q alvo,U autor){
 // Secondary engine path. Stop after damage calculation and
 // before score updates and death processing.
 limpar_contexto();
 Q tiro=0x1a50000;
 V(Q,0x9bf950)=0x710010;V(uint8_t,tiro+0x837)=autor;
 V(short,alvo+0x68c)=-1;
 contexto[8]=V(Q,alvo+0x18);contexto[19]=30000;contexto[20]=alvo;
 contexto[26]=contexto[32];contexto[27]=tiro;contexto[29]=contexto[31]+0x2a0;
 V(Q,contexto[31]+0xf0)=tiro;
 verificar_tiro=1;
 if(!setjmp(fim_tiro)){((Func)buscar("fn_2b5790"))(contexto);abort();}
 verificar_tiro=0;
}
static void clima_extremo(void){
 limpar_contexto();contexto[30]=0x6c5d14;
 ((Premio)buscar("tornado"))(contexto,0x7ffce0);
}
static void testar_partida(Q a,Q modelo,short *max){
 const Q npc=0x1a20000,carro=0x1a30000;
 V(Q,npc+0x18)=modelo;V(uint8_t,npc+0x7e4)=1;V(uint8_t,npc+0x836)=1;
 V(Q,carro+0x18)=0x1a40000;V(uint8_t,carro+0x7e4)=2;
 V(short,carro+0x600)=400;V(short,carro+0x602)=400;
 pessoa=a;V(uint8_t,modelo+0x41)=1;
 V(Q,buscar("drive_actor"))=0;V(Q,buscar("stride_actor"))=a;
 HP=800;PASSO();
 for(int i=0;i<11;i++) AM(i)=0;
 V(U,a+0x604)=3;V(short,a+0x61e)=999;
 clicar(80);PASSO();
 for(int i=0;i<11;i++)assert(AM(i)==max[i]);
 assert(V(U,a+0x604)==3 && V(short,a+0x61e)==999);
 V(short,a+0x678)=-90;V(short,a+0x848)=-400;clicar(81);PASSO();
 assert(!V(short,a+0x678) && !V(short,a+0x848));
 V(short,a+0x678)=40;PASSO();assert(V(short,a+0x678)==40);
 clicar(81);V(short,a+0x678)=-45;PASSO();assert(V(short,a+0x678)==-45);
 for(U i=0;i<3;i++){
   clicar(86+i);eixo=-220;PASSO();limpar_contexto();
   ((Func)buscar("fn_247d1c"))(contexto);
   assert((int)contexto[0]==-220-110*(int)i);
   eixo=0;PASSO();assert(V(int,0x338ff90)==0);
 }
 puts("OK: All weapons, two cooldown timers and native speed input.");
 V(short,npc+0x600)=300;
 atirar(a,1);assert(HP==760);
 clicar(83);PASSO();assert(HP==800);
 atirar(a,1);assert(HP==800);
 segundo_tiro(a,1,0);outro_impacto(a,1);assert(HP==800);
 assert(!dano("batida",0x7cd034,a));assert(!dano("impacto",0x6a2a6c,a));
 dano("dano_area",0x6e9b6c,a);dano("dano_extra",0x6a2f78,a);assert(!chamadas_dano);
 assert(dano("batida",0x7cd034,npc)==90 && chamadas_dano==1);
 clicar(82);atirar(npc,2);assert(V(short,npc+0x600)==260);
 segundo_tiro(npc,2,6);segundo_tiro(npc,0,260);
 atirar(npc,0);assert(V(short,npc+0x600)==0);
 V(short,npc+0x600)=260;outro_impacto(npc,2);assert(V(short,npc+0x600)==254);
 outro_impacto(npc,0);assert(V(short,npc+0x600)==0);
 V(U,0x3038bdc)=2;V(short,npc+0x600)=300;
 atirar(npc,0);assert(V(short,npc+0x600)==260);
 atirar(a,1);assert(HP==760);segundo_tiro(a,1,6);
 assert(dano("batida",0x7cd034,a)==90);
 V(U,0x3038bdc)=0;PASSO();
 puts("OK: Native damage, both firing paths, collisions, local protection and online lockout.");
 V(Q,buscar("drive_actor"))=carro;V(Q,buscar("stride_actor"))=0;V(Q,a+0x648)=carro;
 movimento(0,carro,0);atirar(carro,1);assert(V(short,carro+0x600)==360);
 clicar(84);movimento(0,carro,0);atirar(carro,1);assert(V(short,carro+0x600)==400);
 assert(!dano("batida",0x7cd034,carro));assert(dano("batida",0x7cd034,a)==90);
 // As in Android routine 1da844, each velocity component is divided by 60.
 float *vel=(float*)(carro+0x210);vel[0]=3.f/60;vel[1]=-2;vel[2]=4.f/60;
 clicar(85);tick+=16;movimento(0,carro,0);assert(vel[0]==3.f/60);
 V(U,buscar("sprint_held"))=1;
 tick+=16;movimento(0,carro,0);
 assert(fabsf(hypotf(vel[0],vel[2])*60.f-5.72f)<0.001f);
 clicar(70);assert(strstr(ultimo,"turbo_shift=1 boosts=1"));
 float primeiro=vel[0];
 movimento(0,carro,0);assert(vel[0]==primeiro);
 tick+=200;movimento(0,carro,0);assert(vel[0]==primeiro);
 for(int i=0;i<1000;i++){tick+=16;movimento(0,carro,0);}
 assert(fabsf(vel[0]*60.f-48)<0.001f && fabsf(vel[2]*60.f-64)<0.001f && vel[1]==-2);
 vel[0]=1.5f;vel[2]=0;tick+=16;movimento(0,carro,0);assert(vel[0]==1.5f);
 vel[0]=vel[2]=0;tick+=16;movimento(0,carro,0);assert(!vel[0] && !vel[2]);
 vel[0]=0.005f;tick+=16;movimento(0,carro,0);assert(vel[0]==0.005f);
 vel[0]=-.2f;tick+=16;movimento(0,carro,0);assert(vel[0]<-.2f && !vel[2]);
 V(U,buscar("sprint_held"))=0;primeiro=vel[0];
 tick+=16;movimento(0,carro,0);assert(vel[0]==primeiro);
 clicar(85);V(U,buscar("sprint_held"))=1;
 tick+=16;movimento(0,carro,0);assert(vel[0]==primeiro);
 clicar(85);V(U,0x3038bdc)=2;
 tick+=16;movimento(0,carro,0);assert(vel[0]==primeiro);
 V(U,0x3038bdc)=0;V(U,buscar("sprint_held"))=0;movimento(0,carro,0);
 puts("OK: Native turbo scaling, Shift, timing, speed limit, rest, direction, vertical axis and online play.");
 V(Q,0x9bf708)=0x339efe0;V(Q,0x9bf728)=0x730000;V(Q,0x9bf478)=0x741000;
 V(Q,0x9bf920)=0x741010;V(Q,0x9bf070)=0x741020;V(Q,0x9bf1e0)=0x741030;
 V(Q,0x9bf9d0)=0x741040;V(Q,0x741040)=0x742000;V(Q,0x9bfdd8)=0x9d00f4;
 V(short,0x33a31b0+0xc0)=1;V(short,0x33a31b0+0xc2)=2;
 V(Q,0x339f1a8+8)=a;V(Q,0x339f1a8+16)=carro;
 V(int,0x9d4374)=35000;V(int,0x48a3ff4)=333;
 V(float,a+0x1cc)=10;V(float,a+0x1d4)=10;
 clima_extremo();assert(!V(uint8_t,0x48a4000) && !radio);
 clicar(18);tick+=1600;clima_extremo();assert(!tentativas);movimento(0,carro,0);
 clicar(18);terreno=0;clima_extremo();
 assert(!V(uint8_t,0x48a4000) && !radio && tentativas==16);
 assert(V(int,0x9d4374)==35000 && V(int,0x48a3ff4)==333);
 terreno=1;clima_extremo();assert(!radio && tentativas==16);
 clicar(18);clicar(40);clima_extremo();assert(!radio);
 clicar(18);V(U,0x3038bdc)=2;clima_extremo();assert(!radio);
 V(U,0x3038bdc)=0;clicar(18);clima_extremo();
 assert(V(uint8_t,0x48a4000)==1 && radio==1 && tentativas==17);
 float *tor=(float*)0x48a4008;
 assert(isfinite(tor[0]) && isfinite(tor[1]) && tor[4]==9);
 assert(fabsf(hypotf(tor[2],tor[3])-1)<0.001);
 assert(V(int,0x9d4374)==-1 && V(int,0x9d4370)==-1);
 printf("OK: Native tornado, invalid terrain, cancellation, online play, activation, radio and direction (%.2f, %.2f).\n",tor[2],tor[3]);
 V(uint8_t,0x48a4000)=0;clima_extremo();
 V(short,0x33a31b0+0xc2)=-1;V(Q,a+0x648)=0;
 V(Q,buscar("drive_actor"))=0;V(Q,buscar("stride_actor"))=a;PASSO();
 clicar(18);clima_extremo();assert(V(uint8_t,0x48a4000)==1 && radio==2);
 puts("OK: Native player lookup on foot and in a vehicle, request timeout.");
 clicar(70);assert(strstr(ultimo,"tornado=1") && strstr(ultimo,"armored=1"));
 clicar(43);assert(strstr(ultimo,"armored=0") && strstr(ultimo,"god=0") && strstr(ultimo,"hitkill=0"));
 assert(dano("batida",0x7cd034,carro)==90);
}

// Real explosion damage loop at 2a3680. Targets are at the center
// with no obstacles. Simulate sound and the visibility query.
static void explodir(Q alvo,Q outro,int potencia){
 limpar_contexto();
 Q sp=contexto[31];
 memset((void*)sp,0,0x100);
 contexto[0]=0x711000;contexto[13]=0x44e72000;
 contexto[20]=(Q)-1;contexto[21]=potencia;contexto[24]=contexto[32];
 contexto[25]=0x339f1a8;contexto[26]=0x710010;contexto[28]=0x710000;
 contexto[29]=sp+0xa0;V(Q,sp+0x68)=V(Q,contexto[32]+0x28);
 V(float,(Q)contexto+0x1a0)=384.0f*potencia;
 V(float,(Q)contexto+0x1b0)=16.0f*potencia;
 V(float,(Q)contexto+0x1c0)=8.0f*potencia;
 V(Q,0x339f1a8)=alvo;V(Q,0x339f1b0)=outro;V(int,0x9d0134)=1;
 for(int i=0;i<2;i++){
    Q obj=i?outro:alvo;
    V(float,V(Q,obj+0x18)+0x40c)=5000;
    V(short,obj+0x68c)=-1;V(short,obj+0x7ec)=-1;
    V(short,obj+0x5ec)=V(short,obj+0x5ee)=V(short,obj+0x830)=0;
    V(int,obj+0x5f8)=0;
    memset((void*)(obj+0x1cc),0,12);
 }
 ((Func)buscar("fn_2a3af4"))(contexto);
}
static void testar_proximidade(Q ator,Q origem,int atinge){
 limpar_contexto();
 V(Q,0x3440918)=origem;
 V(float,0x34407a4)=V(float,0x34407a8)=1;
 V(float,0x34407ac)=900;V(float,0x34407b0)=10;
 V(short,ator+0x5ec)=0;V(short,ator+0x600)=800;
 V(U,origem+0x508)=100;
 contexto[0]=ator;
 int antes=chamadas_dano;
 ((Func)buscar("fn_2e9dd4"))(contexto);
 assert(chamadas_dano==antes+atinge);
}
static void testar_explosoes(Q a){
 Q npc=0x1a20000,carro=0x1a30000;
 #define NPC V(short,npc+0x600)
 #define AUTO V(short,carro+0x600)
 V(U,0x339efe0)=0;V(U,0x3038bdc)=0;
 HP=NPC=800;PASSO();linha_livre=0;explodir(a,npc,200000);
 assert(HP==800 && NPC==800);
 linha_livre=1;explodir(a,npc,200000);
 fprintf(stderr,"Explosion without protection, player=%d NPC=%d\n",HP,NPC);
 assert(HP<=0 && NPC<=0 && V(short,a+0x5ec)>0);
 HP=NPC=800;PASSO();clicar(83);explodir(a,npc,200000);
 fprintf(stderr,"Explosion with protection, player=%d NPC=%d\n",HP,NPC);
 assert(HP==800 && NPC<=0 && !V(short,a+0x5ec) && !V(short,a+0x830));
 clicar(70);assert(strstr(ultimo,"explosions_blocked=1 "));
 NPC=800;explodir(npc,a,1000);assert(HP==800 && NPC==724);
 testar_proximidade(a,carro,0);testar_proximidade(npc,carro,1);
 V(U,0x3038bdc)=2;HP=NPC=800;explodir(a,npc,200000);assert(HP<=0 && NPC<=0);
 testar_proximidade(a,carro,1);
 V(U,0x3038bdc)=0;HP=NPC=800;clicar(83);explodir(a,npc,200000);assert(HP<=0);
 testar_proximidade(a,carro,1);
 HP=NPC=800;AUTO=400;V(Q,a+0x648)=carro;
 V(Q,buscar("drive_actor"))=carro;V(Q,buscar("stride_actor"))=0;movimento(0,carro,0);
 clicar(84);explodir(carro,npc,200000);assert(AUTO==400 && NPC<=0);
 clicar(84);NPC=800;explodir(carro,npc,200000);assert(AUTO<=0 && NPC<=0);
 puts("OK: Native explosion, nearby NPC, cover, vehicle, proximity, disabled protection and online play.");
 #undef NPC
 #undef AUTO
}
