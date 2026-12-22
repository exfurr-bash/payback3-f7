/* The PC build has no Android NewDirectByteBuffer / gallery callback.
 * Replace only the photo handoff and call GAME_PhotoDone synchronously. */
extern void *malloc(Q);
extern void free(void *);
extern int CreateDirectoryW(const W *,void *);
extern Handle CreateFileW(const W *,U,U,void *,U,U,Handle);
extern int WriteFile(Handle,const void *,U,U *,void *);
extern int CloseHandle(Handle);
extern int MoveFileExW(const W *,const W *,U);
extern int DeleteFileW(const W *);
extern U GetLastError(void);
extern void GetSystemTime(W *);
extern Q fn_5a8250(Q *); /* guest free */
extern Q fn_10d30c(Q *); /* GAME_PhotoDone */
extern Q fn_23fc78(Q *); /* original HDR to SDR conversion */
#include "photo_png.h"

static U photo_write(const PixelByte *data,U length,W *name){
    if(!CreateDirectoryW(L"Photos",0) && GetLastError()!=183)return 0;
    W utc[8],tmp[96];
    GetSystemTime(utc);
    W *p=palavra(name,L"Photos\\PB3-");
    p=digitos(p,utc[0],4);p=digitos(p,utc[1],2);p=digitos(p,utc[3],2);
    *p++='-';p=digitos(p,utc[4],2);p=digitos(p,utc[5],2);p=digitos(p,utc[6],2);
    *p++='-';p=digitos(p,utc[7],3);
    for(U i=0;i<100;i++){
        W *end=p;
        if(i){*end++='-';end=digitos(end,i,2);}
        *palavra(end,L".png")=0;
        *palavra(palavra(tmp,name),L".tmp")=0;
        /* CREATE_NEW and a move without REPLACE_EXISTING protect old photos. */
        Handle f=CreateFileW(tmp,0x40000000,0,0,1,0x80,0);
        if(f==(Handle)~0ull){
            if(GetLastError()==80)continue;
            return 0;
        }
        U written=0;
        int ok=WriteFile(f,data,length,&written,0) && written==length;
        if(!CloseHandle(f))ok=0;
        if(ok && MoveFileExW(tmp,name,0))return 1;
        U error=GetLastError();
        DeleteFileW(tmp);
        if(!ok || (error!=80 && error!=183))return 0;
    }
    return 0;
}
Q camera_photo(Q *ctx,Q dest){
    Q original=ctx[1];
    U width=(U)ctx[2],height=(U)ctx[3],length=0;
    int hdr=dest==0x50d380;
    U share=(ctx[30]==0x50d6e8 || ctx[30]==0x50d35c);
    int bgra=!hdr && (ctx[4]&255)!=0;
    W name[96];
    PixelByte *pixels=(PixelByte *)original,*converted=0,*image=0;
    if(pixels && photo_size_ok(width,height)){
        if(hdr){
            converted=malloc((Q)width*height*4);
            if(converted){
                ctx[0]=original;ctx[1]=(Q)converted;
                fn_23fc78(ctx);
            }
            pixels=converted;
        }
        image=photo_png(pixels,width,height,bgra,&length);
    }
    if(converted)free(converted);
    ctx[0]=original;
    if(original)fn_5a8250(ctx);
    U saved=image && photo_write(image,length,name);
    if(image)free(image);
    ctx[2]=share;
    fn_10d30c(ctx);
    Linha msg;msg.n=0;
    texto(&msg,saved?TR("[PB3] Photo saved locally: ","[PB3] Foto salva localmente: "):
                      TR("[PB3] Could not save camera image in Photos","[PB3] Falha ao salvar a foto em Photos"));
    if(saved)for(W *s=name;*s;s++)letra(&msg,(char)*s);
    campo(&msg," | ",width);campo(&msg,"x",height);
    if(share)texto(&msg,TR(" | local copy only"," | apenas copia local"));
    letra(&msg,'\n');
    Handle err=__acrt_iob_func(2);
    if(err){fwrite(msg.b,1,msg.n,err);fflush(err);}
    ctx[0]=saved;
    return saved;
}
