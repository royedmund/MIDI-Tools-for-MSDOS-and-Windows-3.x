/* GAIA Studio 2.00 - Roland SH-01 keyboard and Sound Blaster MIDI. */
#include <signal.h>
#include <stdarg.h>
#include <ctype.h>
/* Begin BEAT.H */
/* Shared pattern model. All file fields are bytes for portable layout.
   Keep channel, input mapping and accents separate from the hit grid. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#ifdef __WATCOMC__
#include <io.h>
#else
#include <unistd.h>
#define O_BINARY 0
#endif
typedef unsigned char U8;
typedef struct { U8 steps, hit[8][32]; } Pattern;
typedef struct {
 U8 tag[4],bpm,swing,channel,input,pad[8],key[8],vel[8],mute[8];
 U8 click,level,count,meter,sub,tone;
 U8 bars,order[32],repeat[32];
 Pattern pat[32];
} Kit;

static Kit k,stage;
static Pattern clip;
static int song,slot,row,col,dirty,solo=-1,bar;
static int note[8]={36,39,38,42,45,46,50,51};
static const char *name[8]={"Bass drum","Clap","Snare","Closed hat","Low tom","Open hat","High tom","Cymbal"};
static char status[100]="Ready";
static int audible(int i){return solo<0?!k.mute[i]:i==solo;}
/* New key assignments follow the GAIA GM percussion pitches.
   Keep the existing four-byte project signature for saved patterns. */
static void init(void){
 int i;
 memset(&k,0,sizeof k);memcpy(k.tag,"RD19",4);k.bpm=120;k.swing=50;
 k.input=k.channel=10;k.level=40;k.meter=4;k.bars=1;
 for(i=0;i<8;i++){k.pad[i]=i;k.key[i]=note[i];k.vel[i]=90;}
 for(i=0;i<32;i++){k.pat[i].steps=16;k.repeat[i]=1;k.order[i]=i;}
}
static int valid(Kit *a){
 int i,j,b;
 if(memcmp(a->tag,"RD19",4)||a->bpm<30||a->bpm>240||a->swing<50||a->swing>75||
 !a->input||a->input>16||!a->channel||a->channel>16||a->bars<1||a->bars>32||
 a->click>1||a->level>63||a->count>4||a->meter<1||a->meter>8||a->tone>2||a->sub>2)return 0;
 for(i=0;i<8;i++){
  if(a->pad[i]>7||a->key[i]>127||a->mute[i]>1||!a->vel[i]||a->vel[i]>127)return 0;
  for(j=0;j<i;j++)if(a->pad[i]==a->pad[j]||a->key[i]==a->key[j])return 0;
 }
 for(b=0;b<32;b++){
  if(a->order[b]>31||!a->repeat[b]||a->repeat[b]>16||
     (a->pat[b].steps!=16&&a->pat[b].steps!=32))return 0;
  for(i=0;i<8;i++)for(j=0;j<32;j++)if(a->pat[b].hit[i][j]>127)return 0;
 }
 return 1;
}
static char project[16]="NEW.R19";
static int loadProject(const char *path){
 FILE *f=fopen(path,"rb");int ok;
 if(!f)return 0;
 ok=fread(&stage,1,sizeof stage,f)==sizeof stage&&getc(f)==EOF&&!ferror(f);
 fclose(f);if(!ok||!valid(&stage))return 0;
 stage.channel=10; /* Project rows drive the GM kit. File channels are independent. */
 k=stage;dirty=bar=col=slot=song=0;solo=-1;return 1;
}
/* One pair always spans an eighth. Both playback and MIDI export use
   480 PPQN. At 50 percent both sixteenths last 120 ticks. */
static int ticks(int step){
 int first=(240*k.swing+50)/100;
 return step&1?240-first:first;
}
static void big(FILE *f,unsigned long x,int n){
 while(n--)putc((int)(x>>(n*8))&255,f);
}
static void vlq(FILE *f,unsigned long x){
 U8 a[4];int n=0;a[n++]=x&127;
 while((x>>=7)!=0)a[n++]=(x&127)|128;
 while(n)putc(a[--n],f);
}
static int exportMidi(FILE *f){
 int a,r,i,j,v,which;unsigned long delta=0;long size;
 Pattern *p;
 fwrite("MThd\0\0\0\6\0\0\0\1\1\340MTrk\0\0\0\0",1,22,f);
 fwrite("\0\377\121\3",1,4,f);big(f,60000000UL/k.bpm,3);
 for(a=0;a<(song?k.bars:1);a++)for(r=0;r<(song?k.repeat[a]:1);r++){
  which=song?k.order[a]:slot;p=&k.pat[which];
  for(j=0;j<p->steps;j++){
   int phase;
   for(phase=0;phase<2;phase++){
    for(i=0;i<8;i++)if((v=p->hit[i][j])&&audible(i)){
     vlq(f,delta);delta=0;putc((phase?127:143)+k.channel,f);
     putc(note[i],f);putc(phase?0:v,f);
    }
    delta+=phase?ticks(j)-24:24;
   }
  }
 }
 vlq(f,delta);fwrite("\377\57\0",1,3,f);
 size=ftell(f)-22;if(size<0||fseek(f,18,SEEK_SET))return 0;
 big(f,size,4);return !ferror(f);
}
static int saveProject(const char *p,int mid){
 FILE *f;int fd,ok;
 fd=open(p,O_CREAT|O_EXCL|O_WRONLY|O_BINARY,S_IREAD|S_IWRITE);
 if(fd<0)return 0;
 f=fdopen(fd,"wb");if(!f){close(fd);return 0;}
 ok=mid?exportMidi(f):fwrite(&k,1,sizeof k,f)==sizeof k;
 if(ferror(f)||fflush(f))ok=0;
 if(fclose(f)||!ok)return 0;
 if(!mid)dirty=0;
 return 1;
}
/* End BEAT.H */
#ifndef HOST_TEST
static void audioSlice(void);
/* Begin VIDEO.H */
/* DOS/4GW maps the first megabyte. Use conventional VESA windows, no LFB.
   Only accept 1024x768 8-bit with a writable A000 window and 1024 pitch. */
#include <i86.h>
#include <conio.h>
#include <string.h>
typedef unsigned char Byte;
static Byte pixels[768][1024],last[768][1024];
static int stride,selectedBank=-1,failed;
static unsigned short *vb;
static int bios(int a,int b,int c,int d){
 union REGS r;
 memset(&r,0,sizeof r);r.w.ax=a;r.w.bx=b;r.w.cx=c;r.w.dx=d;
 int386(0x10,&r,&r);return r.w.ax;
}
/* DPMI simulated real-mode interrupt frame, offsets per 0300h. */
static Byte font[4096];
static int vinfo(unsigned seg){
 union REGS r;
 struct SREGS s;
 unsigned short frame[26];
 memset(frame,0,sizeof frame);
 segread(&s);s.es=s.ds;
 memset(&r,0,sizeof r);
 frame[14]=0x4f01;frame[12]=0x105;frame[17]=seg;
 r.w.ax=0x300;r.w.bx=16;r.x.edi=(unsigned)frame;
 int386x(0x31,&r,&r,&s);
 if(r.x.cflag||frame[14]!=79)return 0;
 memset(frame,0,sizeof frame);frame[14]=0x1130;frame[8]=0x600;
 segread(&s);s.es=s.ds;
 memset(&r,0,sizeof r);r.w.ax=0x300;r.w.bx=16;r.x.edi=(unsigned)frame;
 int386x(0x31,&r,&r,&s);
 if(r.x.cflag||!frame[17])return 0;
 memcpy(font,(void*)(((unsigned)frame[17]<<4)+frame[4]),4096);
 return 1;
}
static int video(void){
 union REGS r;
 unsigned sel;
 int ok;
 memset(&r,0,sizeof r);
 r.w.ax=0x100;r.w.bx=16;int386(0x31,&r,&r);
 if(r.x.cflag)return 0;
 sel=r.w.dx;vb=(unsigned short *)((unsigned)r.w.ax<<4);
 ok=vinfo(r.w.ax)&&(vb[0]&17)==17&&(vb[1]&5)==5&&vb[2]&&64%vb[2]==0&&vb[3]==64&&vb[4]==0xa000&&vb[8]==1024&&vb[9]==1024&&vb[10]==768&&((Byte*)vb)[25]==8;
 if(ok)stride=64/vb[2];
 r.w.ax=0x101;r.w.dx=sel;int386(0x31,&r,&r);
 return ok&&bios(0x4f02,0x105,0,0)==79;
}
static void box(int x,int y,int w,int h,int c){
 while(h-->0)memset(pixels[y++]+x,c,w);
}
/* Only compare system RAM. Split widely separated changes (for example,
   the old and new playhead) instead of copying the gap over the bus. */
#ifndef VGA_WINDOW
#define VGA_WINDOW ((Byte *)0xa0000)
#endif
static int reuseGrid,oldHead=-1,newHead=-1;
static void sendSpan(int y,int x,int end){
 int b=y>>6;
 if(selectedBank!=b){
  if(bios(0x4f05,0,0,b*stride)!=79){failed=1;return;}
  selectedBank=b;
 }
 memcpy(VGA_WINDOW+(y&63)*1024+x,pixels[y]+x,end-x);
 memcpy(last[y]+x,pixels[y]+x,end-x);
}
static void changes(int y,int lo,int hi){
 int x,first=-1,end=0;
 if(!memcmp(last[y]+lo,pixels[y]+lo,hi-lo))return;
 for(x=lo;x<hi;x+=16){
  if(!memcmp(last[y]+x,pixels[y]+x,16))continue;
  if(first>=0&&x-end>16){
   sendSpan(y,first,end);
   if(failed)return;
   first=-1;
  }
  if(first<0)first=x;
  end=x+16;
 }
 if(first>=0)sendSpan(y,first,end);
}
/* The cursor is two pixels wide and may straddle a DWORD boundary. */
static void headSpan(int y,int x){
 int a=x&~3,b=(x+5)&~3;
 if(memcmp(last[y]+a,pixels[y]+a,b-a))sendSpan(y,a,b);
}
static void flip(void){
 int y;
 for(y=0;y<768&&!failed;y++){
  if(!(y&15))audioSlice();
  if(reuseGrid&&y>=174&&y<606){
   changes(y,0,208);
   if(!failed)headSpan(y,oldHead);
   if(!failed&&oldHead!=newHead)headSpan(y,newHead);
  }else changes(y,0,1024);
 }
 oldHead=newHead;
}
/* End VIDEO.H */
/* Begin SOUND.H */
/* PIT 0 mode 2 at standard BIOS frequency. Read the counter and tick
   together. No IRQ hooks. Account for the BIOS midnight reset. */
