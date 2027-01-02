/* Shared performance engine. Views only affect the command dispatcher.
   Keep the original take immutable during playback and capture layers. */
#include "SONG.C"
static Song take,work,undoTake;
#include "SC55.H"
static int naming,roll,focus,playing,capture,changed,undoOK,cursor,browse;
static int selected=-1, pitch=60,vel=90,length=250,scale=10;
static MS origin,pos,mark,paintTime,testAt;
static int testPitch,testCh=-1,used,muted[16],program[16],active[16];
static int owner[16][128],pedal[16],recorded[16][128];
static char title[32]="Untitled";
static const char *gm[]={
#include "GM.H"
};
static void send3(int s,int a,int b){
 /* Kit changes can replace the per-key receive mask. Preserve file
    events for export but keep the current kit during split playback. */
 if(reserved10==SPLIT&&(s==201||(s==185&&(a==0||a==32))))return;
 /* The song, capture and screen retain their logical channels. Only
    the final port write moves CH10. The pattern engine bypasses this. */
 if(reserved10==GMFILE){
  if((s&15)==spare)return;
  if((s&15)==9)s=(s&240)|spare;
 }
 if(!tx(s)||!tx(a))return;
 if((s&240)!=192&&(s&240)!=208)tx(b);
}
static void emit(int s,int a,int b){
 int c=s&15;
 used|=1<<c;
 if((s&240)==192)program[c]=a;
 if((s&240)==144&&b)active[c]++;
 if(((s&240)==128||((s&240)==144&&!b))&&active[c])active[c]--;
 send3(s,a,b);
}
static void checkpoint(void){undoTake=take;undoOK=1;}
static void silence(int c){
 send3(176+c,64,0);send3(176+c,123,0);active[c]=0;
}
static void finishTake(void){
 int i,j;
 if(capture){
  /* Close notes held at Stop. Reserve enough space during capture. */
  for(i=0;i<16;i++){
   for(j=0;j<128;j++)if(recorded[i][j]){
    Event e;e.at=pos+1;e.s=128+i;e.a=j;e.b=e.pad=0;put(&take,e);
   }
   if(pedal[i]){
    Event e;e.at=pos+1;e.s=175+pedal[i];e.a=64;e.b=e.pad=0;put(&take,e);
   }
  }
 }
 for(i=0;i<16;i++)if(used&(1<<i))silence(i);
 memset(owner,0,sizeof owner);memset(recorded,0,sizeof recorded);
 memset(pedal,0,sizeof pedal);
 testCh=-1;playing=capture=used=0;refresh=1;
}
static MS clickTime;
static unsigned phase,beatNo;
static void transport(int record){
 if(playing){finishTake();say("Take stopped");return;}
 if(!record&&!take.n){say("L opens MIDI files. R starts a take.");return;}
 if(routeFailed){say("F5 restore required after MIDI error");return;}
 if(reserved10==GMFILE&&((occupied(&take,1)&(1<<spare))||(record&&focus==spare))){
  say("Spare channel in use. F5 restore, then G from F5 to choose again.");return;
 }
 finishTake();if(record)checkpoint();
 work=take;cursor=0;playing=1;capture=record;pos=0;selected=-1;
 origin=now();paintTime=clickTime=origin;phase=beatNo=0;
 say(record?"Recording a layer   /   S stops all   /   R ends take":"Playing MIDI   /   Space ends take");
}
/* A note release must go to its original output even after changing
   focus. Channel 10 (configurable) stays with the pads on both pages. */
static void inputEvent(int s,int a,int b){
 int c=s&15,m=s&240,out=focus;
 Event e;
 if(confirm||browse||inLibrary||naming||routeAsk)return;
 if(padsOpen){if(m==144&&b)padReceive(c+1,a,b);return;}
 if(c==k.input-1){
  int i;
  if(m!=144||!b)return;
  pad(a,b);
  /* Capture mapped one-shots in Studio. Pattern record owns its own grid.
     The sorted insert in put() also handles the short future release. */
  if(!capture||rec)return;
  for(i=0;i<8;i++)if(k.key[k.pad[i]]==a){
   if(take.n>LIMIT-2066){finishTake();say("Event limit reached");return;}
   e.at=now()-origin;e.s=143+k.channel;e.a=note[i];e.b=b;e.pad=0;
   put(&take,e);e.at++;e.s-=16;e.b=0;put(&take,e);changed=1;break;
  }
  return;
 }
 if(m==128||(m==144&&!b)){
  if(!owner[c][a])return;
  out=owner[c][a]-1;owner[c][a]=0;
 }else if(m==144){
  if(owner[c][a])inputEvent(128+c,a,0);
  if(out==spare)return;
  owner[c][a]=out+1;
 }else if(m==176&&a==64){
  if(b<64&&pedal[c])out=pedal[c]-1;
  if(out==spare)return;
  pedal[c]=b>=64?out+1:0;
 }
 if(reserved10==GMFILE&&out==spare)return;
 if(!muted[out]||m==128||(m==144&&!b)||(m==176&&a==64&&!b))emit(m+out,a,b);
 if(!capture)return;
 pos=now()-origin;
 if(take.n>=LIMIT-2064){finishTake();say("Event limit reached. Save this take.");return;}
 e.at=pos;e.s=m+out;e.a=a;e.b=b;e.pad=0;
 if(ON(e))recorded[out][a]=1;
 if(OFF(e))recorded[out][a]=0;
 put(&take,e);changed=1;
}
static void receiveByte(int b){
 static int state,key=-1;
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
  if(!muted[e->s&15])emit(e->s,e->a,e->b);
 }
 if(!capture&&cursor==work.n){finishTake();say("Take complete");}
 if(t-paintTime>=80){paintTime=t;if(!drums)refresh=1;}
}
#include "NAME.H"
static int drumFiles;
static void selectNote(int i){
 int j=pairEnd(&take,i);selected=i;if(i<0)return;
 pitch=take.e[i].a;vel=take.e[i].b;mark=take.e[i].at;
 if(j>=0)length=take.e[j].at-mark;
}
static void openMidi(const char *path,const char *label){
 int i;const char *err=readSong(path,&work);
 if(err){say(err);return;}
 if(reserved10==GMFILE&&(occupied(&work,1)&(1<<spare))){
  say("File uses reserved channel. Esc, F5 Y to restore, then reload.");return;
 }
 take=work;undoOK=changed=browse=0;selected=-1;pos=mark=0;
 memset(muted,0,sizeof muted);memset(program,0,sizeof program);
 for(i=take.n-1;i>=0;i--)if((take.e[i].s&240)==192)program[take.e[i].s&15]=take.e[i].a;
 for(i=0;i<take.n;i++)if(ON(take.e[i])){
  if(selected<0||(take.e[i].s&15)!=9){focus=take.e[i].s&15;selectNote(i);}
  if(focus!=9)break;
 }
 strcpy(title,label);say("MIDI loaded. Space plays original file channels.");
}
