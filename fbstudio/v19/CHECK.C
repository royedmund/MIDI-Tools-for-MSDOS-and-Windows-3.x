/* Host regression test. Compile as C in a fresh temporary directory. */
#include <assert.h>
#define HOST_TEST
static unsigned tm,clicks,hits;
static int opl,held;
static unsigned now(void){return tm;}
static void release(void){}
static void click(int accent){(void)accent;assert(tm==500*clicks);clicks++;}
static void voice(int i,int v){assert(i>=0&&i<8&&v>0&&v<=127);hits++;}
#include "DRUM19.C"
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
 assert(save(1,0)&&!save(1,0)&&save(1,1)&&!save(1,1));
 k.bpm=0;assert(!valid(&k)&&load(1)&&k.bpm==120);
 k.click=0;k.bars=2;k.repeat[0]=2;song=1;start(0);
 for(;tm<46001;tm++)service();
 assert(current==1);
 service();assert(current==0);stop();
 puts("OK");
 return 0;
}