static unsigned long now(void){
 static unsigned prev,ms,frac;
 volatile unsigned *biosclock=(volatile unsigned*)0x46c;
 unsigned a,b,t,dt;
 do{
  a=*biosclock;outp(0x43,0);b=inp(0x40);b|=inp(0x40)<<8;
 }while(a!=*biosclock);
 t=(a<<16)+((0-b)&65535);dt=t-prev;prev=t;
 if(dt<1193182){frac+=dt*1000;ms+=frac/1193182;frac%=1193182;}
 return ms;
}
static int base,online,dspReady,opl,held;
static void pit(int ctrl){outp(0x43,ctrl);outp(0x40,0);outp(0x40,0);}
static void fm(int reg,int val){
 int i;outp(0x388,reg);for(i=0;i<6;i++)inp(0x388);
 outp(0x389,val);for(i=0;i<36;i++)inp(0x388);
}
static void off(void){if(opl)fm(0xb0,0);opl=0;}
static void click(int accent){
 if(!dspReady)return;
 off();opl=1;fm(0x20,1);fm(0x23,1);fm(0x40,k.tone==0?63:k.tone==1?30:20);
 fm(0x43,63-k.level);fm(0x60,240);fm(0x63,240);fm(0x80,255);fm(0x83,255);
 fm(0xc0,0);fm(0xa0,88+k.tone*48);fm(0xb0,accent?58:54);
}
static int reset(void){
 int i;unsigned start;
 outp(base+6,1);for(i=0;i<64;i++)inp(base+6);
 outp(base+6,0);start=now();
 do{if(inp(base+14)&128)return inp(base+10)==170;}while(now()-start<100);
 return 0;
}
/* DSP commands are always unprefixed. Only MIDI data bytes in the
   optional polled transport get the separate 38h transmit command. */
static int byteMode;
static int dspWrite(int v){
 unsigned t;
 if(!online)return 0;
 t=now();while(inp(base+12)&128)if(now()-t>50){
  online=0;strcpy(status,"DSP timeout - check MIDI. Reset receiver if notes hang.");return 0;
 }
 outp(base+12,v);return 1;
}
static int tx(int v){
 if(byteMode&&!dspWrite(0x38))return 0;
 return dspWrite(v);
}
static void connectSB(void){
 char *s=getenv("BLASTER");unsigned t;int n=0;
 if(!s)return;
 while(*s&&*s!='A'&&*s!='a')s++;
 if(!*s)return;
 base=strtol(s+1,NULL,16);
 if(base<0x210||base>0x280||(base&15)){base=0;return;}
 if(!reset())return;
 dspReady=1;online=1;if(!dspWrite(225))return;t=now();
 while(n<2&&now()-t<100)if(inp(base+14)&128){
  int v=inp(base+10);if(!n&&v<2)break;n++;
 }
 if(n!=2)online=0;else dspWrite(byteMode?0x30:0x34);
}
static void voice(int i,int v){
 if(!tx((v?143:127)+k.channel)||!tx(note[i])||!tx(v))return;
 if(v)held|=1<<i;else held&=~(1<<i);
}
static void release(void){
 int i;off();for(i=0;i<8;i++)if(held&(1<<i))voice(i,0);
 held=0;
}
/* End SOUND.H */
#endif

static int running,rec,learn,part,rep,current,step,beat,pre,confirm,inLibrary;
static unsigned lastms,elapsed,nextStep,nextClick,gate,blink,startStep;
static int mx=512,my=384,mouse,buttons,refresh=1,quit;
static volatile sig_atomic_t interrupted;
static void cancel(int sig){(void)sig;interrupted=1;}
static void say(const char *s){strcpy(status,s);refresh=1;}
static void stop(void){
 running=rec=learn=0;step=-1;release();say("Stopped");
}
static void applyDrumLevel(void);
static void start(int capture){
 stop();applyDrumLevel();part=rep=beat=0;
 if(capture)song=0;
 current=song?k.order[0]:slot;
 rec=capture;running=1;elapsed=nextClick=0;
 pre=capture?k.count*k.meter*480:0;
 nextStep=pre;lastms=now();say(rec?"Recording keys - R ends capture":"Playing");
}
/* Use 60000 units per MIDI tick; 480 ticks per beat. Separate deadlines
   keep swing out of the click. Rebase every 32 beats before overflow. */
static void service(void){
 unsigned t=now(),dt=t-lastms;
 int i;
 if((held||opl)&&t-gate>=24)release();
 if(!running)return;
 lastms=t;
 if(dt>200){stop();say("Timing interrupted - stopped");return;}
 elapsed+=dt*k.bpm*480;
 if(elapsed>=15360UL*60000){
  elapsed-=15360UL*60000;nextClick-=15360;nextStep-=15360;startStep-=15360;
 }
 while(elapsed/60000>=nextClick){
  int quarter=beat%(1<<k.sub)==0;
  if(k.click||nextClick<(unsigned)pre){click(beat%(k.meter<<k.sub)==0);gate=t;}
  if(quarter){blink=t;refresh=1;}
  beat++;nextClick+=480>>k.sub;
 }
 while(elapsed/60000>=nextStep){
  if(pre){pre=0;beat=1;}
  if(++step>=k.pat[current].steps){
   step=0;
   if(song){
    if(++rep>=k.repeat[part]){rep=0;part=(part+1)%k.bars;}
    current=k.order[part];
   }else current=slot;
  }
  for(i=0;i<8;i++)if(audible(i)&&k.pat[current].hit[i][step])
    voice(i,k.pat[current].hit[i][step]);
  startStep=nextStep;nextStep+=ticks(step);gate=t;refresh=1;
 }
}
static void tap(void){
 static unsigned prev;unsigned t=now(),d=t-prev;
 prev=t;if(d>=250&&d<=2000){k.bpm=(60000+d/2)/d;dirty=1;refresh=1;}
}
static void pad(int key,int v){
 int i,j;
 if(learn){
  int p=k.pad[row];
  for(i=0;i<8;i++)if(k.key[i]==key)k.key[i]=k.key[p];
  k.key[p]=key;dirty=1;learn=0;say("Key learned");
 }
 for(i=0;i<8;i++)if(k.key[k.pad[i]]==key){
  row=i;refresh=1; /* No immediate echo to the source keyboard. */
  if(rec&&step>=0){
   j=step;
   if((elapsed/60000-startStep)*2>=nextStep-startStep)j=(j+1)%k.pat[current].steps;
   k.pat[current].hit[i][j]=v;dirty=1;col=j;
  }
  return;
 }
}
static int drums;
/* Begin TAKE.H */
/* Shared performance engine. Views only affect the command dispatcher.
   Keep the original take immutable during playback and capture layers. */
