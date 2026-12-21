#define _GNU_SOURCE
#define TEST_NATIVE
#include "../memstream.c"
#include <assert.h>
static unsigned forwarded;
int imports(Q *c,const char *name,void *opaque) {
    (void)opaque; ++forwarded;
    if(!strcmp(name,"fflush")) { c[0]=(Q)fflush((FILE *)c[0]); return 1; }
    if(!strcmp(name,"fclose")) { c[0]=(Q)fclose((FILE *)c[0]); return 1; }
    if(!strcmp(name,"fwrite")) { c[0]=fwrite((void *)c[0],(size_t)c[1],(size_t)c[2],(FILE *)c[3]); return 1; }
    return 0;
}
static Q ctx[104];
static Q call(const char *name,Q a,Q b,Q c,Q d) {ctx[0]=a;ctx[1]=b;ctx[2]=c;ctx[3]=d;assert(memstream_import(ctx,name,0));return ctx[0];}
int main(void) {
    char *b=0,*c=0;size_t n=0,m=0;
    FILE *f=(FILE *)call("open_memstream",(Q)&b,(Q)&n,0,0); assert(f);
    FILE *g=(FILE *)call("open_memstream",(Q)&c,(Q)&m,0,0); assert(g);
    unsigned char block[]={0,1,2,0,255};
    assert(call("fwrite",(Q)block,1,5,(Q)f)==5);
    assert(call("fflush",(Q)f,0,0,0)==0 && n==5 && !memcmp(b,block,5) && b[n]==0);
    assert(ftello(f)==5);
    assert(fwrite("abcd",1,4,g)==4);
    assert(call("fflush",0,0,0,0)==0 && m==4 && !memcmp(c,"abcd",4));
    assert(fseeko(f,1,SEEK_SET)==0 && fwrite("x",1,1,f)==1 && fseeko(f,0,SEEK_END)==0);
    block[1]='x';
    assert(call("fclose",(Q)f,0,0,0)==0 && n==5 && !memcmp(b,block,5) && b[n]==0);
    assert(call("fclose",(Q)g,0,0,0)==0 && m==4 && !strcmp(c,"abcd"));
    free(b);free(c);b=0;n=0;
    f=(FILE *)call("open_memstream",(Q)&b,(Q)&n,0,0);assert(f);
    assert(call("fclose",(Q)f,0,0,0)==0 && n==0 && b[0]==0);free(b);
    b=0;n=0;f=(FILE *)call("open_memstream",(Q)&b,(Q)&n,0,0);assert(f);
    assert(fwrite("abcdef",1,6,f)==6 && fseeko(f,2,SEEK_SET)==0);
    assert(call("fclose",(Q)f,0,0,0)==0 && n==2 && !strcmp(b,"ab"));free(b);
    f=tmpfile();assert(f);assert(call("fclose",(Q)f,0,0,0)==0);
    assert(forwarded>=3 && head==0);
    puts("OK: binary bytes, flush, offset, two streams, flush-all, close, empty, seek-back, forwarding, no remaining entries");
}
