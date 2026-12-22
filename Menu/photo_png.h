/* RGB PNG from the camera's own 32-bit image. Each row is a stored
 * DEFLATE block. No external codec or desktop capture is required. */
typedef unsigned char PixelByte;

static void put32(PixelByte *p,U v){
    p[0]=(PixelByte)(v>>24);p[1]=(PixelByte)(v>>16);
    p[2]=(PixelByte)(v>>8);p[3]=(PixelByte)v;
}
static U photo_crc(const PixelByte *p,U n,const U *table){
    U c=~0u;
    while(n--) c=(c>>8)^table[(c^*p++)&255];
    return ~c;
}
static int photo_size_ok(U w,U h){
    return w && h && w<=16384 && h<=16384 && (Q)w*h<=67108864;
}
static PixelByte *photo_png(const PixelByte *src,U w,U h,int bgra,U *length){
    if(!src || !photo_size_ok(w,h))return 0;
    U row=3*w+1, size=2+h*(5+row)+4;
    PixelByte *out=malloc((Q)size+57);
    if(!out)return 0;
    U table[256];
    for(U k=0;k<256;k++){
        U c=k;
        for(U j=0;j<8;j++)c=(c>>1)^((0u-(c&1))&0xedb88320u);
        table[k]=c;
    }
    put32(out,0x89504e47);put32(out+4,0x0d0a1a0a);
    put32(out+8,13);put32(out+12,0x49484452);
    put32(out+16,w);put32(out+20,h);
    out[24]=8;out[25]=2;out[26]=out[27]=out[28]=0;
    put32(out+29,photo_crc(out+12,17,table));
    put32(out+33,size);put32(out+37,0x49444154);
    PixelByte *p=out+41;
    *p++=0x78;*p++=1;
    U a=1,b=0;
    for(U y=0;y<h;y++){
        *p++=(y+1==h);
        *p++=(PixelByte)row;*p++=(PixelByte)(row>>8);
        *p++=(PixelByte)~row;*p++=(PixelByte)(~row>>8);
        PixelByte *start=p;
        *p++=0;
        for(U x=0;x<w;x++,src+=4){
            *p++=src[bgra?2:0];*p++=src[1];*p++=src[bgra?0:2];
        }
        for(;start<p;start++){
            a+=*start;if(a>=65521)a-=65521;
            b+=a;if(b>=65521)b-=65521;
        }
    }
    put32(p,(b<<16)|a);p+=4;
    put32(p,photo_crc(out+37,size+4,table));
    put32(p+4,0);put32(p+8,0x49454e44);put32(p+12,0xae426082);
    *length=size+57;
    return out;
}