/* Begin SONG.C */
/* Begin SONG.H */
/* Timed events in flat DOS memory. U8 is defined above. */
#ifndef SONG_H
#define SONG_H
#define LIMIT 65536
typedef unsigned long MS;
typedef struct { MS at; U8 s,a,b,pad; } Event;
#include <time.h>
typedef struct { char field[4][49]; } Details;
typedef struct { int n; Event e[LIMIT]; Details info; int bpm; } Song;
static int form,field,fresh,invalid;
static Details draft;
#define ON(v) (((v).s&240)==144 && (v).b)
#define OFF(v) (((v).s&240)==128 || (((v).s&240)==144 && !(v).b))
const char *readSong(const char *path,Song *dst);
int saveSong(const char *path,const Song *src);
int pairEnd(const Song *song,int i);
int put(Song *song,Event e);
void drop(Song *song,int i);
int changePair(Song *song,int i,int pitch,MS at,MS end,int vel);
#endif
/* End SONG.H */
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
/* Bounded printable labels only. Ignore unrelated text events. */
static void getLabel(Details *info,int tag,U8 *p,MS n){
 int f,i;
 if(tag==3)f=1;
 else if(tag==1&&n>=8&&!memcmp(p,"Author: ",8)){f=2;p+=8;n-=8;}
 else if(tag==1&&n>=6&&!memcmp(p,"Date: ",6)){f=3;p+=6;n-=6;}
 else return;
 if(info->field[f][0])return;
 for(i=0;i<48&&(MS)i<n;i++)info->field[f][i]=p[i]>=32&&p[i]<127?p[i]:' ';
}
static int limit(int,int,int);
static const char bad[]="Damaged MIDI file or invalid event.";
static const char *parse(unsigned size,Song *dst) {
    MS len,dt,prev=0,tempo=500000UL;
    int nt,i,j,s,a,b,tag,fmt,cmd;
    unsigned off,ppqn;
    Track *t;
    double elapsed=0.0;
    dst->n=0;dst->bpm=120;memset(&dst->info,0,sizeof dst->info);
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
            if(!prev)getLabel(&dst->info,tag,raw+t->pos,len);
            if(tag==81){
                if(len!=3 || !(tempo=be(t->pos,3))) return bad;
                if(!prev)dst->bpm=limit((int)((60000000UL+tempo/2)/tempo),30,240);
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
/* Save a new file only. Write a fixed tempo and convert absolute milliseconds
   to near-millisecond ticks so rounding never accumulates. Stream output and backpatch the full big-endian track length. */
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
    int i,cmd,ok;
    MS us=(60000000UL+k.bpm/2)/k.bpm,ppqn=us/1000;
    char label[64];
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
    fwrite("MThd\0\0\0\6\0\0\0\1",1,12,f);big(f,ppqn,2);
    fwrite("MTrk\0\0\0\0",1,8,f);
    fwrite("\0\377\121\3",1,4,f);big(f,us,3);
    for(i=1;i<=3;i++)if(src->info.field[i][0]){
        sprintf(label,"%s%.48s",i==1?"":i==2?"Author: ":"Date: ",src->info.field[i]);
        fputc(0,f);fputc(255,f);fputc(i==1?3:1,f);
        fputc((int)strlen(label),f);fputs(label,f);
    }
    for(i=0;i<src->n;i++){
        const Event *e=&src->e[i];
        MS tick=(MS)((double)e->at*1000.0*ppqn/us+0.5);
        if(tick<prev||tick-prev>0xfffffffUL){fclose(f);return 0;}
        delta(f,tick-prev);prev=tick;
        fputc(e->s,f);fputc(e->a,f);
        cmd=e->s&240;if(cmd!=192&&cmd!=208)fputc(e->b,f);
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
/* End SONG.C */
static Song take,work,undoTake;
static int routeAsk; /* Explicit GM initialisation prompt only. */
static int naming,roll,focus,playing,capture,changed,undoOK,cursor,browse;
static int selected=-1, pitch=60,vel=90,length=250,scale=10;
static MS origin,pos,mark,paintTime,testAt;
static int testPitch,testCh=-1,used,muted[16],program[16],active[16];
static int pedal[16],recorded[16][128];
static char title[32]="Untitled";
static const char *gm[]={
/* Begin GM.H */
"Acoustic Grand",
"Bright Piano",
"Electric Grand",
"Honky-tonk",
"Electric Piano 1",
"Electric Piano 2",
"Harpsichord",
"Clavinet",
"Celesta",
"Glockenspiel",
"Music Box",
"Vibraphone",
"Marimba",
"Xylophone",
"Tubular Bells",
"Dulcimer",
"Drawbar Organ",
"Percussive Organ",
"Rock Organ",
"Church Organ",
"Reed Organ",
"Accordion",
"Harmonica",
"Tango Accordion",
"Nylon Guitar",
"Steel Guitar",
"Jazz Guitar",
"Clean Guitar",
"Muted Guitar",
"Overdrive Guitar",
"Distortion Guitar",
"Guitar Harmonics",
"Acoustic Bass",
"Finger Bass",
"Pick Bass",
"Fretless Bass",
"Slap Bass 1",
"Slap Bass 2",
"Synth Bass 1",
"Synth Bass 2",
"Violin",
"Viola",
"Cello",
"Contrabass",
"Tremolo Strings",
"Pizzicato Strings",
"Orchestral Harp",
"Timpani",
"String Ensemble 1",
"String Ensemble 2",
"Synth Strings 1",
"Synth Strings 2",
"Choir Aahs",
"Voice Oohs",
"Synth Voice",
"Orchestra Hit",
"Trumpet",
"Trombone",
"Tuba",
"Muted Trumpet",
"French Horn",
"Brass Section",
"Synth Brass 1",
"Synth Brass 2",
"Soprano Sax",
"Alto Sax",
"Tenor Sax",
"Baritone Sax",
"Oboe",
"English Horn",
"Bassoon",
"Clarinet",
"Piccolo",
"Flute",
"Recorder",
"Pan Flute",
"Blown Bottle",
"Shakuhachi",
"Whistle",
"Ocarina",
"Square Lead",
"Saw Lead",
"Calliope Lead",
"Chiff Lead",
"Charang Lead",
"Voice Lead",
"Fifths Lead",
"Bass + Lead",
"New Age Pad",
"Warm Pad",
"Polysynth Pad",
"Choir Pad",
"Bowed Pad",
"Metallic Pad",
"Halo Pad",
"Sweep Pad",
"Rain",
"Soundtrack",
"Crystal",
"Atmosphere",
"Brightness",
"Goblins",
"Echoes",
"Sci-Fi",
"Sitar",
"Banjo",
"Shamisen",
"Koto",
"Kalimba",
"Bagpipe",
"Fiddle",
"Shanai",
"Tinkle Bell",
"Agogo",
"Steel Drums",
"Woodblock",
"Taiko Drum",
"Melodic Tom",
"Synth Drum",
"Reverse Cymbal",
"Guitar Fret Noise",
"Breath Noise",
"Seashore",
"Bird Tweet",
"Telephone",
"Helicopter",
"Applause",
"Gunshot",
/* End GM.H */
};
static void send3(int s,int a,int b){
 /* Preserve the source channel, including GM drums on 10. */
 if(!tx(s)||!tx(a))return;
 if((s&240)!=192&&(s&240)!=208)tx(b);
}
/* GAIA level trim. Keep absolute file volume separate so repeated
   clicks and fades never scale a previously rounded value. */
static int drumPct=85,rawDrum=100,levelSent;
static void applyDrumLevel(void){
 send3(0xb9,7,(rawDrum*drumPct+50)/100);
 levelSent=1;
}
static void emit(int s,int a,int b){
 int c=s&15;
 used|=1<<c;
 if(s==0xb9&&a==7){rawDrum=b;applyDrumLevel();return;}
 if(s==0x99&&b&&!levelSent)applyDrumLevel();
 if((s&240)==192)program[c]=a;
 if((s&240)==144&&b)active[c]++;
 if(((s&240)==128||((s&240)==144&&!b))&&active[c])active[c]--;
 send3(s,a,b);
}
/* Two passes use exactly the same file, driver and GAIA routing.
   Measure the delay to dispatch, not synthesiser latency or wire time. */
static int bench,lateCount,hitCount,lastBench;
static MS worst;
static void reportPass(void){
 if(!bench)return;
 lastBench=bench;bench=0;refresh=1;
 sprintf(status,"%s   %d hits   >10ms: %d   Peak: %lu ms   F8 normal / F9 static / GAIA",
  lastBench==1?"Normal":"Static",hitCount,lateCount,worst);
}
static void checkpoint(void){undoTake=take;undoOK=1;}
static void silence(int c){
 send3(176+c,64,0);send3(176+c,123,0);active[c]=0;
}
/* Armed layers have their own ordered buffer. The backing performance
   stays immutable. Merge backwards once on stop to avoid moving tens
   of thousands of backing events for each incoming keyboard message. */
static Song layer;
static int arm=-1,monitor,picker,choicePC,quant,countBars,waiting;
/* Live display is independent of echo and the sorted recording buffer.
   Index each held note by channel and pitch. The display can therefore
   continue polling input while drawing without moving existing bars. */
typedef struct { MS start,end; U8 ch,key; } LiveBar;
static LiveBar barsLive[LIMIT];
static int liveIndex[16][128],liveCount,priorFocus;
static void previewInput(Event e){
 int ch=e.s&15,n=liveIndex[ch][e.a];
 if(!ON(e)&&!OFF(e))return;
 if(n>=0){barsLive[n].end=e.at;liveIndex[ch][e.a]=-1;}
 if(ON(e)&&liveCount<LIMIT){
  LiveBar *bar=&barsLive[liveCount];
  bar->start=e.at;bar->end=0xffffffffUL;bar->ch=ch;bar->key=e.a;
  liveIndex[ch][e.a]=liveCount++;
 }
}
static MS countStart,leadMs;
static int countBeat,shiftKey[128];
static MS lastEnd[128];
static void mergeLayer(void){
 int a=take.n,b=layer.n,n=a+b;
 if(!b)return;
 take.n=n;
 while(b){
  --n;
  if(a&&take.e[a-1].at>layer.e[b-1].at){--a;take.e[n]=take.e[a];}
  else take.e[n]=layer.e[--b];
 }
 layer.n=0;changed=1;
}
static MS shifted(int key,MS t){
 int d=shiftKey[key];
 if(d<0&&(MS)(-d)>t)return 0;
 return t+d;
}
static void finishTake(void){
 int i,j;
 if(capture){
  /* Close notes held at Stop. Reserve enough space during capture. */
  for(i=0;i<16;i++){
   for(j=0;j<128;j++)if(recorded[i][j]){
    Event e;e.at=arm<0?pos+1:shifted(j,pos+1);e.s=128+i;e.a=j;e.b=e.pad=0;put(&layer,e);
   }
   if(pedal[i]){
    Event e;e.at=pos+1;e.s=175+pedal[i];e.a=64;e.b=e.pad=0;put(&layer,e);
   }
  }
 }
 if(capture)mergeLayer();
 waiting=0;
 for(i=0;i<16;i++)if(used&(1<<i))silence(i);
 memset(recorded,0,sizeof recorded);
 memset(pedal,0,sizeof pedal);
 testCh=-1;playing=capture=used=0;refresh=1;
}
static MS clickTime;
static unsigned phase,beatNo;
static void transport(int record){
 if(playing){finishTake();say("Take stopped");return;}
 if(!record&&!take.n){say("L opens MIDI files. R starts a take.");return;}
 if(record&&take.n>=LIMIT-2064){say("Take too full for another layer");return;}
 finishTake();
 if(record){
  checkpoint();layer.n=0;liveCount=0;memset(liveIndex,255,sizeof liveIndex);
  memset(shiftKey,0,sizeof shiftKey);memset(lastEnd,0,sizeof lastEnd);
  if(arm>=0){arm=focus;muted[arm]=0;}
 }
 work=take;cursor=0;playing=1;capture=record;pos=0;selected=-1;
 rawDrum=100;levelSent=0;
 if(running)applyDrumLevel();
 origin=now();paintTime=clickTime=origin;phase=beatNo=0;
 if(record&&k.click&&countBars&&!running){
  waiting=1;countStart=origin;countBeat=0;
  leadMs=(60000UL*k.meter+k.bpm/2)/k.bpm;
  say("Count in - start on the next downbeat");return;
 }
 say(record?"Recording a layer   /   S stops all   /   R ends take":"Playing MIDI   /   Space ends take");
}
/* Original mode retains input channels without echo. Armed mode takes
   performance data only, keeping the selected patch safe from the
   controller's bank and program messages. Echo is explicit opt-in. */
static void inputEvent(int s,int a,int b){
 int out=s&15,m=s&240;
 Event e;
 if(confirm||browse||inLibrary||naming||routeAsk||form||picker||waiting)return;
 if(!capture){
  if(drums&&(learn||rec)&&m==144&&b)pad(a,b);
  return;
 }
 if(arm>=0){
  out=arm;
  if(m==192 || (m==176&&!(a==1||a==7||a==10||a==11||a==64||a==91||a==93)))return;
  if((m==128||(m==144&&!b))&&!recorded[out][a])return;
 }
 if(m==176&&a==64)pedal[out]=b>=64?out+1:0;
 pos=now()-origin;
 if(take.n+layer.n>=LIMIT-2064){finishTake();say("Event limit reached. Save this take.");return;}
 e.at=pos;e.s=m+out;e.a=a;e.b=b;e.pad=0;
 if(ON(e))recorded[out][a]=1;
 if(OFF(e))recorded[out][a]=0;
 if(arm>=0){
  if(monitor)emit(e.s,a,b);
  /* Snap only new attacks and carry the same offset to their releases.
     Prevent an attack crossing the previous release of the same pitch. */
  if(ON(e)&&quant){
   unsigned stepMs=quant==1?30000:15000;
   MS grid=(MS)((double)pos*k.bpm/stepMs+0.5);
   MS snap=(MS)((double)grid*stepMs/k.bpm+0.5);
   if(snap<lastEnd[a])snap=lastEnd[a];
   shiftKey[a]=(int)snap-(int)pos;e.at=snap;
  }
  if(OFF(e)){e.at=shifted(a,pos);lastEnd[a]=e.at;}
 }
 previewInput(e);put(&layer,e);changed=1;
}
#include "PATCH.H"
static void receiveByte(int b){
 static int state,key=-1;
 if(reading)patchByte(b);
 if(b>=248)return;
 if(b&128){key=-1;state=b>=240?0:b;return;}
 if(!state)return;
 if((state&240)==192||(state&240)==208)inputEvent(state,b,0);
 else if(key<0)key=b;
 else{inputEvent(state,key,b);key=-1;}
}
/* Keep an independent, straight click when tracking without a pattern. */
static void tickTake(void){

 MS t=now();
 if(testCh>=0&&t-testAt>=280){emit(128+testCh,testPitch,0);testCh=-1;}
 if(!playing)return;
 if(waiting){
  if(t-countStart<leadMs){
   if((t-countStart)*k.bpm>=60000UL*countBeat){
    click(countBeat==0);gate=t;countBeat++;refresh=1;
   }
   return;
  }
  waiting=0;origin=clickTime=countStart+leadMs;refresh=1;
  say("Recording a layer   /   S stops all   /   R ends take");
 }
 pos=t-origin;
 if(!capture||running||!k.click){phase=beatNo=0;clickTime=t;}
 else{

  phase+=(t-clickTime)*k.bpm*(1<<k.sub);clickTime=t;
  if(!beatNo||phase>=60000){
   phase%=60000;click(beatNo%(k.meter<<k.sub)==0);gate=t;beatNo++;
  }
 }
 while(cursor<work.n&&work.e[cursor].at<=pos){
  Event *e=&work.e[cursor++];
  if(!muted[e->s&15]||(e->s==0xb9&&e->a==7)){
   if(bench && ON(*e)){
    MS late=now()-origin-e->at;
    hitCount++;if(late>10)lateCount++;
    if(late>worst)worst=late;
   }
   emit(e->s,e->a,e->b);
  }
 }
 if(!capture&&cursor==work.n){finishTake();if(bench)reportPass();else say("Take complete");}
 if(t-paintTime>=80){paintTime=t;if(!drums)refresh=1;}
}
/* Begin NAME.H */
/* New files only. Suggest a free DOS basename independently for each
   extension. The open call also checks exclusivity at creation time. */
#include <errno.h>
static int replaceText,exitAfter;
static char stem[9],problem[82];
static const char *extension(void){return naming==1?"R19":"MID";}
static void askName(int mode,int exiting){
 int i;char path[16];
 naming=mode;exitAfter=exiting;replaceText=1;problem[0]=0;
 for(i=1;i<=999;i++){
  if(mode==3)sprintf(stem,"TAKE%03d",i);
  else sprintf(stem,"DRUM%02d",i);
  sprintf(path,"%s.%s",stem,extension());
  if(access(path,0))return;
 }
 stem[0]=0;
}
static void nameKey(int a){
 char path[16];int n=strlen(stem),ok;
 if(a==27){naming=exitAfter=0;say("Cancelled");return;}
 if(a==8){if(n)stem[n-1]=0;replaceText=0;problem[0]=0;return;}
 if(a!=13){
  if(a<128&&(isalnum(a)||a=='_'||a=='-')){
   if(replaceText)n=0;
   replaceText=0;
   if(n<8){stem[n]=a;stem[n+1]=0;problem[0]=0;}
  }
  return;
 }
 if(!n){strcpy(problem,"Enter a name first");return;}
 if(!strcmp(stem,"CON")||!strcmp(stem,"AUX")||!strcmp(stem,"PRN")||!strcmp(stem,"NUL")||
    (n==4&&isdigit(stem[3])&&(!strncmp(stem,"COM",3)||!strncmp(stem,"LPT",3)))){
  strcpy(problem,"Reserved DOS name. Choose a different name.");replaceText=1;return;
 }
 sprintf(path,"%s.%s",stem,extension());replaceText=1;
 if(access(path,0)==0){strcpy(problem,"File already exists. Type another name.");return;}
 errno=0;
 ok=naming==3?saveSong(path,&take):saveProject(path,naming==2);
 if(!ok){sprintf(problem,"Write failed (%d) %.49s",errno,errno?strerror(errno):"Check disk space or permissions");return;}
 if(naming==3){changed=0;strcpy(title,path);}
 if(naming==1)strcpy(project,path);
 sprintf(status,"%s %s",naming==2?"Exported":"Saved",path);
 naming=0;
 if(exitAfter){if(dirty)askName(1,1);else quit=1;}
}
/* End NAME.H */
static int drumFiles;
static void selectNote(int i){
 int j=pairEnd(&take,i);selected=i;if(i<0)return;
 pitch=take.e[i].a;vel=take.e[i].b;mark=take.e[i].at;
 if(j>=0)length=take.e[j].at-mark;
}
static void openMidi(const char *path,const char *label){
 int i;const char *err=readSong(path,&work);
 if(err){say(err);return;}
 arm=-1;monitor=0;take=work;undoOK=changed=browse=0;selected=-1;pos=mark=0;
 memset(muted,0,sizeof muted);memset(program,0,sizeof program);
 for(i=take.n-1;i>=0;i--)if((take.e[i].s&240)==192)program[take.e[i].s&15]=take.e[i].a;
 for(i=0;i<take.n;i++)if(ON(take.e[i])){
  if(selected<0||(take.e[i].s&15)!=9){focus=take.e[i].s&15;selectNote(i);}
  if(focus!=9)break;
 }
 k.bpm=take.bpm;strcpy(title,label);say("MIDI loaded. Space plays original file channels.");
}
/* End TAKE.H */
#ifndef HOST_TEST
/* Keep the transport running during a banked frame. Do not dispatch UI
   commands or poll input here: those can edit the take being drawn. */
static void pollMidi(void);
static void audioSlice(void){
 if(running||held||opl)service();
 if(playing||testCh>=0)tickTake();
 if(capture)pollMidi();
}
static void pollMidi(void){
 int n=96;
 while(online&&n--&&(inp(base+14)&128))receiveByte(inp(base+10));
}
#endif
static int limit(int x,int lo,int hi){return x<lo?lo:x>hi?hi:x;}
static void action(int a,int d){
 int i,j;Pattern *p=&k.pat[slot];U8 *v=&p->hit[row][col];
 refresh=1;
 
 if(a==' '){if(running)stop();else start(0);return;}
 if(a=='R'){if(rec){rec=0;say("Playback");}else start(1);return;}
 if(a=='T'){voice(row,k.vel[row]);gate=now();return;}
 if(a=='L'){learn=!learn;say(learn?"Play a GAIA key for this row":"Learn off");return;}
 if(a=='Z'){solo=solo==row?-1:row;return;}
 if(a=='U'){tap();return;}
 if(a==328||a==336){row=(row+(a==328?7:1))%8;return;}
 if(a==331||a==333){col=(col+p->steps+(a==331?-1:1))%p->steps;return;}
 if(a=='C'){clip=*p;say("Pattern copied");return;}
 if(a=='J'){stop();song=!song;return;}
 if(a=='['||a==']'||a>=1000){
  if(rec){say("End capture before changing pattern");return;}
  slot=a>=1000?a-1000:(slot+(a=='['?31:1))%32;col=0;return;
 }
 if(a==9){col=(col+16)%p->steps;return;}
 if(a=='B'){bar=(bar+k.bars+d)%k.bars;return;}
 if(running&&strchr("NHIDVGQ",a)){say("Stop before changing structure or MIDI channels");return;}
 switch(a){
 case 'X':case 13:*v=*v?0:k.vel[row];break;
 case 'A':*v=*v==127?k.vel[row]:127;break;
 case 'M':k.mute[row]^=1;break;
 case 'P':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':
  j=a=='P'?(k.pad[row]+8+d)%8:a-'1';
  for(i=0;i<8;i++)if(k.pad[i]==j){k.pad[i]=k.pad[row];break;}
  k.pad[row]=j;break;
 case 'F':
  for(i=0;i<8;i++)for(j=0;j<32;j++)if(p->hit[i][j]){say("Fill needs an empty pattern");return;}
  for(j=0;j<p->steps;j+=4){p->hit[0][j]=105;p->hit[3][j+2]=75;if(j%8)p->hit[2][j]=110;}
  break;
 case 'V':if(clip.steps){*p=clip;col=0;}break;
 case 'N':p->steps=48-p->steps;col=0;break;
 case 'D':k.bars=limit(k.bars+d,1,32);bar=k.bars-1;break;
 case 'G':k.order[bar]=(k.order[bar]+32+d)%32;break;
 case 'Q':k.repeat[bar]=limit(k.repeat[bar]+d,1,16);break;
 case 'H':say("GAIA GM kit uses channel 10");return;
 case 'I':say("GAIA keys accepted on all channels. No MIDI echo.");return;
 case '-':case '+':case '=':k.bpm=limit(k.bpm+(a=='-'?-1:d),30,240);break;
 case 'Y':k.swing=limit(k.swing+d,50,75);break;
 case 'K':k.click^=1;break;
 case 'O'+100:k.level=limit(k.level+d*4,0,63);break;
 case '9':k.meter=(k.meter+7+d)%8+1;break;
 case '0':k.count=(k.count+5+d)%5;break;
 case '2'+100:k.sub=(k.sub+3+d)%3;break;
 case '3'+100:k.tone=(k.tone+3+d)%3;break;
 case '4'+100:k.vel[row]=limit(k.vel[row]+d*4,1,127);break;
 case 339:memset(p->hit[row],0,32);break;
 case 400:*v=limit(d,1,127);break;
 default:return;
 }
 dirty=1;
}

#ifndef HOST_TEST
/* UI uses fixed cells for the sixteen visible steps. Mouse coordinates
   and keyboard commands meet in action(), including the song strip. */
static int inside(int x,int y,int w,int h){
 return mouse&&mx>=x&&mx<x+w&&my>=y&&my<y+h;
}
static int picked,arg;
static void text(int x,int y,int c,const char *fmt,...){
 char buf[128];va_list args;int i,j,l;
 va_start(args,fmt);vsprintf(buf,fmt,args);va_end(args);
 for(l=0;buf[l]&&x<=1016;l++,x+=8)
  for(i=0;i<16;i++)for(j=0;j<8;j++)
   if(font[(U8)buf[l]*16+i]&(128>>j))pixels[y+i][x+j]=c;
}
static void button(int x,int y,int w,int cmd,int active,const char *fmt,...){
 char buf[80];va_list args;int over=inside(x,y,w,32);
 va_start(args,fmt);vsprintf(buf,fmt,args);va_end(args);
 box(x,y,w,32,over?7:active?5:2);
 text(x+(w-(int)strlen(buf)*8)/2,y+8,active||over?0:4,"%s",buf);
 if(over)picked=cmd;
}
#endif
/* Begin LIBRARY.H */
/* Begin GROOVES.H */
/* Each four-character group is a beat. X accent, x normal, o soft.
   Rows follow the physical editor, not General MIDI note order.
   The first four grids follow Roy's sketches, including layered hats. */
typedef struct {
 const char *title;
 int bpm,swing;
 const char *lane[8];
} Groove;
#define REST ".... .... .... ...."
#define FOUR "X... x... X... x..."
#define BACK ".... X... .... X..."
#define EIGHT "x.o. x.o. x.o. x.o."
#define OFFBEAT "..x. ..x. ..x. ..x."
static const Groove library[]={
/*  Kick, clap, snare, closed hat, low tom, open hat, high tom, cymbal */
 {"Four-floor House",124,50,
 {FOUR,BACK,BACK,OFFBEAT,REST,".... ..X. .... ..X.",REST,REST}},
 {"Acid Techno",132,50,
 {FOUR,REST,BACK,EIGHT,".... .... ...x ....",OFFBEAT,".... .... .... ..o.",REST}},
 {"Boom Bap",90,56,
 {"X... ..x. ..X. ....",REST,BACK,EIGHT,REST,".... .... .... ..x.",REST,REST}},
 {"Electro Breaks",128,50,
 {"X... ..x. ..X. ....",REST,".... X... ..x. ..X.",EIGHT,REST,REST,REST,"X... .... .... ...."}},
 {"Post-punk",148,50,
 {"X... ...x X.x. ....",REST,BACK,"x.x. x.o. x.x. x...",".o.. .... .x.. ..x.",REST,".... ..o. .... ...x",REST}},
 {"Darkwave",112,50,
 {"X... ..o. X... .x..",".... o... .... x...",BACK,"..x. .o.. ..x. .o..","...x .... ...x ....",REST,REST,"x... .... .... ...."}},
 {"New Wave",136,50,
 {"X..o x... X..x ....",BACK,".... .... .... X...","X.ox x... X.ox x...",REST,".... ..x. .... ..x.",".x.. .... .x.. ....",REST}},
 {"Synthpop",118,50,
 {"X... x.x. X... x...",".... X... .... X..o",REST,"x.o. x.o. x..o x...",REST,".... .... ..x. ..x.",".... .... .... .o..",REST}},
 {"Straight Rock",116,50,
 {"X... .... X.x. ....",REST,BACK,EIGHT,REST,REST,REST,"X... .... .... ...."}},
 {"Indie Shuffle",122,65,
 {"X..x .... X..o ..x.",REST,".... X..o .... X...","x..o x..o x..o x...",REST,".... .... .... ...x",REST,REST}},
 {"Disco",120,50,
 {FOUR,BACK,".... x... .... x...","x..o x..o x..o x..o",REST,OFFBEAT,REST,REST}},
 {"Funk Pocket",103,55,
 {"X..x ..o. .x.. ..x.",REST,".... X..o ..o. X...","Xoxo x.o. Xoxo x..o",REST,".... .... .... ..x.",REST,REST}},
 {"Soul Backbeat",94,58,
 {"X... ..x. X... ...o",".... o... .... x...",".... X... ...o X...","x.o. x.o. x.o. x...",REST,".... .... .... ..o.",REST,REST}},
 {"Reggae One Drop",76,53,
 {".... .... X... ....",REST,".... .... X... ...o","o.x. o.x. o.x. o...",REST,".... .... .... ..x.",REST,REST}},
 {"Dub Space",72,57,
 {"X... .... ..x. ....",REST,".... .... X... ....","..o. ..x. .... ..o.",".... ..o. .... ...x",REST,".... .... .o.. ....",REST}},
 {"Latin Pop",104,50,
 {"X... ..x. X... ..x.","x..x ..x. .... ....",".... .... .... X...","x.o. x.o. x.o. x...",".... ...x .... ..x.",REST,".... .x.. .... ...o",REST}},
 {"Half-time Trap",142,50,
 {"X... .x.. ...o ..x.",".... .... X... ....",".... .... x... ...o","x.x. xoxo x.x. .oxx",REST,".... .... .... x...",REST,REST}},
 {"Drum and Bass",172,50,
 {"X... .... ..X. ....",REST,".... X..o .... X..o","x.ox x.x. x.ox x...",REST,".... .... .... ..x.",REST,"X... .... .... ...."}},
 {"Industrial",126,50,
 {"X.x. ...x X... ..x.",REST,".... X... .... X.x.","x... x... x... x...","..X. .... ..X. ...o",REST,"...o ..x. ...o ....","X... .... x... ...."}},
 {"Tom Turnaround",120,50,
 {"X... .... X... ....",REST,".... X... oo.. ....","x.o. x.o. .... ....",".... .... ...x .xXX",REST,".... .... ..x. X...","X... .... .... ...."}}
};
#define GROOVE_COUNT ((int)(sizeof library/sizeof library[0]))
static void unpackGroove(int id,Pattern *p){
 int i,j;static const int normal[]={108,94,102,78,94,87,96,98};
 memset(p,0,sizeof *p);p->steps=16;
 for(i=0;i<8;i++)for(j=0;j<16;j++){
  char b=library[id].lane[i][j+j/4];
  p->hit[i][j]=b=='X'?124:b=='x'?normal[i]:b=='o'?55:0;
 }
}
/* End GROOVES.H */
/* While browsing, work on a scratch copy. The normal drum scheduler
   auditions it. Restore the complete kit before accepting or cancelling. */
static Kit original;
static int libChoice,libTarget,useTempo,oldSong,oldSolo;
static int emptySlot(int p){
 int i,j;
 if(original.pat[p].steps!=16)return 0;
 for(i=0;i<8;i++)for(j=0;j<32;j++)if(original.pat[p].hit[i][j])return 0;
 if(original.bars>1||oldSong)
  for(i=0;i<original.bars;i++)if(original.order[i]==p)return 0;
 return 1;
}
static void previewGroove(void){
 int resume=running;
 if(resume)stop();
 unpackGroove(libChoice,&k.pat[slot]);
 k.bpm=useTempo?library[libChoice].bpm:original.bpm;
 k.swing=useTempo?library[libChoice].swing:original.swing;
 if(resume)start(0);
 say("Up / Down choose     Space listen     T timing     Enter copy     Esc back");
}
static void enterLibrary(void){
 int i;
 if(running||playing){say("Press S before opening the library");return;}
 finishTake();learn=0;original=k;oldSong=song;oldSolo=solo;
 libTarget=-1;
 for(i=0;i<32;i++)if(emptySlot((slot+i)%32)){libTarget=(slot+i)%32;break;}
 useTempo=1;
 for(i=0;i<32;i++)if(!emptySlot(i))useTempo=0;
 if(k.bpm!=120||k.swing!=50||dirty)useTempo=0;
 song=0;solo=-1;memset(k.mute,0,sizeof k.mute);
 k.click=0;inLibrary=1;previewGroove();
}
static void libraryKey(int a){
 if(a==' '){if(running)stop();else start(0);return;}
 if(a=='S'){stop();return;}
 if(a==27||a==320||a==316||a==317||a==13){
  Pattern copy=k.pat[slot];int bpm=k.bpm,swing=k.swing;
  if(a==13&&libTarget<0){say("No free 16-step slot. Esc returns without changes.");return;}
  stop();k=original;song=oldSong;solo=oldSolo;inLibrary=0;
  if(a==316)drums=0;
  if(a==13){
   slot=libTarget;col=0;row=0;song=0;dirty=1;
   k.pat[slot]=copy;k.bpm=bpm;k.swing=swing;
   sprintf(status,"Copied %s to pattern %02d. Space plays. W saves project.",library[libChoice].title,slot+1);
  }else say("Library closed. Project unchanged.");
  return;
 }
 if(a=='T')useTempo=!useTempo;
 else if(a==328||a==336)libChoice=(libChoice+(a==328?GROOVE_COUNT-1:1))%GROOVE_COUNT;
 else if(a>=4000&&a<4000+GROOVE_COUNT)libChoice=a-4000;
 else return;
 previewGroove();
}
#ifndef HOST_TEST
static void drawLibrary(void){
 int i,j,x,y,v;Pattern *p=&k.pat[slot];
 text(336,13,5,"F6   /   GROOVE LIBRARY");
 text(880,13,4,"20 GROOVES");
 text(18,66,3,"NO   GROOVE                 BPM   SWING");
 for(i=0;i<GROOVE_COUNT;i++){
  y=94+i*31;
  box(16,y,346,28,i==libChoice?5:inside(16,y,346,28)?7:2);
  text(29,y+6,i==libChoice?0:4,"%02d   %-21s %3d    %2d%%",i+1,library[i].title,library[i].bpm,library[i].swing);
  if(inside(16,y,346,28))picked=4000+i;
 }
 text(389,66,5,"%02d  /  %s",libChoice+1,library[libChoice].title);
 text(784,66,4,"%d BPM    %d%% SWING",k.bpm,k.swing);
 for(j=0;j<16;j++){
  x=506+j*31;
  box(x,107,28,30,running&&step==j?8:j%4?2:7);
  text(x+6,114,j%4?4:0,"%02d",j+1);
 }
 for(i=0;i<8;i++){
  y=144+i*40;text(389,y+8,4,"%s",name[i]);
  for(j=0;j<16;j++){
   v=p->hit[i][j];x=506+j*31;
   box(x,y,28,35,v>=120?9:v>=70?5:v?7:j%4?2:10);
   if(v)box(x+8,y+26-v/7,12,3,0);
   if(running&&step==j)box(x,y+32,28,3,8);
  }
 }
 for(i=0;i<3;i++){
  box(390+170*i,482,16,16,i==0?7:i==1?5:9);
  text(416+170*i,482,4,i==0?"Soft":i==1?"Normal":"Accent");
 }
 button(389,527,210,' ',running,running?"Space Stop":"Space Listen");
 button(608,527,189,'T',useTempo,useTempo?"T Groove timing":"T Project timing");
 button(806,527,194,27,0,"Esc Back");
 text(390,584,useTempo?9:5,useTempo?"Copy changes BPM and swing for the whole project.":"Copy keeps your project BPM and swing.");
 text(390,619,3,"Preview plays all rows. Your mutes return when you leave.");
 if(libTarget>=0)button(389,669,611,13,1,"Enter   /   Copy to empty pattern %02d",libTarget+1);
 else text(390,677,8,"No empty slots. Preview only.");
}
#endif
/* End LIBRARY.H */
/* Begin KEYS.H */
/* Studio transport and non-destructive file operations. F2/F3 never
   start, stop or reinitialise either engine. */
#ifndef HOST_TEST
/* Begin FILES.H */
/* DOS 8.3 browser. Build absolute names without changing the working
   directory, so W always writes to the same Studio folder. */
#include <dos.h>
#include <direct.h>
typedef struct {char file[13];int dir;unsigned long bytes;} Item;
static Item items[1024];
static int total,choice;
static char folder[128];
static int compareItem(const void *a,const void *b){
 const Item *x=a,*y=b;
 return x->dir!=y->dir?y->dir-x->dir:stricmp(x->file,y->file);
}
static void scan(void){
 char path[160];struct find_t f;int r;
 if(!*folder&&!getcwd(folder,sizeof folder)){say("Cannot read directory");return;}
 if(folder[strlen(folder)-1]!=92)strcat(folder,"\\");
 sprintf(path,"%s*.*",folder);total=choice=0;browse=1;
 r=_dos_findfirst(path,_A_SUBDIR|_A_RDONLY,&f);
 if(!r){
  do{
   char *ext=strrchr(f.name,'.');
   if(!strcmp(f.name,".")||!strcmp(f.name,".."))continue;
   if(!(f.attrib&_A_SUBDIR)){
    if(!ext)continue;
    if(drumFiles?stricmp(ext,".R19"):(stricmp(ext,".MID")&&stricmp(ext,".SMF")))continue;
   }
   items[total].dir=!!(f.attrib&_A_SUBDIR);items[total].bytes=f.size;
   strcpy(items[total++].file,f.name);
  }while(total<1024&&!_dos_findnext(&f));
  _dos_findclose(&f);
 }
 qsort(items,total,sizeof(Item),compareItem);
 say(total==1024?"Showing first 1024 entries":"Enter opens   Backspace parent   PgUp / PgDn   Esc back");
}
static void browseKey(int a){
 char path[160];Item *it;
 if(a==27){browse=0;say("Ready");return;}
 if(a==8){
  if(strlen(folder)>3){folder[strlen(folder)-1]=0;strrchr(folder,92)[1]=0;scan();}
  return;
 }
 if(!total)return;
 if(a>=2000&&a<3024){choice=a-2000;a=13;}
 if(a==328||a==336||a==329||a==337)
  choice=limit(choice+(a==328?-1:a==336?1:a==329?-16:16),0,total-1);
 if(a!=13||choice>=total)return;
 it=&items[choice];sprintf(path,"%s%s",folder,it->file);
 if(it->dir){
  if(strlen(path)>125){say("Folder path too long");return;}
  strcpy(folder,path);scan();
 }else if(drumFiles){
  if(loadProject(path)){strcpy(project,it->file);browse=0;say("Project opened");}
  else say("Invalid GM project");
 }else openMidi(path,it->file);
}
/* End FILES.H */
#endif
static void allStop(void){finishTake();stop();}
/* User-requested GM1 System On. Do not send vendor DT1 writes.
   Leave the instrument alone at startup and when opening a file. */
static void gmInit(void){
 static const U8 bytes[]={0xf0,0x7e,0x7f,9,1,0xf7};
 int i;
 for(i=0;i<6;i++)if(!tx(bytes[i])){say("GM request failed. Check MIDI OUT.");return;}
#ifndef HOST_TEST
 {MS start=now();while(now()-start<250){}}
#endif
 rawDrum=100;levelSent=0;
 say("GM System On sent. No device readback. Space plays.");
}
static void gaiaPass(int mode){
 if(playing||running||used){say("Stop with S before the playback test");return;}
 if(!take.n){say("L opens MIDI files");return;}
 transport(0);
 if(!playing)return;
 bench=mode;worst=0;lateCount=hitCount=0;
 say(mode==1?"GAIA test with animation. S stops and reports.":"GAIA static test. Screen frozen intentionally. S stops and reports.");
}
/* Each column is a GM family. A click commits one initial program.
   Keep later program automation intact. */
static void syncPrograms(void){
 int i;memset(program,0,sizeof program);
 for(i=take.n-1;i>=0;i--)if((take.e[i].s&240)==192)program[take.e[i].s&15]=take.e[i].a;
}
/* Edit a draft so Escape never clears the current song. BPM comes
   first for one-handed entry. The remaining details are optional. */
static void setupTake(int mode){
 time_t stamp;struct tm *today;
 form=mode;field=invalid=0;fresh=1;
 if(mode==1){
  memset(&draft,0,sizeof draft);
  stamp=time(NULL);today=localtime(&stamp);
  if(today)strftime(draft.field[3],49,"%Y-%m-%d",today);
 }else draft=take.info;
 sprintf(draft.field[0],"%d",k.bpm);
}
static void setupKey(int a){
 char *p=draft.field[field];int n=(int)strlen(p),b;
 if(a==27){form=0;return;}
 if(a>=5300&&a<=5303){field=a-5300;fresh=1;return;}
 if(a==9||a==336||a==328||a==271){
  field=(field+((a==328||a==271)?3:1))%4;fresh=1;return;
 }
 if(a==13){
  b=atoi(draft.field[0]);
  if(b<30||b>240){field=0;fresh=invalid=1;return;}
  if(form==1){
   arm=-1;monitor=0;take.n=undoOK=0;pos=mark=0;selected=-1;
   memset(muted,0,sizeof muted);syncPrograms();strcpy(title,"Untitled");
  }else if(take.n&&(strcmp(draft.field[1],take.info.field[1])||
    strcmp(draft.field[2],take.info.field[2])||strcmp(draft.field[3],take.info.field[3])||b!=k.bpm))changed=1;
  k.bpm=take.bpm=b;memset(draft.field[0],0,49);take.info=draft;
  form=0;sprintf(status,"%d BPM   K click   0 count-in   R record   D details",b);return;
 }
 if(a==8||a==339){if(n)p[a==339?0:n-1]=0;fresh=0;return;}
 if(a<32||a>126||(!field&&(a<'0'||a>'9')))return;
 if(fresh){fresh=0;n=0;}
 if(n<(field?48:3)){p[n]=(char)a;p[n+1]=0;invalid=0;}
}
static void selectVoice(int a){
 int i,found=0;Event e;
 if(a==27){focus=priorFocus;picker=0;return;}
 if(a==331||a==333||a==328||a==336){
  choicePC=(choicePC+128+(a==331?-16:a==333?16:a==328?-1:1))%128;return;
 }
 if(a>=5000&&a<5128)choicePC=a-5000;
 else if(a!=13)return;
 for(i=0;i<take.n&&!take.e[i].at;i++)if(take.e[i].s==192+focus)found=1;
 if(!found&&take.n==LIMIT){focus=priorFocus;picker=0;say("No room for program");return;}
 checkpoint();
 if(found){
  for(i=0;i<take.n&&!take.e[i].at;i++)if(take.e[i].s==192+focus)take.e[i].a=choicePC;
 }else{
  memset(&e,0,sizeof e);e.s=192+focus;e.a=choicePC;
  memmove(take.e+1,take.e,take.n*sizeof e);take.e[0]=e;take.n++;
 }
 arm=focus;picker=0;selected=-1;muted[focus]=0;changed=1;
 send3(192+focus,choicePC,0);program[focus]=choicePC;
 sprintf(status,"Armed CH %02d  %.24s   T test   K click   R record   U undo",arm+1,gm[choicePC]);
}
/* An explicit track selection is also the record destination.
   Keep original input mode available via I. Never move during a take. */
static void chooseRow(int ch){
 if(capture)return;
 focus=arm=ch;selected=-1;
 sprintf(status,"Armed CH %02d   R records here   P instrument   I original input",ch+1);
}
static void studioKey(int a,int d){
 int i,j,key=pitch,v=vel,len=length;MS at=mark;
 if(capture&&a!='R'&&a!=' '&&a!='V'&&a!='Z')return;
 if(capture&&(a==9||a==328||a==336||(a>=500&&a<516)))return;
 if(a>=500&&a<516){chooseRow(a-500);return;}
 switch(a){
 case ' ':transport(0);return;
 case 'R':transport(1);return;
 case 'K':k.click^=1;return;
 case 'M':muted[focus]^=1;if(muted[focus])silence(focus);return;
 case 9:case 328:case 336:chooseRow((focus+(a==328?15:1))%16);return;
 case 'T':
  if(testCh>=0)emit(128+testCh,testPitch,0);
  testAt=now();testCh=focus;testPitch=pitch;emit(144+focus,pitch,vel);return;
 case 'D':if(!playing&&!running)setupTake(2);return;
 case 'P':
  if(playing||running){say("S stops playback before selecting an instrument");return;}
  finishTake();
  if(focus==9){arm=focus;muted[9]=0;say("GM drum kit armed on channel 10");return;}
  priorFocus=focus;choicePC=program[focus];picker=1;return;
 case 'H':
  if(playing)return;
  monitor=!monitor;
  say(monitor?"Armed recording echo ON. GAIA Local OFF and Soft Thru OFF.":"Echo OFF. Use GAIA Local ON.");return;
 case 'Q':if(!playing)quant=(quant+1)%3;return;
 case '0':if(!playing){countBars=!countBars;if(countBars)k.click=1;}return;
 case 'I':if(!playing){arm=-1;monitor=0;say("Original MIDI channels. No echo.");}return;
 case ',':case '.':
  if(!playing&&!running){
   int next=limit(k.bpm+(a==','?-1:1)*d,30,240);
   if(take.n&&next!=k.bpm)changed=1;
   k.bpm=next;
  }
  return;
 case 'V':roll=!roll;return;
 case 'Z':scale=scale==10?5:scale==5?20:10;return;
 }
 if(playing){say("Stop the take before editing");return;}
 if(a=='L'||a=='W'||a=='N'){
  if(running){say("Stop the GM drum loop before file operations");return;}
  finishTake();
  if(a=='W'){if(take.n)askName(3,0);else say("Empty take");return;}
  if(changed){say("W saves your edits before New or Load");return;}
  if(a=='N'){setupTake(1);return;}
#ifndef HOST_TEST
  drumFiles=0;scan();
#endif
  return;
 }
 if(a=='U'){
  if(undoOK){undoTake.info=take.info;take=undoTake;syncPrograms();selected=-1;changed=1;undoOK=0;say("Edit undone");}
  return;
 }
 if(a==331||a==333){
  i=selected<0?(a==331?take.n:-1):selected;
  for(i+=a==331?-1:1;i>=0&&i<take.n;i+=a==331?-1:1)
   if(ON(take.e[i])&&(take.e[i].s&15)==focus){selectNote(i);break;}
  return;
 }
 if(a==339){
  j=pairEnd(&take,selected);if(j<0){say("Select a unique note pair");return;}
  checkpoint();drop(&take,j);drop(&take,selected);selected=-1;changed=1;return;
 }
 switch(a){
 case 329:case 337:selected=-1;mark=a==329?(mark<(MS)800*scale?0:mark-800*scale):limit(mark+800*scale,0,268435455);return;
 case 'G':len=limit(len+d*25,1,268435455);break;
 case 'B':v=limit(v+d*4,1,127);break;
 case 'A':at=limit((int)at+d*25,0,268435455);break;
 case '-':case '=':case '+':key=limit(key+(a=='-'?-1:d),0,127);break;
 case 338:case 13:selected=-1;break;
 default:return;
 }
 if(selected<0&&a!=338&&a!=13){pitch=key;vel=v;length=len;mark=at;return;}
 work=take;i=changePair(&work,selected<0?-1-focus:selected,key,at,at+len,v);
 if(i<0){say("Check overlap, release or event limit");return;}
 checkpoint();take=work;selectNote(i);changed=1;say("Note edited. U undoes the last edit.");
}
static void command(int a,int d){
 refresh=1;

 if(page){patchKey(a,d);return;}
 if(form){setupKey(a);return;}
 if(picker){selectVoice(a);return;}
 if(a>=5200&&a<5216&&!playing&&!running){int old=focus;focus=a-5200;studioKey('P',1);if(picker)priorFocus=old;return;}
 if(inLibrary){libraryKey(a);return;}
 if(naming){nameKey(a);return;}
 if(routeAsk){routeAsk=0;if(a=='Y')gmInit();else say("GAIA unchanged");return;}
 if(confirm){
  confirm=0;
  if(a=='Y'){
   if(changed)askName(3,1);else if(dirty)askName(1,1);else quit=1;
  }else if(a=='N'&&(dirty||changed))quit=1;
  return;
 }
#ifndef HOST_TEST
 if(browse){browseKey(a);return;}
#endif
 if(!drums&&(a=='['||a==']'||a=='\\')){
  drumPct=a=='\\'?100:limit(drumPct+(a=='['?-5:5),0,100);
  applyDrumLevel();
  return;
 }
 if(bench){
  if(a=='S'||a==27||a==' '){allStop();reportPass();}
  return;
 }
 if(a==315||a==324){
  if(running||playing||capture||testCh>=0){say("Stop playback or recording with S before editing the patch.");return;}
  learn=0;patchKey(a,d);return;
 }
 if(!drums&&(a==322||a==323)){gaiaPass(a==322?1:2);return;}
 if(a==27){allStop();confirm=1;return;}
 if(a=='S'){allStop();return;}
 if(a==316||a==317){learn=0;drums=a==317;say(drums?"GM   /   F2 returns to Studio":"Studio   /   F3 opens drums");return;}
 if(a==319){
  if(running||playing){say("S stops both transports before routing");return;}
  finishTake();routeAsk=1;return;
 }
 if(a==321){
  if(!drums||capture){say("GAIA input records on its original channel. MIDI echo is off.");return;}
  action('L',1);return;
 }
 if(a==320){if(!running&&!playing)drums=1;enterLibrary();return;}
 if(a==318&&capture)return;
 if(a==318){if(running)stop();else start(0);return;}
 if(drums&&capture){say("S stops recording before drum edits");return;}
 if(drums){
  if((a=='I'||a=='H')&&!playing)finishTake();
  if(playing&&(a=='W'||a=='E'||a=='O'||a=='I'||a=='H')){say("Stop take first");return;}
  if(a=='W'||a=='E'||a=='O'){
   if(running){say("Stop before disk access");return;}
   finishTake();learn=0;
   if(a=='O'){
    if(dirty){say("Save project first");return;}
#ifndef HOST_TEST
    drumFiles=1;scan();
#endif
   }else askName(a=='W'?1:2,0);
   return;
  }
  action(a,d);
 }else studioKey(a,d);
}
/* End KEYS.H */
#ifndef HOST_TEST
static Byte under[432][2];
/* Begin MIXER.H */
/* Same 1024x768 surface and hit testing as the GM. The time axis is
   clock time, so imported tempo changes are reflected in note positions. */
static const char *pitchNames[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
static MS leftTime;
static int bottomKey;
static void drawIncoming(MS nowMs,MS right){
 int i,n=liveCount;
 for(i=0;i<n;i++){
  LiveBar *b=&barsLive[i];
  MS end=b->end==0xffffffffUL?nowMs:b->end;
  int x,x2,y,rowIndex;
  if(!(i&511))audioSlice();
  if(end<leftTime||b->start>=right)continue;
  rowIndex=roll?bottomKey+23-b->key:b->ch;
  if(rowIndex<0||rowIndex>=(roll?24:16))continue;
  x=208+(b->start>leftTime?(int)((b->start-leftTime)/scale):0);
  x2=208+(int)(((end>right?right:end)-leftTime)/scale);
  y=174+rowIndex*(roll?18:27)+(roll?2:15-b->key%12);
  if(x2<x+4)x2=x+4;
  if(x2>1008)x2=1008;
  box(x,y,x2-x,roll?14:7,9);
 }
}
static void mixer(void){
 int i,c,x,y,w,j,idx,shade,top,tail;
 static int lastOn[16][128];
 MS t=playing?pos:mark,span=800*scale,right;
 Event *e;
 text(336,13,4,"%s%s",take.info.field[1][0]?take.info.field[1]:title,changed?" *":"");
 text(870,13,4,"%05d EVENTS",take.n+layer.n);
 if(browse){
  button(16,54,120,8,0,"Up folder");button(142,54,100,329,0,"PgUp");
  button(248,54,100,337,0,"PgDn");button(354,54,120,27,0,"Esc Back");
  text(498,62,5,"%s   %d entries",drumFiles?"GM projects":"MIDI files",total);
  text(16,99,4,"%.119s",folder);
  for(i=choice/16*16;i<total&&i<choice/16*16+16;i++){
   y=130+(i%16)*36;button(16,y,990,2000+i,i==choice,"%-15s    %-12s    %9lu bytes",items[i].file,items[i].dir?"Folder":drumFiles?"Project":"MIDI",items[i].bytes);
  }
  return;
 }
 button(16,53,116,' ',playing&&!capture,playing?"Space End":"Space Play");button(136,53,91,'S',0,"S Stop");
 button(231,53,112,'R',capture,capture?"R End take":"R Record");
 button(347,53,113,318,running,"F4 Drums");button(464,53,101,'K',k.click,k.click?"K Click ON":"K Click");
 button(569,53,97,'T',0,"T Test");button(670,53,105,'M',muted[focus],"M Mute");
 button(779,53,108,'V',roll,roll?"V Tracks":"V Roll");button(891,53,117,'Z',0,"Z Zoom");
 /* Keep the same transport strip and light as the pattern editor. */
 box(16,95,6,32,capture?8:playing?6:3);
 text(32,103,capture?8:5,"%s  %lu.%03lu s",playing?(capture?(waiting?"PRE":"REC"):"PLAY"):"EDIT",t/1000,t%1000);
 text(201,103,4,"CH %02d  %-5s  %.20s",focus+1,"GAIA",focus==9?"Percussion":gm[program[focus]]);
 if(running)text(515,103,6,"PAT %02d  STEP %02d  %d BPM",current+1,step+1,k.bpm);
 else{
  button(510,95,35,',',0,"-");
  if(!playing)button(548,95,67,'D',0,"%d BPM",k.bpm);
  else text(551,103,waiting?9:4,waiting?"Beat %d":"%d BPM",waiting?countBeat:k.bpm);
  button(618,95,35,'.',0,"+");
  button(657,95,84,'0',countBars&&k.click,"Lead %d",countBars&&k.click);
 }
 button(746,95,128,320,0,"F6 Grooves");
 button(879,95,30,'[',0,"-");
 button(911,95,65,'\\',drumPct!=100,"DR %3d%%",drumPct);
 button(978,95,30,']',0,"+");
 leftTime=t/span*span;right=leftTime+span;
 bottomKey=limit(pitch-12,0,104);
 /* Eight time cells, each divided in two. Never infer beats from
    the current drum BPM as the file may have its own tempo map. */
 text(20,147,3,roll?"KEY    /   CH %02d":"CH   INSTRUMENT",focus+1);
 for(i=0;i<8;i++){
  MS ms=leftTime+i*100*scale;
  int lit=playing&&t>=ms&&t<ms+100*scale;
  box(208+i*100,140,97,30,lit?8:i%2?2:7);
  text(216+i*100,147,lit||i%2==0?0:4,"%lu.%lus",ms/1000,(ms/100)%10);
 }
 for(i=0;i<(roll?24:16);i++){
  y=174+i*(roll?18:27);
  if(roll){
   j=bottomKey+23-i;shade=strchr("1368A","0123456789AB"[j%12])!=NULL;
   box(16,y,188,17,j==pitch?5:shade?2:4);
   text(30,y,shade&&j!=pitch?4:0,"%3d   %s%d",j,pitchNames[j%12],j/12-1);
   if(!reuseGrid)box(208,y,800,17,shade?1:2);
  }else{
   int hot=i==focus,drum=i+1==k.channel;
   box(16,y,188,25,i==arm&&capture?9:hot?5:2);
   box(16,y,4,25,muted[i]?3:drum?8:hot?4:7);
   text(26,y+5,hot?0:muted[i]?3:4,i==arm?"%02d  %.13s":"%02d  %.17s",i+1,muted[i]?"MUTED":drum?"GM Drums":gm[program[i]]);
   if(i==arm){
    box(163,y+2,39,21,capture?8:0);
    text(170,y+5,4,capture?(waiting?"PRE":"REC"):"ARM");
   }else if(active[i]&&!muted[i])box(194,y+5,6,15,hot?0:6);
   if(inside(16,y,992,26))picked=(!playing&&!running&&mx<204?5200:500)+i;
   if(!reuseGrid)box(208,y,800,25,i==focus?10:2);
  }
 }
 if(!reuseGrid){
 for(j=0;j<16;j++)box(208+j*50,174,2,432,j%2?0:3);
 memset(lastOn,255,sizeof lastOn);
 for(i=0;i<take.n;i++){
  if(!(i&511))audioSlice();
  e=&take.e[i];c=e->s&15;
  if(ON(*e))lastOn[c][e->a]=i;
  if(!OFF(*e))continue;
  idx=lastOn[c][e->a];if(idx<0)continue;
  lastOn[c][e->a]=-1;
  if(e->at<leftTime||take.e[idx].at>=right)continue;
  x=208+(take.e[idx].at>leftTime?(take.e[idx].at-leftTime)/scale:0);
  tail=208+(e->at>right?800:(e->at-leftTime)/scale);
  w=limit(tail-x,3,1008-x);if(x+w>1008)w=1008-x;
  top=roll?bottomKey+23-e->a:c;
  if(top<0||(roll&&top>23))continue;
  y=174+top*(roll?18:27)+(roll?2:15-e->a%12);
  box(x,y,w,roll?14:7,idx==selected?9:muted[c]?3:c+1==k.channel?8:c==focus?5:7);
  if(!playing&&inside(x,y,w,roll?14:7)){picked=800;arg=idx;}
 }
 }
 if(capture)drawIncoming(t,right);
 newHead=208+(t-leftTime)/scale;
 for(i=0;i<432;i++)memcpy(under[i],pixels[174+i]+newHead,2);
 box(newHead,174,2,432,playing?9:4);
 if(roll&&!playing&&!picked&&inside(208,174,800,432))picked=801;
 button(16,621,180,'P',arm==focus,"P Instrument %03d",program[focus]+1);
 button(200,621,132,'+',0,"Pitch %03d",pitch);button(336,621,140,'B',0,"B Vel %03d",vel);
 button(480,621,173,'A',0,"A %lu ms",mark);button(657,621,180,'G',0,"G Gate %d",length);
 button(841,621,167,338,0,"Ins Add note");
 button(16,667,115,'N',0,"N New");button(135,667,132,'L',0,"L Load MIDI");
 button(271,667,125,'W',0,"W Save");button(400,667,117,'U',0,"U Undo");
 button(521,667,148,339,0,"Del Delete");button(673,667,160,331,0,"< Prev note");button(837,667,171,333,0,"Next note >");
 button(16,703,170,'I',arm>=0,arm>=0?"Arm %02d / I release":"I Original input",arm+1);
 button(194,703,146,'H',monitor,"H Echo %s",monitor?"ON":"OFF");
 button(348,703,154,'Q',quant!=0,"Q Grid %s",quant==1?"1/8":quant==2?"1/16":"OFF");
 if(capture&&arm>=0)text(518,711,9,"REC CH %02d   %.21s   %d notes",arm+1,arm==9?"GM Drums":gm[program[arm]],liveCount);
 else{
  button(515,703,145,315,0,"F1 Envelope");
  button(666,703,148,324,0,"F10 Arpeggio");
  text(825,711,3,"P Voice  D Details");
 }
}
/* End MIXER.H */

/* Cache only the note area of a playing, unedited page. Preserve the
   two background pixels per row under the playhead. A changed mouse
   position, command, page turn or recording always gets a full draw. */
static int cacheOK,prevX,prevY;

#include "PANEL.H"
static void draw(void){
 int i,j,x,y,first=col&16,val,lit,offset=bar/8*8;
 static char *sound[]={"Wood","Rim","Bell"};
 Pattern *p=&k.pat[slot];
 picked=arg=0;
 reuseGrid=cacheOK && playing && !capture && !drums &&
   prevX==mx && prevY==my && pos/(800*scale)*(800*scale)==leftTime;
 cacheOK=0;
 newHead=-1;
 for(i=0;i<768;i+=16){
  if(reuseGrid){
   for(j=i;j<i+16;j++){
    if(j>=174&&j<606){
     memset(pixels[j],1,208);
     memcpy(pixels[j]+oldHead,under[j-174],2);
    }else memset(pixels[j],1,1024);
   }
  }else memset(&pixels[i],1,16*1024);
  audioSlice();
 }
 box(0,0,1024,42,0);
 if(page){patchPanel();goto footer;}
 text(16,13,5,"GAIA 2.00");
 if(!inLibrary&&!browse){
 button(125,5,96,316,!drums,"F2 Studio");button(225,5,96,317,drums,"F3 GM");
 button(553,5,139,319,0,"F5 GM On");
 }else button(125,5,196,27,0,"Esc Back");
 text(701,13,online?6:8,online?(byteMode?"SB %03Xh DSP 38":"SB %03Xh UART"):"MIDI OFFLINE",base);

 if(inLibrary){drawLibrary();goto footer;}
 if(!drums||browse){mixer();goto footer;}
 text(336,13,4,"PAT %02d %s %s   %s",slot+1,dirty?"*":" ",song?"SONG":"PATTERN",capture?"MIDI REC":playing?"MIDI PLAY":"");
 text(875,13,4,"%s",project);
 button(16,53,94,' ',running,"Space Play");button(114,53,78,'S',0,"S Stop");
 button(196,53,78,'R',rec,"R Rec");button(278,53,93,'+',0,"BPM %3d",k.bpm);
 button(375,53,76,'U',0,"U Tap");button(455,53,99,'Y',k.swing!=50,"Swing %d",k.swing);
 button(558,53,103,'N',0,"%d steps",p->steps);button(665,53,89,9,0,"Page %d",1+first/16);
 button(758,53,117,'I',0,"Keys: all");button(879,53,128,'H',0,"GM out %02d",k.channel);
 button(16,95,94,'K',k.click,k.click?"K Click ON":"K Click");
 button(114,95,102,179,0,"Level %02d",k.level);button(220,95,98,151,0,"%s",sound[k.tone]);
 button(322,95,111,'9',0,"Beats %d",k.meter);button(437,95,117,150,0,"Divide x%d",1<<k.sub);
 button(558,95,103,'0',0,"Count %d",k.count);
 box(675,95,7,32,running&&now()-blink<85?8:3);
 text(693,103,rec?8:5,"%s",pre&&running?"COUNT IN":rec?"RECORD":running?"PLAY":"STOP");
 if(running)text(795,103,4,"PAT %02d   STEP %02d   ROW %02d",current+1,step+1,part+1);
 else button(795,95,213,321,0,"F7 Learn GAIA key");
 text(16,150,3,"INSTRUMENT    M   S   MAP  KEY  VEL");
 for(j=0;j<16;j++){
  x=304+j*44;lit=running&&step==first+j&&current==slot;
  box(x,141,41,31,lit?8:j%4==0?7:2);text(x+12,149,lit||j%4==0?0:4,"%02d",first+j+1);
 }
 for(i=0;i<8;i++){
  y=177+i*39;
  box(16,y,279,34,i==row?7:2);
  text(23,y+9,i==row?0:4,"%s",name[i]);
  text(131,y+9,k.mute[i]?8:0,"M");text(161,y+9,solo==i?9:0,"S");
  text(184,y+9,i==row?0:5,"%2d  %3d  %3d",k.pad[i]+1,k.key[k.pad[i]],k.vel[i]);
  if(inside(16,y,279,34)){arg=i;picked=mx<118?'T':mx<150?'M':mx<180?'Z':mx<210?'P':mx<250?'L':152;}
  for(j=0;j<16;j++){
   x=304+44*j;val=p->hit[i][first+j];
   lit=running&&current==slot&&step==first+j;
   if(row==i&&col==first+j)box(x-1,y-1,43,36,4);
   box(x,y,41,34,val?(audible(i)?(val==127?8:val<65?7:5):3):(j/4%2?2:10));
   if(lit)box(x,y,41,3,9);
   if(val)text(x+9,y+9,0,"%3d",val);
   else if(!(j%4))box(x+19,y+15,3,3,3);
   if(inside(x,y,41,34)){picked=500;arg=i*32+first+j;}
  }
 }
 text(16,504,5,"VELOCITY  /  %s",name[row]);text(16,527,4,"Step %02d     Velocity %03d",col+1,p->hit[row][col]);
 text(16,550,3,"Click bar to set strength");
 for(j=0;j<16;j++){
  x=304+j*44;val=p->hit[row][first+j];
  box(x,497,41,75,2);
  if(val){i=(val*74+126)/127;box(x+4,572-i,33,i,j+first==col?9:5);}
  if(inside(x,497,41,75)){picked=400;arg=first+j;}
 }
 text(16,592,3,"BANK");
 for(j=0;j<32;j++){
  x=65+j*29;box(x,583,26,31,j==slot?5:2);text(x+5,591,j==slot?0:4,"%02d",j+1);
  if(inside(x,583,26,31))picked=1000+j;
 }
 button(16,624,90,'J',song,"J Song");button(110,624,85,'D',0,"Rows %d",k.bars);
 button(199,624,80,'G',0,"Pat %02d",k.order[bar]+1);
 button(283,624,80,'Q',0,"Times %d",k.repeat[bar]);
 for(j=0;j<8&&offset+j<k.bars;j++){
  i=offset+j;button(372+j*80,624,76,600+i,i==bar,"%02d x%02d",k.order[i]+1,k.repeat[i]);
 }
 button(16,669,90,'F',0,"F Fill");button(110,669,85,'C',0,"C Copy");button(199,669,80,'V',0,"V Paste");
 button(283,669,80,'L',learn,"L Learn");button(372,669,113,'Z',solo>=0,"Z Solo");
 button(489,669,180,320,0,"F6 Library");
 button(673,669,88,'O',0,"O Open");button(765,669,93,'W',0,"W Save");
 button(862,669,145,'E',0,"E Export MIDI");
 text(16,713,3,"Arrows select   Enter hit   A accent   Del clear row   M mute   1-8 map   Tab page   B next song row   Esc exit");
footer:
 box(0,736,1024,32,0);
 text(16,744,confirm?9:5,"%s",confirm?((dirty||changed)?"Save before exit?   Y save   N discard   Esc cancel":"Exit Studio?   Y yes   N stay"):status);
 if(confirm){
  /* Discard is always explicit. Blank clicks leave the prompt open. */
  picked=0;
  box(160,270,704,185,0);box(160,270,704,5,9);
  text(188,300,9,"STUDIO   /   EXIT");
  text(188,339,4,"%s",dirty||changed?"Save your changes before leaving Studio?":"Exit Studio and return to DOS?");
  button(188,390,194,'Y',0,dirty||changed?"Y Save and exit":"Y Exit to DOS");
  button(394,390,194,'N',0,dirty||changed?"N Discard":"N Stay");
  button(600,390,194,27,1,"Esc Cancel");
 }
 if(routeAsk){
  picked=0;
  box(120,270,784,185,0);box(120,270,784,5,9);
  text(145,298,9,"GAIA SH-01   /   GM SYSTEM ON");
  text(145,337,4,"Send GM System On to all connected receivers? This can reset part settings.");
  button(145,387,220,'Y',0,"Y Send GM On");button(380,387,180,27,0,"Esc Cancel");
 }
 if(naming){
  box(135,245,754,272,0);box(135,245,754,4,5);
  text(165,275,5,"%s",naming==1?"SAVE GM PROJECT":naming==2?"EXPORT MIDI   /   ONE PASS":"SAVE STUDIO TAKE");
  text(165,315,4,"Type a new name or press Enter to accept. Extension added automatically.");
  box(165,351,190,40,replaceText?5:2);
  text(181,363,replaceText?0:4,"%-8s .%s",stem,extension());
  text(165,406,8,"%s",problem);
  button(165,452,140,13,1,"Enter Save");button(315,452,140,27,0,"Esc Cancel");
  text(487,460,3,"1-8 letters, digits, - or _");
 }
 if(form){
  static const char *labels[]={"Tempo / BPM","Title","Author","Date"};
  picked=0;box(152,142,720,480,0);box(152,142,720,5,5);
  text(184,173,5,form==1?"NEW RECORDING":"RECORDING DETAILS");
  text(184,209,3,"Type BPM first (30-240).  Tab or click for optional details.");
  for(i=0;i<4;i++){
   int yy=250+i*54;
   text(184,yy+8,field==i?5:4,"%s",labels[i]);
   box(315,yy,514,34,field==i?5:2);
   text(330,yy+8,field==i?0:4,"%s%s",draft.field[i],field==i?"_":"");
   if(inside(180,yy,650,34))picked=5300+i;
  }
  text(184,477,invalid?9:3,invalid?"Enter a tempo from 30 to 240 BPM.":
       "Tempo sets click and grid. Existing notes keep their timing.");
  button(184,535,209,13,1,form==1?"Enter  Create":"Enter  Apply");
  button(408,535,175,27,0,"Esc  Cancel");
 }
 if(picker){
  picked=0;box(8,44,1008,682,0);box(8,44,1008,4,5);
  text(22,65,5,"CHANNEL %02d   /   SELECT A GM INSTRUMENT     Click a voice or use arrows and Enter",focus+1);
  button(850,56,150,27,0,"Esc Cancel");
  for(i=0;i<128;i++)
   button(16+i/16*124,100+i%16*36,121,5000+i,i==choicePC,"%.14s",gm[i]);
  text(24,691,4,"Selected %03d  %s     Applies at song start. Later program changes remain.",choicePC+1,gm[choicePC]);
 }
 if(mouse){
  for(i=-7;i<=7;i++){pixels[my][mx+i]=4;pixels[my+i][mx]=4;}
  pixels[my][mx]=0;
 }
 prevX=mx;prevY=my;
 cacheOK=playing&&!capture&&!drums&&newHead>=208&&!confirm&&
         !routeAsk&&!browse&&!inLibrary&&!naming;
 flip();
}
static void mousePoll(void){
 union REGS r;int press,d;
 if(!mouse)return;
 memset(&r,0,sizeof r);r.w.ax=3;int386(51,&r,&r);
 if(mx!=r.w.cx||my!=r.w.dx)refresh=1;
 mx=limit(r.w.cx,8,1015);my=limit(r.w.dx,8,759);
 press=r.w.bx&~buttons;buttons=r.w.bx;
 if(page&&drag>=0){
  if(buttons&1){if(refresh)moveNode();return;}
  drag=-1;
 }
 if(!press)return;
 if(page){
  draw();cacheOK=0;
  if(picked>=7000&&picked<=7003){envStage=drag=picked-7000;refresh=1;return;}
  if(picked)command(picked,press&2?-1:1);
  return;
 }
 cacheOK=0;
 if(form||picker||confirm||routeAsk){
  if(press&2)command(27,1);
  else if(press&1){draw();cacheOK=0;if(picked)command(picked,1);}
  return;
 }
 if(naming){if(inside(165,452,140,32))command(13,1);else if(inside(315,452,140,32))command(27,1);return;}
 if(press&4){command('S',1);return;}
 d=press&2?-1:1;
 draw();cacheOK=0;
 if(bench){if(picked=='S'||picked==' ')command(picked,1);return;}
 if(inLibrary||browse||picked==316||picked==317||picked==319){if(picked)command(picked,d);return;}
 if(!drums){
  if(picked==800){chooseRow(take.e[arg].s&15);selectNote(arg);refresh=1;}
  else if(picked==801){selected=-1;pitch=bottomKey+23-(my-174)/18;mark=leftTime+(mx-208)*scale;command(338,1);}
  else if(picked)command(picked,d);
  return;
 }
 if(picked==500){row=arg/32;col=arg%32;action(d<0?'A':'X',1);}
 else if(picked==400){col=arg;action(400,(572-my)*127/75);}
 else if(picked>=600&&picked<632){bar=picked-600;refresh=1;}
 else if(picked){if(inside(16,177,279,312))row=arg;command(picked,d);}
}
static void mouseInit(void){
 union REGS r;
 memset(&r,0,sizeof r);int386(51,&r,&r);mouse=r.w.ax==65535;
 if(mouse){
  r.w.ax=7;r.w.cx=8;r.w.dx=1015;int386(51,&r,&r);
  r.w.ax=8;r.w.cx=8;r.w.dx=759;int386(51,&r,&r);
 }
}
static void palette(void){
 static U8 colors[][3]={{2,4,7},{4,6,10},{9,13,19},{31,38,44},{58,61,63},
 {15,56,49},{33,59,31},{22,38,57},{63,27,22},{63,49,13},{12,16,23}};
 unsigned i;outp(0x3c8,0);
 for(i=0;i<sizeof colors;i++)outp(0x3c9,((U8*)colors)[i]);
}
int main(int argc,char **argv){
 int a;unsigned frame=0;union REGS r;
 byteMode=argc==2 && !stricmp(argv[1],"/DSP");
 init();patchDefaults();step=-1;
 if(!video()){bios(3,0,0,0);puts("Requires banked VESA 105h (1024 x 768 x 256). Check the video BIOS or VESA driver.");return 1;}
 signal(SIGINT,cancel);mouseInit();palette();pit(0x34);connectSB();
 while(!quit&&!failed&&!interrupted){
  service();tickTake();pollMidi();
  /* Poll continuously during the dump. A VGA redraw can lose MIDI bytes. */
  if(reading){
   if(now()-readStart>3500){reading=0;say("Incomplete patch. Check device ID, both DIN cables and SysEx. Local values kept.");}
   else if(kbhit()){a=getch();if(!a||a==224)getch();else if(a==27)patchKey(27,1);}
   continue;
  }
  if(bench&&!online){
   allStop();bench=0;say("MIDI offline. Check Sound Blaster DSP.");refresh=1;
  }
  if(bench==2){
   /* No UI calls during the static pass. Keep S, Esc and Space live. */
   if(kbhit()){
    a=getch();if(!a||a==224)getch();
    else command(toupper(a),1);
   }
   continue;
  }
  mousePoll();
  if(reading)continue;
  if(kbhit()){
   a=getch();if(!a||a==224)a=getch()+256;else if(!form)a=toupper(a);
   cacheOK=0;command(a,1);
   if(bench&&!online){
   allStop();bench=0;say("MIDI offline. Check Sound Blaster DSP.");refresh=1;
  }
  if(bench==2){draw();continue;}
  }
  if(!reading&&refresh&&now()-frame>=25){refresh=0;frame=now();draw();}
 }
 allStop();if(dspReady)reset();pit(0x36);
 if(mouse){memset(&r,0,sizeof r);int386(51,&r,&r);}
 bios(3,0,0,0);if(failed)puts("Video bank error.");
 return failed;
}
#endif
