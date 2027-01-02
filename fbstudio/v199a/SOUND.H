/* PIT 0 mode 2 at standard BIOS frequency. Read the counter and tick
   together. No IRQ hooks. Account for the BIOS midnight reset. */
static unsigned long now(void){
 static unsigned prev,ms,frac;
 volatile unsigned *biosclock=(volatile unsigned*)0x46c;
 unsigned a,b,t,dt;
 do{
  a=*biosclock;outp(0x43,0);b=inp(0x40);b|=inp(0x40)<<8;
 }while(a!=*biosclock);
 t=(a<<16)+((0-b)&65535);dt=t-prev;prev=t;
 if(dt<1193182){frac+=dt*1000;ms+=frac/1193182;frac%=1193182;}
 return ms;
}
static int base,online,dspReady,opl,held;
static void pit(int ctrl){outp(0x43,ctrl);outp(0x40,0);outp(0x40,0);}
static void fm(int reg,int val){
 int i;outp(0x388,reg);for(i=0;i<6;i++)inp(0x388);
 outp(0x389,val);for(i=0;i<36;i++)inp(0x388);
}
static void off(void){if(opl)fm(0xb0,0);opl=0;}
static void click(int accent){
 if(!dspReady)return;
 off();opl=1;fm(0x20,1);fm(0x23,1);fm(0x40,k.tone==0?63:k.tone==1?30:20);
 fm(0x43,63-k.level);fm(0x60,240);fm(0x63,240);fm(0x80,255);fm(0x83,255);
 fm(0xc0,0);fm(0xa0,88+k.tone*48);fm(0xb0,accent?58:54);
}
static int reset(void){
 int i;unsigned start;
 outp(base+6,1);for(i=0;i<64;i++)inp(base+6);
 outp(base+6,0);start=now();
 do{if(inp(base+14)&128)return inp(base+10)==170;}while(now()-start<100);
 return 0;
}
static int tx(int v){
 unsigned t;
 if(!online)return 0;
 t=now();while(inp(base+12)&128)if(now()-t>50){
  online=0;strcpy(status,"DSP timeout - check MIDI. Reset receiver if notes hang.");return 0;
 }
 outp(base+12,v);return 1;
}
static void connectSB(void){
 char *s=getenv("BLASTER");unsigned t;int n=0;
 if(!s)return;
 while(*s&&*s!='A'&&*s!='a')s++;
 if(!*s)return;
 base=strtol(s+1,NULL,16);
 if(base<0x210||base>0x280||(base&15)){base=0;return;}
 if(!reset())return;
 dspReady=1;online=1;if(!tx(225))return;t=now();
 while(n<2&&now()-t<100)if(inp(base+14)&128){
  int v=inp(base+10);if(!n&&v<2)break;n++;
 }
 if(n!=2)online=0;else tx(0x34);
}
static void voice(int i,int v){
 if(!tx((v?143:127)+k.channel)||!tx(note[i])||!tx(v))return;
 if(v)held|=1<<i;else held&=~(1<<i);
}
static void release(void){
 int i;off();for(i=0;i<8;i++)if(held&(1<<i))voice(i,0);
 held=0;
}
