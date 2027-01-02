/* Host regression test. Compile as C in a fresh temporary directory. */
#include <assert.h>
#define HOST_TEST
static unsigned tm,clicks,hits;
static int opl,held;
static unsigned now(void){return tm;}
static void release(void){}
static void click(int accent){(void)accent;assert(tm==500*clicks);clicks++;}
static void voice(int i,int v){assert(i>=0&&i<8&&v>0&&v<=127);hits++;}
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
 sent=0;command(319,1);assert(routeAsk&&!sent);command('Y',1);
 assert(sent==11&&reserved10&&wire[8]==16&&wire[9]==30);
 command(317,1);command(316,1);assert(reserved10);
 command(319,1);command('Y',1);assert(!reserved10&&wire[19]==9&&wire[20]==37);
 puts("OK");
 return 0;
}
