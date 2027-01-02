/* Studio transport and non-destructive file operations. F2/F3 never
   start, stop or reinitialise either engine. */
#ifndef HOST_TEST
#include "FILES.H"
#endif
static void allStop(void){finishTake();stop();}
static void studioKey(int a,int d){
 int i,j,key=pitch,v=vel,len=length;MS at=mark;
 if(a>=500&&a<516){focus=a-500;selected=-1;return;}
 if(reserved10==GMFILE&&focus==spare&&(a=='P'||a=='T'||a==338||a==13)){
  say("Reserved for SC-55 percussion. Choose another channel.");return;
 }
 switch(a){
 case ' ':transport(0);return;
 case 'R':transport(1);return;
 case 'K':k.click^=1;dirty=1;return;
 case 'M':muted[focus]^=1;if(muted[focus])silence(focus);return;
 case 9:case 328:case 336:focus=(focus+(a==328?15:1))%16;selected=-1;return;
 case 'T':
  if(testCh>=0)emit(128+testCh,testPitch,0);
  testAt=now();testCh=focus;testPitch=pitch;emit(144+focus,pitch,vel);return;
 case 'P':
  if(focus==9&&reserved10&&reserved10!=GMFILE){say("F5 restores normal drum kit changes");return;}
  if(playing){say("Stop the take to set its initial program");return;}
  i=(program[focus]+128+d)%128;emit(192+focus,i,0);
  if(!playing&&take.n<LIMIT){
   Event e;checkpoint();e.s=192+focus;e.a=i;e.b=e.pad=0;e.at=0;
   for(j=0;j<take.n&&!take.e[j].at;j++)if(take.e[j].s==e.s)take.e[j].a=i;
   for(j=0;j<take.n&&!take.e[j].at&&take.e[j].s!=e.s;j++){}
   if(j==take.n||take.e[j].at){memmove(take.e+1,take.e,take.n*sizeof e);take.e[0]=e;take.n++;}
   selected=-1;changed=1;
  }
  return;
 case 'V':roll=!roll;return;
 case 'Z':scale=scale==10?5:scale==5?20:10;return;
 }
 if(playing){say("Stop the take before editing");return;}
 if(a=='L'||a=='W'||a=='N'){
  if(running){say("Stop the drum loop before file operations");return;}
  finishTake();
  if(a=='W'){if(take.n)askName(3,0);else say("Empty take");return;}
  if(changed){say("W saves your edits before New or Load");return;}
  if(a=='N'){take.n=undoOK=0;pos=mark=0;selected=-1;strcpy(title,"Untitled");say("New take");return;}
#ifndef HOST_TEST
  drumFiles=0;scan();
#endif
  return;
 }
 if(a=='U'){
  if(undoOK){take=undoTake;selected=-1;changed=1;undoOK=0;say("Edit undone");}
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
 if(reserved10==GMFILE&&focus==spare&&(a=='P'||a=='T'||a==338||a==13)){
  say("Reserved for SC-55 percussion. Choose another channel.");return;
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
 if(padsOpen){padCommand(a,d);return;}
 if(inLibrary){libraryKey(a);return;}
 if(naming){nameKey(a);return;}
 if(routeAsk){routeKey(a);return;}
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
 if(a==27){allStop();confirm=1;return;}
 if(a=='S'){allStop();return;}
 if(a==316||a==317){learn=0;drums=a==317;say(drums?"RD-6   /   F2 returns to Studio":"Studio   /   F3 opens drums");return;}
 if(a==319){
  if(running||playing){say("S stops both transports before routing");return;}
  if(!reserved10&&k.channel!=10){say("Set RD-6 out to 10 first");return;}
  finishTake();routeAsk=1;return;
 }
 if(a==321){if(running||playing){say("Press S before pad setup");return;}finishTake();padSetup();return;}
 if(a==320){if(!running&&!playing)drums=1;enterLibrary();return;}
 if(a==318){if(running)stop();else start(0);return;}
 if(drums){
  if(reserved10&&a=='H'){say("F5 restores SC-55 before changing drum output");return;}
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
