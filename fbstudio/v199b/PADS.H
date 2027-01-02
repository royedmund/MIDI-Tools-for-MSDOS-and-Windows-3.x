/* The Axiom sends notes, not pad numbers. Stage eight unique Note Ons
   before committing. An input note can equal another row's output. */
static int drums,padsOpen,training,lastPad,padChannel,lastVelocity;
static U8 trial[8],routes[8];
static void padSetup(void){
 release();learn=0;padsOpen=1;training=lastPad=-1;padChannel=k.input;
 memcpy(trial,k.key,8);memcpy(routes,k.pad,8);
 say("Strike a pad to test it. L learns eight pads in order.");
}
static int rowForPad(int p){
 int i;
 for(i=0;i<8;i++)if(routes[i]==p)return i;
 return -1;
}
static void auditionPad(int p,int v){
 int i=rowForPad(p);
 if(i<0)return;
 lastPad=p;lastVelocity=v;voice(i,v);gate=now();refresh=1;
}
static void padReceive(int ch,int key,int v){
 int i;
 refresh=1;
 if(ch!=padChannel){
  sprintf(status,"Received CH %02d key %03d. I changes pad input. Keep keys on a separate channel.",ch,key);return;
 }
 if(training>=0){
  for(i=0;i<training;i++)if(trial[i]==key){
   say("Already learned that key. Strike a different pad.");return;
  }
  trial[training]=key;auditionPad(training,v);
  if(++training==8){training=-1;say("Eight pads learned. Test them or press Enter to apply.");}
  else sprintf(status,"Strike pad %d for %s",training+1,name[training]);
  return;
 }
 for(i=0;i<8;i++)if(trial[i]==key){
  auditionPad(i,v);sprintf(status,"Pad %d   /   %s   /   Velocity %d",i+1,name[rowForPad(i)],v);return;
 }
 sprintf(status,"Key %d is unassigned. Press L to learn your eight pads.",key);
}
static void padCommand(int a,int d){
 int i;
 if(a==27||a==321||a==316||a==317){
  release();padsOpen=0;drums=a!=316;say("Pad setup cancelled");return;
 }
 if(a=='L'||a=='D'){
  for(i=0;i<8;i++)routes[i]=i;
  memcpy(trial,padDefault,8);lastPad=-1;
  training=a=='L'?0:-1;
  if(a=='D')padChannel=10;
  say(a=='L'?"Strike pad 1 for Bass drum":"Studio defaults ready. Enter applies. Esc cancels.");return;
 }
 if(a=='I'){
  if(training>0){say("Restart with L before changing channel");return;}
  padChannel=(padChannel+15+d)%16+1;lastPad=-1;return;
 }
 if(training>=0){say("Finish all eight pads or Esc to cancel");return;}
 if(a>='1'&&a<='8'){auditionPad(a-'1',100);return;}
 if(a!=13)return;
 if(memcmp(k.key,trial,8)||memcmp(k.pad,routes,8)||k.input!=padChannel){
  memcpy(k.key,trial,8);memcpy(k.pad,routes,8);k.input=padChannel;dirty=1;
 }
 release();padsOpen=0;drums=1;say("Axiom pads applied. W saves the mapping with the R19 project.");
}
