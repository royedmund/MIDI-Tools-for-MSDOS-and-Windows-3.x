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
#include "../GAIA200/ROWS.C"
/* Simulate the SH-01 response in wire order, including realtime traffic. */
static void reply(int b,int len,int bad){
 int i,sum=16+b;
 int head[]={240,65,16,0,0,65,18,16,0,b,0};
 for(i=0;i<11;i++)receiveByte(head[i]);
 for(i=0;i<len;i++){
  int value=editPatch.block[b][i];sum+=value;
  receiveByte(248);receiveByte(value);
 }
 receiveByte((bad-sum)&127);receiveByte(247);
}
static void checkPatch(void){
 int i,total;
 static int request[]={240,65,16,0,0,65,17,16,0,0,0,0,0,28,66,18,247};
 patchDefaults();sent=0;
 command(315,1);assert(page==1&&!sent);
 command('G',1);assert(reading&&sent==17&&!memcmp(request,wire,sizeof request));
 reply(0,61,0);
 for(i=1;i<4;i++)reply(i,62,0);
 reply(12,8,0);
 for(i=13;i<28;i++)reply(i,66,0);
 reply(28,66,1);assert(reading&&!loaded);
 editPatch.block[1][23]=11;
 reply(28,66,0);assert(!reading&&loaded==17&&adsr()[0]==8);
 command('3',1);command('F',1);command('+',1);
 assert(adsr()[0]==17&&sent==17);
 sent=0;command(13,1);
 assert(sent==17&&wire[6]==18&&wire[7]==16&&wire[9]==3&&wire[10]==16&&wire[11]==17);
 for(i=7,total=0;i<sent-1;i++)total+=wire[i];
 assert(!(total&127)&&wire[sent-1]==247);
 command(324,1);sent=0;command(6306,1);
 command(13,1);assert(sent==21&&wire[9]==12&&wire[17]==1&&wire[18]==1);
 sent=0;command(6307,1);command(13,1);
 assert(sent==14&&wire[9]==0&&wire[10]==16&&wire[11]==1);
 sent=0;command(6927,1);command(13,1);
 assert(sent==79&&wire[9]==28&&wire[75]==6&&wire[76]==4);
 command('G',1);assert(askRead);command('Y',1);reply(0,61,0);
 command(27,1);assert(!reading&&pairValue(point(15,32))==100);
 command(27,1);assert(!page);
 puts("Patch request, read integrity, ADSR, arp settings, switch and lane passed.");
}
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
 checkPatch();return 0;
}
