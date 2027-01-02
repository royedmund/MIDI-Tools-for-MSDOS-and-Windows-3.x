/* Same 1024x768 surface and hit testing as the RD-6. The time axis is
   clock time, so imported tempo changes are reflected in note positions. */
static const char *pitchNames[]={"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
static MS leftTime;
static int bottomKey;
static void mixer(void){
 int i,c,x,y,w,j,idx,shade,top,tail;
 static int lastOn[16][128];
 MS t=playing?pos:mark,span=800*scale,right;
 Event *e;
 text(336,13,4,"%s%s",title,changed?" *":"");
 text(870,13,4,"%05d EVENTS",take.n);
 if(browse){
  button(16,54,120,8,0,"Up folder");button(142,54,100,329,0,"PgUp");
  button(248,54,100,337,0,"PgDn");button(354,54,120,27,0,"Esc Back");
  text(498,62,5,"%s   %d entries",drumFiles?"RD-6 projects":"MIDI files",total);
  text(16,99,4,"%.119s",folder);
  for(i=choice/16*16;i<total&&i<choice/16*16+16;i++){
   y=130+(i%16)*36;button(16,y,990,2000+i,i==choice,"%-15s    %-12s    %9lu bytes",items[i].file,items[i].dir?"Folder":drumFiles?"Project":"MIDI",items[i].bytes);
  }
  return;
 }
 button(16,53,116,' ',playing&&!capture,playing?"Space End":"Space Play");button(136,53,91,'S',0,"S Stop");
 button(231,53,112,'R',capture,capture?"R End take":"R Record");
 button(347,53,113,318,running,"F4 Drums");button(464,53,101,'K',k.click,"K Click");
 button(569,53,97,'T',0,"T Test");button(670,53,105,'M',muted[focus],"M Mute");
 button(779,53,108,'V',roll,roll?"V Tracks":"V Roll");button(891,53,117,'Z',0,"Z Zoom");
 text(16,105,5,"CH %02d   %-5s   %s",focus+1,device(focus),playing?(capture?"RECORD":"PLAY"):"EDIT");
 text(247,105,4,"%lu.%03lu s",t/1000,t%1000);
 text(440,105,running?6:3,"RD-6   %s   PAT %02d   STEP %02d   %d BPM",running?"ON ":"OFF",running?current+1:slot+1,step+1,k.bpm);
 text(863,105,5,"PAD IN %02d",k.input);
 leftTime=t/span*span;right=leftTime+span;
 bottomKey=limit(pitch-12,0,104);
 box(16,140,992,30,0);text(24,147,3,roll?"PITCH   /   CH %02d":"TRACK    OUTPUT",focus+1);
 for(i=0;i<8;i++)text(212+i*100,147,4,"%lu ms",leftTime+i*100*scale);
 for(i=0;i<(roll?24:16);i++){
  y=174+i*(roll?18:27);
  if(roll){
   j=bottomKey+23-i;shade=strchr("1368A","0123456789AB"[j%12])!=NULL;
   box(16,y,188,17,j==pitch?5:shade?2:4);
   text(30,y,shade&&j!=pitch?4:0,"%3d   %s%d",j,pitchNames[j%12],j/12-1);
   box(208,y,800,17,shade?1:2);
  }else{
   box(16,y,188,26,i==focus?5:2);
   text(21,y+5,i==focus?0:muted[i]?3:active[i]?6:4,"%02d %-5s %.12s",i+1,device(i),muted[i]?"MUTED":i+1==k.channel?"Percussion":gm[program[i]]);
   if(inside(16,y,992,26))picked=500+i;
   box(208,y,800,26,i==focus?10:2);
  }
 }
 for(j=0;j<16;j++)box(208+j*50,174,1,432,j%2?0:3);
 memset(lastOn,255,sizeof lastOn);
 for(i=0;i<take.n;i++){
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
 box(208+(t-leftTime)/scale,174,2,432,4);
 if(roll&&!playing&&!picked&&inside(208,174,800,432))picked=801;
 if(focus==9&&reserved10){
  for(j=0;j<8&&note[j]!=pitch;j++){}
  button(16,621,180,319,0,"%s",j<8?name[j]:reserved10==SPLIT?"SC-55 drums":"No RD-6 voice");
 }else button(16,621,180,'P',0,"P Program %03d",program[focus]+1);
 button(200,621,132,'+',0,"Pitch %03d",pitch);button(336,621,140,'B',0,"B Vel %03d",vel);
 button(480,621,173,'A',0,"A %lu ms",mark);button(657,621,180,'G',0,"G Gate %d",length);
 button(841,621,167,338,0,"Ins Add note");
 button(16,667,115,'N',0,"N New");button(135,667,132,'L',0,"L Load MIDI");
 button(271,667,125,'W',0,"W Save");button(400,667,117,'U',0,"U Undo");
 button(521,667,148,339,0,"Del Delete");button(673,667,160,331,0,"< Prev note");button(837,667,171,333,0,"Next note >");
 text(16,711,3,"Tab Channel   Arrows Select   +/- Pitch   PgUp/Dn Time   Left/right click +/-   Esc Exit");
}
