/* Host-only regression test. Run in a fresh temporary folder. */
#include <assert.h>
#define HOST_TEST
static unsigned clockMs;
static int held,opl,online=1;
static int wire[256],sent;
static unsigned now(void){return clockMs;}
static void release(void){}
static void click(int accent){(void)accent;}
static void voice(int row,int velocity){(void)row;(void)velocity;}
static int tx(int b){assert(sent<256);wire[sent++]=b;return 1;}
#include "../GAIA199K/ROWS.C"
int main(void){
 int i;
 init();step=-1;
 assert(valid(&k)&&k.channel==10);
 for(i=0;i<8;i++)assert(k.key[k.pad[i]]==note[i]);
 command(319,1);assert(routeAsk&&!sent);command(27,1);assert(!sent);
 command(319,1);command('Y',1);
 assert(sent==6&&wire[0]==240&&wire[1]==126&&wire[3]==9&&wire[5]==247);
 chooseRow(2);command('R',1);assert(capture);
 inputEvent(144,60,88);clockMs+=110;inputEvent(128,60,0);command('S',1);
 assert(take.n==2&&take.e[0].s==146&&take.e[1].s==130);
 command('I',1);command('R',1);inputEvent(153,36,93);
 clockMs+=55;inputEvent(137,36,0);command('S',1);
 assert(take.n==4&&take.e[1].s==153);
 assert(saveSong("CHECK.MID",&take)&&!saveSong("CHECK.MID",&take));
 assert(!readSong("CHECK.MID",&work)&&work.n==4);
 command('U',1);assert(take.n==2);
 puts("GAIA recording, channel mapping, GM, file and undo checks passed.");
 return 0;
}
