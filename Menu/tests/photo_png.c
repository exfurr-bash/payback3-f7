/* Exercise the actual freestanding encoder on Linux without the game. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef unsigned int U;
typedef unsigned long long Q;
#include "../photo_png.h"

int main(int argc, char **argv){
    assert(argc==3);
    const U w=257,h=3;
    U size=0;
    PixelByte data[257*3*4];
    for(U i=0;i<w*h;i++){
        data[4*i]=(PixelByte)i;
        data[4*i+1]=(PixelByte)(i/w+50);
        data[4*i+2]=(PixelByte)(255-i);
        data[4*i+3]=(PixelByte)(i*31);
    }
    assert(!photo_png(NULL,w,h,0,&size));
    assert(!photo_png(data,0,h,0,&size));
    assert(!photo_png(data,w,0,0,&size));
    assert(!photo_png(data,~0u,1,0,&size));
    assert(!photo_png(data,16384,16384,0,&size));
    for(int swap=0;swap<2;swap++){
        PixelByte *img=photo_png(data,w,h,swap,&size);
        assert(img);
        FILE *out=fopen(argv[swap+1],"wb");
        assert(out && fwrite(img,1,size,out)==size);
        assert(fclose(out)==0);
        free(img);
    }
    return 0;
}
