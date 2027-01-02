#include "SONG.H"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* One cursor per track. Merging next ticks before conversion lets a
   conductor track set the tempo for simultaneous events on other tracks. */
typedef struct { unsigned pos,end; MS tick; U8 run; } Track;
static Track tr[64];
static U8 *raw;
static int byteAt(Track *t) {
    if(t->pos>=t->end) return -1;
    return raw[t->pos++];
}
static MS be(unsigned p,int n) {
    MS v=0;
    while(n--) v=(v<<8)|raw[p++];
    return v;
}
static int readVlq(Track *t,MS *v) {
    int b,i;
    *v=0;
    for(i=0;i<4;i++){
        b=byteAt(t); if(b<0) return 0;
        *v=(*v<<7)|(b&127);
        if(b<128) return 1;
    }
    return 0;
}
static const char bad[]="Damaged MIDI file or invalid event.";
static const char *parse(unsigned size,Song *dst) {
    MS len,dt,prev=0,tempo=500000UL;
    int nt,i,j,s,a,b,tag,fmt,cmd;
    unsigned off,ppqn;
    Track *t;
    double elapsed=0.0;
    dst->n=0;
    if(size<14 || memcmp(raw,"MThd",4)) return bad;
    len=be(4,4); if(len<6 || len>size-8U) return bad;
    off=(unsigned)len+8;
    fmt=(int)be(8,2); nt=(int)be(10,2); ppqn=(unsigned)be(12,2);
    if((fmt!=0 && fmt!=1)||nt<1||nt>64||(!fmt && nt!=1)||!ppqn||ppqn>32767U)
        return "Use Type 0/1 MIDI, 1-64 tracks and PPQN timing.";
    for(i=0;i<nt;i++){
        if(size-off<8 || memcmp(raw+off,"MTrk",4)) return bad;
        len=be(off+4,4); off+=8;
        if(!len || len>size-off) return bad;
        t=&tr[i]; t->pos=off; off+=(unsigned)len;
        t->end=off; t->run=0;
        if(!readVlq(t,&t->tick)) return bad;
    }
    for(;;){
        j=-1;
        for(i=0;i<nt;i++)
            if(tr[i].end && (j<0 || tr[i].tick<tr[j].tick)) j=i;
        if(j<0) break;
        t=&tr[j];
        elapsed+=(double)(t->tick-prev)*tempo/(ppqn*1000.0);
        if(elapsed>268435455.0) return "Take exceeds the timing limit.";
        prev=t->tick;
        s=byteAt(t);
        if(s<0) return bad;
        if(s<128){
            if(!t->run) return bad;
            t->pos--; s=t->run;
        }
        if(s>=240){
            t->run=0; tag=-1;
            if(s==255){tag=byteAt(t);if(tag<0) return bad;}
            else if(s!=240 && s!=247) return bad;
            if(!readVlq(t,&len)||len>t->end-t->pos) return bad;
            if(tag==81){
                if(len!=3 || !(tempo=be(t->pos,3))) return bad;
            }
            if(tag==47){ if(len) return bad; t->end=0; continue; }
            t->pos+=(unsigned)len;
        } else {
            Event *e;
            t->run=(U8)s; cmd=s&240;
            a=byteAt(t); b=(cmd==192||cmd==208)?0:byteAt(t);
            if(a<0 || b<0 || a>127 || b>127) return bad;
            if(dst->n>=LIMIT) return "More than 65536 channel events.";
            e=&dst->e[dst->n++];
            e->at=(MS)(elapsed+0.5); e->s=(U8)s; e->a=(U8)a; e->b=(U8)b; e->pad=0;
        }
        if(!readVlq(t,&dt) || dt>0xffffffffUL-prev) return bad;
        t->tick=prev+dt;
    }
    return dst->n ? NULL : "No channel events in this file.";
}
const char *readSong(const char *path,Song *dst) {
    FILE *f=fopen(path,"rb");
    long size;
    const char *err;
    if(!f) return "Cannot open MIDI file.";
    if(fseek(f,0,SEEK_END) || (size=ftell(f))<=0 || size>2097152L){
        fclose(f);return "Choose a MIDI file of 1 to 2 MB.";
    }
    rewind(f);raw=(U8*)malloc((unsigned)size);
    if(!raw){fclose(f);return "Not enough memory.";}
    err=fread(raw,1,(unsigned)size,f)==(unsigned)size?parse((unsigned)size,dst):bad;
    free(raw);fclose(f);return err;
}
/* Save a new file only. 500 PPQN at 120 BPM gives exactly one ms per
   tick. Stream output and backpatch the full big-endian track length. */
