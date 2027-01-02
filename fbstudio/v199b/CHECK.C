/* Host regression test. Compile as C in a fresh temporary directory. */
#include <assert.h>
#define HOST_TEST
static unsigned tm,clicks,hits;
static int opl,held;
static unsigned now(void){return tm;}
static void release(void){}
static void click(int accent){(void)accent;assert(tm==500*clicks);clicks++;}
static int trigger,power;
static void voice(int i,int v){trigger=i;power=v;assert(i>=0&&i<8&&v>0&&v<=127);hits++;}
static int wire[4096],sent;static int tx(int b){wire[sent++]=b;return 1;}
#include "STUDIO.C"
int main(void){
 init();assert(valid(&k));
 action('F',1);k.swing=75;k.click=1;k.count=1;
 assert(ticks(0)==180&&ticks(1)==60);
 start(1);
 for(tm=0;tm<2000;tm++)service();
 assert(!hits&&clicks==4);
 service();assert(hits==1&&step==0);
 row=4;action('L',1);pad(36,101);
 assert(valid(&k)&&k.pat[0].hit[4][0]==101);
 for(tm++;tm<=40000;tm++)service();
 assert(step==0&&clicks==81&&running);stop();
 assert(saveProject("ONE.R19",0)&&!saveProject("ONE.R19",0)&&saveProject("ONE.MID",1)&&!saveProject("ONE.MID",1));
 k.bpm=0;assert(!valid(&k)&&loadProject("ONE.R19")&&k.bpm==120);
 k.click=0;k.bars=2;k.repeat[0]=2;song=1;start(0);
 for(;tm<46001;tm++)service();
 assert(current==1);
 service();assert(current==0);stop();
 /* Filename entry, conflict handling and reading exported notes. */
 drums=1;command('E',1);assert(naming==2);
 command('O',1);command('N',1);command('E',1);command(13,1);
 assert(naming&&strstr(problem,"exists"));command('X',1);command(13,1);
 assert(!naming);openMidi("X.MID","X.MID");assert(take.n>0);
 command('W',1);command('Y',1);command(13,1);assert(loadProject("Y.R19"));
 command(316,1);command('N',1);assert(!take.n);
 command(318,1);assert(running);command('R',1);assert(capture);
 focus=15;receiveByte(144);receiveByte(60);receiveByte(90);
 assert(wire[sent-3]==159);
 command(317,1);tm+=125;service();tickTake();command(316,1);
 focus=0;receiveByte(60);receiveByte(248);receiveByte(0);
 assert(wire[sent-3]==159&&running&&capture&&take.n==2);
 command('R',1);assert(!capture&&running);
 command('S',1);assert(!running);
 command('W',1);command(13,1);assert(!changed);
 assert(!readSong("TAKE001.MID",&work)&&work.n==2&&work.e[1].at==125);
 command(' ',1);tickTake();assert(playing);tm+=126;tickTake();assert(!playing);
 command(338,1);assert(take.n==4);command('U',1);assert(take.n==2);
 sent=0;command(319,1);assert(routeAsk&&!sent);command('R',1);
 assert(sent==11&&reserved10&&wire[8]==16&&wire[9]==30);
 command(317,1);command(316,1);assert(reserved10);
 command(319,1);command('Y',1);assert(!reserved10&&wire[19]==9&&wire[20]==37);
 /* Audition is temporary even with a full project. Check all lanes,
    all grooves, a cancelled preview and all 20 MIDI round trips. */
 {
  static Kit before;int a,b,i,j,n;char file[16];Pattern pat;
  init();slot=0;dirty=0;song=0;solo=-1;k.mute[1]=1;
  k.pat[0].steps=32;k.pat[0].hit[1][30]=77;before=k;
  command(320,1);assert(inLibrary&&libTarget==1&&!useTempo);
  command(' ',1);assert(running);command(336,1);assert(running);
  command(27,1);assert(!inLibrary&&!running&&!memcmp(&k,&before,sizeof k)&&!dirty);
  for(i=0;i<32;i++)k.pat[i].hit[3][0]=10;
  before=k;command(320,1);command(13,1);assert(inLibrary&&libTarget==-1);
  command(27,1);assert(!memcmp(&k,&before,sizeof k));
  init();slot=0;
  for(i=0;i<GROOVE_COUNT;i++){
   command(320,1);command(4000+i,1);assert(libTarget==i);
   if(!useTempo)command('T',1);
   command(13,1);assert(!inLibrary&&slot==i&&valid(&k));
   assert(k.bpm==library[i].bpm&&k.swing==library[i].swing);
   n=0;
   for(a=0;a<8;a++){
    const char *s=library[i].lane[a];assert(strlen(s)==19);
    for(b=0;b<19;b++)assert(b%5==4?s[b]==' ':strchr(".xXo",s[b])!=NULL);
    for(b=0;b<16;b++)if(k.pat[i].hit[a][b])n++;
   }
   for(j=0;j<i;j++)assert(memcmp(&k.pat[i],&k.pat[j],sizeof pat));
   sprintf(file,"G%02d.MID",i+1);
   assert(saveProject(file,1)&&!readSong(file,&work)&&n&&work.n==2*n);
   for(j=0;j<work.n;j++)assert((work.e[j].s&15)==9);
  }
  if(!access("GROOVES.R19",0)){
   assert(loadProject("GROOVES.R19"));
   for(i=0;i<GROOVE_COUNT;i++){
    unpackGroove(i,&pat);assert(!memcmp(&k.pat[i],&pat,sizeof pat));
   }
  }
 }
 /* Running-status input, alternate controller presets and project persistence. */
 {
  int i,expected[]={36,39,40,42,45,46,50,51};
  init();dirty=0;command(321,1);assert(padsOpen);
  receiveByte(0x99);
  for(i=0;i<8;i++){
   receiveByte(padDefault[i]);receiveByte(85+i);
   assert(lastPad==i&&trigger==i&&note[trigger]==expected[i]&&power==85+i);
  }
  command('L',1);receiveByte(0x90);receiveByte(55);receiveByte(90);assert(!training);
  receiveByte(0x99);receiveByte(65);receiveByte(50);
  receiveByte(65);receiveByte(0);receiveByte(65);receiveByte(75);
  assert(training==1);command(13,1);assert(padsOpen);
  command(27,1);assert(!dirty&&!memcmp(k.key,padDefault,8));
  command(321,1);command('L',1);receiveByte(0x99);
  for(i=0;i<8;i++){receiveByte(65+i);receiveByte(90);}
  command(13,1);assert(!padsOpen&&dirty&&valid(&k));
  assert(saveProject("PADS.R19",0));init();assert(loadProject("PADS.R19"));
  receiveByte(0x99);
  for(i=0;i<8;i++){
   receiveByte(65+i);receiveByte(91);
   assert(row==i&&note[trigger]==expected[i]&&power==91);
  }
  command(321,1);command('D',1);command(13,1);
  assert(!memcmp(k.key,padDefault,8)&&valid(&k));
 }
 {
  int i,j;
  sent=0;command(319,1);command('Y',1);assert(reserved10==SPLIT&&sent==110);
  send3(201,12,0);send3(185,32,0);assert(sent==110);
  command(319,1);command('Y',1);assert(!reserved10&&sent==198);
  for(i=0;i<16;i++){
   j=22+i*11;assert(wire[j]==240&&wire[j+2]==16&&wire[j+5]==65&&wire[j+6]==8);
   assert(wire[j+7]==note[i%8]&&wire[j+8]==i/8&&wire[j+10]==247);
   assert(!((73+note[i%8]+i/8+wire[j+9])&127));
  }
  assert(!strcmp(device(14),"SC-55")&&!strcmp(device(15),"SC-55"));
  init();allStop();take.n=0;focus=14;transport(1);
  inputEvent(153,38,95);inputEvent(144,65,85);tm+=40;inputEvent(128,65,0);finishTake();
  assert(take.n==4&&take.e[0].s==153&&take.e[0].a==39&&take.e[1].s==158);
  assert(take.e[2].s==137&&take.e[3].s==142);
 }
 /* Test CH10 relocation, kit selection and restoration on a shared DIN. */
 {
  int i;
  sent=0;take.n=1;take.e[0].s=159;
  command(319,1);command('G',1);
  assert(spare==14&&reserved10==GMFILE&&sent==33);
  assert(wire[6]==30&&wire[8]==16&&wire[18]==21&&wire[19]==1&&wire[30]==14);
  send3(201,8,0);send3(153,38,91);send3(137,38,0);send3(158,60,127);
  assert(sent==41&&wire[33]==206&&wire[34]==8&&wire[35]==158&&wire[36]==38&&wire[38]==142);
  assert(take.e[0].s==159);
  focus=spare;inputEvent(144,62,100);inputEvent(176,64,127);
  assert(!owner[0][62]&&!pedal[0]&&sent==41);
  take.n=2;take.e[0].at=0;take.e[0].s=153;take.e[0].a=36;take.e[0].b=100;
  take.e[1]=take.e[0];take.e[1].s=137;take.e[1].at=30;
  focus=0;transport(0);tickTake();assert(wire[41]==158&&wire[42]==36);
  tm+=31;tickTake();assert(!playing&&wire[44]==142&&wire[47]==190);
  assert(take.e[0].s==153&&take.e[1].s==137);
  sent=41;
  command(319,1);command('Y',1);
  assert(!reserved10&&spare==-1&&wire[49]==9&&wire[60]==14);
  sent=0;take.n=16;for(i=0;i<16;i++)take.e[i].s=144+i;
  command(319,1);command('G',1);assert(!sent&&!reserved10);
  take.e[2].s=153;command(319,1);command('G',1);
  assert(spare==2&&wire[6]==19);
  command(319,1);command('Y',1);assert(wire[50]==19&&wire[52]==2);
 }
 /* All channels initialised, fifteen sounding, one setup-only part. */
 {
  int i;Event e={0,0,0,0,0};
  init();allStop();take.n=0;sent=0;focus=0;
  for(i=0;i<15;i++){e.s=144+i;e.a=42;e.b=88;put(&take,e);}
  e.s=207;e.a=0;e.at=387;put(&take,e);
  e.s=191;e.a=99;e.b=1;e.at=1833;put(&take,e);
  assert(occupied(&take,0)==65535&&freeChannel()==15);
  command(319,1);command('G',1);assert(spare==15&&sent==33);
  sent=0;transport(0);tickTake();assert(playing&&sent==45&&wire[27]==159);
  tm+=1834;tickTake();assert(!playing&&sent==45+15*6);
  assert(take.e[15].s==207&&take.e[16].s==191);
  command(319,1);command('Y',1);
  take.e[16].at=2001;assert(freeChannel()==-1);
  take.e[16].at=1833;take.e[16].a=64;assert(freeChannel()==-1);
  take.e[16].a=99;take.e[1].s=144;assert(freeChannel()==1);
  take.e[1].s=145;e.s=159;e.at=220000;e.b=99;put(&take,e);
  assert(freeChannel()==-1);
 }
 puts("OK");
 return 0;
}
