/* Compatibility extension for the known Payback 3 PC 1.2.1 beta.
 * Uses a host CRT binary temporary stream; publishes guest-readable heap
 * buffers at fflush/fclose. Unrelated imports are forwarded unchanged. */
#ifdef TEST_NATIVE
#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <errno.h>
typedef FILE Stream;
typedef pthread_mutex_t Lock;
#define LOCK_INIT PTHREAD_MUTEX_INITIALIZER
#define AcquireSRWLockExclusive pthread_mutex_lock
#define ReleaseSRWLockExclusive pthread_mutex_unlock
#define _fseeki64 fseeko
#define _ftelli64 ftello
#define _errno() (&errno)
#else
typedef void Stream;
typedef void *Lock;
#define LOCK_INIT 0
typedef unsigned long long size_t;
extern int strcmp(const char *, const char *);
extern void *malloc(size_t);
extern void free(void *);
extern Stream *tmpfile(void);
extern int fclose(Stream *);
extern int fflush(Stream *);
extern int ferror(Stream *);
extern size_t fread(void *,size_t,size_t,Stream *);
extern int _fseeki64(Stream *,long long,int);
extern long long _ftelli64(Stream *);
extern int *_errno(void);
extern void AcquireSRWLockExclusive(Lock *);
extern void ReleaseSRWLockExclusive(Lock *);
#endif

typedef unsigned long long Q;
extern int imports(Q *,const char *,void *);

typedef struct Entry {
    Stream *fp;
    char **out;
    size_t *len;
    char *published;
    struct Entry *next;
} Entry;
static Lock lock=LOCK_INIT;
static Entry *head;

static void guest_error(Q *ctx,int e) {
    if(ctx[32]) *(int *)(ctx[32]+0x100)=e;
}
static int host_error(void) { int e=*_errno(); return e?e:5; }
static Entry **find(Stream *fp) {
    Entry **p=&head;
    while(*p && (*p)->fp!=fp) p=&(*p)->next;
    return p;
}
/* Read back only the logical extent to publish; restore the stream offset. */
static int snapshot(Entry *e,char **out,size_t *n) {
    Stream *fp=e->fp;
    if(ferror(fp)) return 5;
    if(fflush(fp)) return host_error();
    long long pos=_ftelli64(fp);
    if(pos<0) return host_error();
    if(_fseeki64(fp,0,2)) return host_error();
    long long end=_ftelli64(fp);
    if(end<0) { int er=host_error(); _fseeki64(fp,pos,0); return er; }
    size_t len=(size_t)(pos<end?pos:end);
    if(len==(size_t)-1) { _fseeki64(fp,pos,0); return 12; }
    char *b=(char *)malloc(len+1);
    if(!b) { _fseeki64(fp,pos,0); return 12; }
    int err=0;
    if(_fseeki64(fp,0,0)) err=host_error();
    else if(len && fread(b,1,len,fp)!=len) err=5;
    if(_fseeki64(fp,pos,0) && !err) err=host_error();
    if(err) { free(b); return err; }
    b[len]=0; *out=b; *n=len; return 0;
}
static void publish(Entry *e,char *b,size_t n) {
    free(e->published);
    e->published=b; *e->out=b; *e->len=n;
}
int memstream_import(Q *ctx,const char *name,void *opaque) {
    if(!strcmp(name,"open_memstream")) {
        char **out=(char **)ctx[0]; size_t *len=(size_t *)ctx[1];
        ctx[0]=0;
        if(!out || !len) { guest_error(ctx,22); return 1; }
        Entry *e=(Entry *)malloc(sizeof(*e));
        if(!e) { guest_error(ctx,12); return 1; }
        Stream *fp=tmpfile();
        if(!fp) { int er=host_error(); free(e); guest_error(ctx,er); return 1; }
        e->fp=fp; e->out=out; e->len=len; e->published=0;
        AcquireSRWLockExclusive(&lock);
        e->next=head; head=e;
        ReleaseSRWLockExclusive(&lock);
        ctx[0]=(Q)fp; return 1;
    }
    int close=!strcmp(name,"fclose");
    int flush=!strcmp(name,"fflush");
    if(!close && !flush) return imports(ctx,name,opaque);
    Stream *fp=(Stream *)ctx[0];
    if(flush && !fp) {
        int handled=imports(ctx,name,opaque), err=0;
        AcquireSRWLockExclusive(&lock);
        for(Entry *e=head;e;e=e->next) {
            char *b=0; size_t n=0; int er=snapshot(e,&b,&n);
            if(er) err=er; else publish(e,b,n);
        }
        ReleaseSRWLockExclusive(&lock);
        if(err) { guest_error(ctx,err); ctx[0]=(Q)-1; return 1; }
        return handled;
    }
    AcquireSRWLockExclusive(&lock);
    Entry **p=find(fp), *e=*p;
    if(!e) { ReleaseSRWLockExclusive(&lock); return imports(ctx,name,opaque); }
    char *b=0; size_t n=0; int err=snapshot(e,&b,&n);
    if(close) {
        if(fclose(fp) && !err) err=host_error();
        *p=e->next;
    }
    if(!err) publish(e,b,n); else free(b);
    if(close) {
        /* On error don't expose a stale buffer as a successful save. */
        if(err) { free(e->published); *e->out=0; *e->len=0; }
        free(e);
    }
    ReleaseSRWLockExclusive(&lock);
    if(err) guest_error(ctx,err);
    ctx[0]=err?(Q)-1:0;
    return 1;
}