#ifdef __WATCOMC__
#include <sys/stat.h>
#include <io.h>
#include <fcntl.h>
#endif
static void delta(FILE *f,MS d) {
    U8 v[4]; int n=0;
    v[n++]=(U8)(d&127);
    while((d>>=7)!=0) v[n++]=(U8)(128|(d&127));
    while(n) fputc(v[--n],f);
}
int saveSong(const char *path,const Song *src) {
    FILE *f;
    int i,k,ok;
    long size;
    MS prev=0;
#ifdef __WATCOMC__
    int fd;
    fd=open(path,O_WRONLY|O_CREAT|O_EXCL|O_BINARY,S_IREAD|S_IWRITE); if(fd<0)return 0;
    f=fdopen(fd,"wb");
    if(!f){close(fd);return 0;}
#else
    f=fopen(path,"wbx"); if(!f)return 0;
#endif
    fwrite("MThd\0\0\0\6\0\0\0\1\1\364MTrk\0\0\0\0",1,22,f);
    for(i=0;i<src->n;i++){
        const Event *e=&src->e[i];
        if(e->at<prev||e->at-prev>0xfffffffUL){fclose(f);return 0;}
        delta(f,e->at-prev);prev=e->at;
        fputc(e->s,f);fputc(e->a,f);
        k=e->s&240;if(k!=192&&k!=208)fputc(e->b,f);
    }
    fwrite("\0\377\57\0",1,4,f);
    size=ftell(f)-22;
    ok=size>=4 && !ferror(f) && !fseek(f,18,SEEK_SET);
    if(ok)for(i=3;i>=0;i--) fputc((int)((size>>(8*i))&255),f);
    if(ferror(f)||fflush(f))ok=0;
    return fclose(f)==0 && ok;
}
int put(Song *s,Event e) {
    int i;
    if(s->n>=LIMIT)return -1;
    i=s->n++;
    while(i && s->e[i-1].at>e.at){s->e[i]=s->e[i-1];i--;}
    s->e[i]=e;return i;
}
void drop(Song *s,int i) {
    s->n--;
    memmove(s->e+i,s->e+i+1,(s->n-i)*sizeof(Event));
}
/* Refuse retriggers or nested attacks with no unique release. */
int pairEnd(const Song *s,int i) {
    int k,depth=0;
    const Event *a,*b;
    if(i<0||i>=s->n||!ON(s->e[i]))return -1;
    a=&s->e[i];
    for(k=0;k<s->n;k++){
        b=&s->e[k];if((a->s&15)!=(b->s&15)||a->a!=b->a)continue;
        if(k==i && depth)return -1;
        if(ON(*b)){if(k>i)return -1;depth++;}
        if(OFF(*b)){if(k>i)return k;if(depth)depth--;}
    }
    return -1;
}
/* i=-1 inserts a new pair, encoding the channel in the negative index. */
int changePair(Song *s,int i,int key,MS at,MS end,int vel) {
    int j=-1,k,held=0;
    Event a,b,*e;
    if(key<0||key>127||vel<1||vel>127||end<=at||end>268435455UL)return -1;
    if(i>=0){
        j=pairEnd(s,i);if(j<0)return -1;
        a=s->e[i];b=s->e[j];
    } else {
        if(i < -16 || s->n>LIMIT-2)return -1;
        a.s=(U8)(143-i);b.s=a.s-16;b.b=0;a.pad=b.pad=0;
    }
    for(k=0;k<s->n;k++){
        e=&s->e[k];
        if(k==i||k==j||e->a!=key||((e->s^a.s)&15))continue;
        if(e->at>at && held)return -1;
        if(ON(*e)){if(e->at>=at && e->at<end)return -1;if(e->at<at)held++;}
        if(OFF(*e)&&e->at<=at&&held)held--;
    }
    if(held)return -1;
    if(j>=0){drop(s,j);drop(s,i);}
    a.at=at;b.at=end;a.a=b.a=(U8)key;a.b=(U8)vel;
    k=put(s,a);
    /* Release before a same-tick retrigger. */
    j=put(s,b);
    while(j>k+1 && s->e[j-1].at==end){s->e[j]=s->e[j-1];j--;}
    s->e[j]=b;return k;
}
