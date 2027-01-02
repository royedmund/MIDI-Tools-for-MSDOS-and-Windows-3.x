/* Studio 1.99a - shared DOS console and transport. */
#include <signal.h>
#include <stdarg.h>
#include <ctype.h>
#include "BEAT.H"
#ifndef HOST_TEST
#include "VIDEO.H"
#include "SOUND.H"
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
static void start(int capture){
 stop();part=rep=beat=0;
 if(capture)song=0;
 current=song?k.order[0]:slot;
 rec=capture;running=1;elapsed=nextClick=0;
 pre=capture?k.count*k.meter*480:0;
 nextStep=pre;lastms=now();say(rec?"Recording pads - R ends capture":"Playing");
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
  k.key[p]=key;dirty=1;learn=0;say("Pad learned");
 }
 for(i=0;i<8;i++)if(k.key[k.pad[i]]==key){
  row=i;voice(i,v);gate=now();refresh=1;
  if(rec&&step>=0){
   j=step;
   if((elapsed/60000-startStep)*2>=nextStep-startStep)j=(j+1)%k.pat[current].steps;
   k.pat[current].hit[i][j]=v;dirty=1;col=j;
  }
  return;
 }
}
#include "PADS.H"
#include "TAKE.H"
#ifndef HOST_TEST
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
 if(a=='L'){learn=!learn;say(learn?"Strike the pad for this row":"Learn off");return;}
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
 case 'H':release();k.channel=(k.channel+15+d)%16+1;break;
 case 'I':k.input=(k.input+15+d)%16+1;break;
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
#include "LIBRARY.H"
#include "KEYS.H"
#ifndef HOST_TEST
#include "MIXER.H"
#include "PADVIEW.H"
static void draw(void){
 int i,j,x,y,first=col&16,val,lit,offset=bar/8*8;
 static char *sound[]={"Wood","Rim","Bell"};
 Pattern *p=&k.pat[slot];
 picked=arg=0;
 memset(pixels,1,sizeof pixels);
 box(0,0,1024,42,0);
 text(16,13,5,"STUDIO 1.99a");
 if(!padsOpen&&!inLibrary&&!browse){
 button(125,5,96,316,!drums,"F2 Studio");button(225,5,96,317,drums,"F3 RD-6");
 button(553,5,139,319,reserved10,reserved10?"F5 Restore 10":"F5 SC-55 Ch10");
 }else button(125,5,196,27,0,"Esc Back");
 text(701,13,online?6:8,online?"SB %03Xh  MIDI READY":"MIDI OFFLINE",base);
 if(padsOpen){drawPads();goto footer;}
 if(inLibrary){drawLibrary();goto footer;}
 if(!drums||browse){mixer();goto footer;}
 text(336,13,4,"PAT %02d %s %s   %s",slot+1,dirty?"*":" ",song?"SONG":"PATTERN",capture?"MIDI REC":playing?"MIDI PLAY":"");
 text(875,13,4,"%s",project);
 button(16,53,94,' ',running,"Space Play");button(114,53,78,'S',0,"S Stop");
 button(196,53,78,'R',rec,"R Rec");button(278,53,93,'+',0,"BPM %3d",k.bpm);
 button(375,53,76,'U',0,"U Tap");button(455,53,99,'Y',k.swing!=50,"Swing %d",k.swing);
 button(558,53,103,'N',0,"%d steps",p->steps);button(665,53,89,9,0,"Page %d",1+first/16);
 button(758,53,117,'I',0,"Pad in %02d",k.input);button(879,53,128,'H',0,"RD-6 out %02d",k.channel);
 button(16,95,94,'K',k.click,"K Click");
 button(114,95,102,179,0,"Level %02d",k.level);button(220,95,98,151,0,"%s",sound[k.tone]);
 button(322,95,111,'9',0,"Beats %d",k.meter);button(437,95,117,150,0,"Divide x%d",1<<k.sub);
 button(558,95,103,'0',0,"Count %d",k.count);
 box(675,95,7,32,running&&now()-blink<85?8:3);
 text(693,103,rec?8:5,"%s",pre&&running?"COUNT IN":rec?"RECORD":running?"PLAY":"STOP");
 if(running)text(795,103,4,"PAT %02d   STEP %02d   ROW %02d",current+1,step+1,part+1);
 else button(795,95,213,321,0,"F7 Axiom pads");
 text(16,150,3,"INSTRUMENT    M   S   PAD  KEY  VEL");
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
 text(16,713,3,"Arrows select   Enter hit   A accent   Del clear row   M mute   1-8 pad   Tab page   B next song row   Esc exit");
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
  box(90,260,844,260,0);box(90,260,844,5,9);
  text(120,288,9,"SC-55   /   DEVICE 17   /   PART 10");
  text(120,329,4,reserved10?"Restore stock SC-55 drum settings for this mode?":"G SC-55 file drums    Y Split eight keys    R RD-6 only (drops other drums)");
  text(120,365,4,"Stock GS Map 1 only. F5 or normal exit sends defaults, not custom settings.");
  if(!reserved10){
   int ch=freeChannel();
   if(ch>=0)text(120,401,5,"G borrows CH %02d for SC-55 Part 10. Load the song first.",ch+1);
   else text(120,401,9,"No spare channel for G. Mute RD-6 audio for SC-55 only.");
   button(120,454,172,'G',ch>=0,"G SC-55 file");
  }
  button(305,454,172,'Y',reserved10,reserved10?"Y Restore":"Y Split");
  if(!reserved10)button(490,454,172,'R',0,"R RD-6 only");
  button(675,454,158,27,0,"Esc Cancel");
  if(reserved10)text(120,401,5,"No hardware readback. Verify the result on the SC-55.");
 }
 if(naming){
  box(135,245,754,272,0);box(135,245,754,4,5);
  text(165,275,5,"%s",naming==1?"SAVE RD-6 PROJECT":naming==2?"EXPORT MIDI   /   ONE PASS":"SAVE STUDIO TAKE");
  text(165,315,4,"Type a new name or press Enter to accept. Extension added automatically.");
  box(165,351,190,40,replaceText?5:2);
  text(181,363,replaceText?0:4,"%-8s .%s",stem,extension());
  text(165,406,8,"%s",problem);
  button(165,452,140,13,1,"Enter Save");button(315,452,140,27,0,"Esc Cancel");
  text(487,460,3,"1-8 letters, digits, - or _");
 }
 if(mouse){
  for(i=-7;i<=7;i++){pixels[my][mx+i]=4;pixels[my+i][mx]=4;}
  pixels[my][mx]=0;
 }
 flip();
}
static void mousePoll(void){
 union REGS r;int press,d;
 if(!mouse)return;
 memset(&r,0,sizeof r);r.w.ax=3;int386(51,&r,&r);
 if(mx!=r.w.cx||my!=r.w.dx)refresh=1;
 mx=limit(r.w.cx,8,1015);my=limit(r.w.dx,8,759);
 press=r.w.bx&~buttons;buttons=r.w.bx;
 if(!press)return;
 if(confirm||routeAsk){
  if(press&2)command(27,1);
  else if(press&1){draw();if(picked)command(picked,1);}
  return;
 }
 if(naming){if(inside(165,452,140,32))command(13,1);else if(inside(315,452,140,32))command(27,1);return;}
 if(press&4){command('S',1);return;}
 d=press&2?-1:1;
 draw();
 if(padsOpen||inLibrary||browse||picked==316||picked==317||picked==319){if(picked)command(picked,d);return;}
 if(!drums){
  if(picked==800){focus=take.e[arg].s&15;selectNote(arg);refresh=1;}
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
int main(void){
 int a;unsigned frame=0;union REGS r;
 init();step=-1;
 if(!video()){bios(3,0,0,0);puts("Requires banked VESA 105h (1024 x 768 x 256). Use DOS Studio 1.8 for text mode.");return 1;}
 signal(SIGINT,cancel);mouseInit();palette();pit(0x34);connectSB();
 while(!quit&&!failed&&!interrupted){
  service();tickTake();pollMidi();mousePoll();
  if(kbhit()){
   a=getch();if(!a||a==224)a=getch()+256;else a=toupper(a);
   command(a,1);
  }
  if(refresh&&now()-frame>=25){refresh=0;frame=now();draw();}
 }
 allStop();if(reserved10)scPart10(0);if(dspReady)reset();pit(0x36);
 if(mouse){memset(&r,0,sizeof r);int386(51,&r,&r);}
 bios(3,0,0,0);if(failed)puts("Video bank error.");
 if(reserved10)printf("Check SC-55 Part 10, Map 1 and spare part %d manually.\n",spare+1);
 return failed;
}
#endif
