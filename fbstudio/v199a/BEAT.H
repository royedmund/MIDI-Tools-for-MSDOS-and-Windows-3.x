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
static int routeLocked(void);
static Kit k,stage;
static Pattern clip;
static int song,slot,row,col,dirty,solo=-1,bar;
static int note[8]={36,39,40,42,45,46,50,51};
static const char *name[8]={"Bass drum","Clap","Snare","Closed hat","Low tom","Open hat","High tom","Cymbal"};
static char status[100]="Ready";
static int audible(int i){return solo<0?!k.mute[i]:i==solo;}
static const U8 padDefault[8]={36,38,42,46,49,45,41,51};
static void init(void){
 int i;
 memset(&k,0,sizeof k);memcpy(k.tag,"RD19",4);k.bpm=120;k.swing=50;
 k.input=k.channel=10;k.level=40;k.meter=4;k.bars=1;
 for(i=0;i<8;i++){k.pad[i]=i;k.key[i]=padDefault[i];k.vel[i]=90;}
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
 if(stage.channel!=10&&routeLocked())return 0;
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
