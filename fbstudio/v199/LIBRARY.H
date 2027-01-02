#include "GROOVES.H"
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
