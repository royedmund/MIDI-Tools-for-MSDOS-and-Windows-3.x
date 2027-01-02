/* SH-01 MIDI Implementation v1.01, Temporary Patch only.
   Keep the wire layout. Block numbers are the third address byte.
   Reading builds a separate snapshot so that bad cables, timeouts or
   foreign SysEx cannot partially replace a working edit. */
typedef struct { U8 block[29][66]; } Patch;
static Patch editPatch,receivedPatch;
static int page,tone,filterMode,envStage,lane,cell=1,fieldArp,gridFocus;
static int device=17,reading,loaded,drag=-1,askRead,localEdit;
static unsigned readStart,seen;
static U8 packet[100];
static int countRx;
static int maximum[]={8,9,11,67,100,127,32};
static int minimum[]={0,0,0,61,0,0,1};
static int pairValue(U8 *p){return p[0]*16+p[1];}
static void pairSet(U8 *p,int n){p[0]=n>>4;p[1]=n&15;}
static U8 *adsr(void){return editPatch.block[1+tone]+(filterMode?16:23);}
static U8 *arp(void){return editPatch.block[12];}
static U8 *point(int r,int s){return editPatch.block[13+r]+2*s;}
static void patchDefaults(void){
 int i;
 static U8 amp[]={8,32,96,40},filter[]={16,48,80,32};
 static U8 initial[]={5,3,2,64,50,0,1,0};
 memset(&editPatch,0,sizeof editPatch);
 for(i=1;i<=3;i++){
  memcpy(editPatch.block[i]+16,filter,4);
  memcpy(editPatch.block[i]+23,amp,4);
 }
 memcpy(arp(),initial,8);
 for(i=0;i<16;i++)pairSet(point(i,0),60+i);
}
/* No system or user bank addresses. One packet per explicit command. */
static int patchMessage(int cmd,int block,int offset,U8 *data,int len){
 U8 header[]={240,65,0,0,0,65,0,16,0,0,0};
 int i,sum=16+block+offset;
 if(!online||block<0||block>28||offset<0||len<1||offset+len>66)return 0;
 header[2]=device-1;header[6]=cmd;header[9]=block;header[10]=offset;
 for(i=0;i<len;i++)if(data[i]>127)return 0;
 for(i=0;i<11;i++)if(!tx(header[i]))return 0;
 for(i=0;i<len;i++){sum+=data[i];if(!tx(data[i]))return 0;}
 return tx((-sum)&127)&&tx(247);
}
#ifndef HOST_TEST
static void draw(void);
#endif
static void readPatch(void){
 static U8 size[]={0,0,28,66};
 countRx=seen=0;
 say("Reading temporary patch... Esc cancels");
#ifndef HOST_TEST
 draw(); /* Finish the VGA transfer before requesting incoming bytes. */
#endif
 if(!patchMessage(17,0,0,size,4)){say("Read request failed. Check MIDI OUT.");return;}
 readStart=now();reading=1;
}
static int correctBlock(int b,U8 *p,int n){
 int i;
 if(b==0)return n==61&&p[16]<=1;
 if(b<=3)return n==62;
 if(b==12){
  if(n!=8||p[6]>15||p[7]>15||pairValue(p+6)<1||pairValue(p+6)>32)return 0;
  for(i=0;i<6;i++)if(p[i]<minimum[i]||p[i]>maximum[i])return 0;
  return 1;
 }
 if(b<13||b>28||n!=66)return 0;
 for(i=0;i<66;i+=2)if(p[i]>8||p[i+1]>15||pairValue(p+i)>128)return 0;
 return 1;
}
static void patchByte(int v){
 int i,b,n,sum=0;
 if(v>=248)return;
 if(v==240){countRx=1;return;}
 if(!countRx)return;
 if(v!=247){
  if(v>=128||countRx>=100)countRx=0;
  else packet[countRx++]=v;
  return;
 }
 i=countRx;countRx=0;
 if(i<13||packet[1]!=65||packet[2]!=device-1||packet[3]||packet[4]||
    packet[5]!=65||packet[6]!=18||packet[7]!=16||packet[8]||packet[10])return;
 b=packet[9];
 n=i-12;
 if(!correctBlock(b,packet+11,n))return;
 while(i>7)sum+=packet[--i];
 if(sum&127)return;
 /* The checksum is after the payload. Copy only the declared block. */
 memcpy(receivedPatch.block[b],packet+11,n);
 seen|=1u<<b;
 /* Required blocks 0..3 and 12..28. Ignore unrelated effects. */
 if(seen==0x1ffff00fu){
  editPatch=receivedPatch;reading=localEdit=0;loaded=device;
  say("Patch received. Changes are local until you press Send.");
 }
}
static void patchSend(void){
 int ok;
 if(page==1)ok=patchMessage(18,1+tone,filterMode?16:23,adsr(),4);
 else if(gridFocus)ok=patchMessage(18,13+lane,0,point(lane,0),66);
 else if(fieldArp==7)ok=patchMessage(18,0,16,editPatch.block[0]+16,1);
 else ok=patchMessage(18,12,0,arp(),8);
 say(ok?"Sent to temporary patch. Play the GAIA to check. No acknowledgement.":"Send failed. Check MIDI OUT and Sound Blaster.");
}
static void patchKey(int a,int d){
 int v,delta=d;
 U8 *p;
 refresh=1;
 if(reading){if(a==27){reading=0;say("Read cancelled");}return;}
 if(askRead){askRead=0;if(a=='Y')readPatch();else say("Kept local settings");return;}
 if(a==27||a==316||a==317){
  if(a!=27)drums=a==317;
  page=0;drag=-1;say("Patch workspace retained until exit. G reads the current sound.");return;
 }
 if(a==315||a==324){page=a==315?1:2;drag=-1;say("G reads the GAIA. Enter sends the indicated section only.");return;}
 if(a=='G'){if(localEdit)askRead=1;else readPatch();return;}
 if(a=='['||a==']'||a==6100){
  device=limit(device+(a=='['?-1:a==']'?1:d),17,32);
  loaded=0;say("Device ID changed. Read the patch before sending.");return;
 }
 if(a==13){patchSend();return;}
 if(a=='-'||a=='_'||a==331)delta=-1;
 if(a==329||a==337)delta=a==329?10:-10;
 if(page==1){
  if(a>='1'&&a<='3'){tone=a-'1';return;}
  if(a=='A'||a=='F'){filterMode=a=='F';return;}
  if(a==9||a==328||a==336){envStage=(envStage+(a==328?3:1))%4;return;}
  if(a>=6200&&a<6204)envStage=a-6200;
  else if(a!=45&&a!=43&&a!=61&&a!=95){
   if(a!=331&&a!=333&&a!=329&&a!=337)return;
  }
  adsr()[envStage]=limit(adsr()[envStage]+delta,0,127);
 }else{
  if(a==9){gridFocus=!gridFocus;return;}
  if(a>=6300&&a<6308){fieldArp=a-6300;gridFocus=0;}
  else if(a>=6400&&a<6928){
   gridFocus=1;lane=(a-6400)/33;cell=(a-6400)%33;
   if(!cell)return;
   a=d<0?339:' ';
  }else if(a==328||a==336){
   if(gridFocus)lane=limit(lane+(a==328?-1:1),0,15);
   else fieldArp=(fieldArp+(a==328?7:1))%8;
   return;
  }else if(gridFocus&&(a==331||a==333)){cell=limit(cell+(a==331?-1:1),0,32);return;}
  else if(a!='+'&&a!='='&&a!='-'&&a!='_'&&a!=329&&a!=337&&a!=331&&a!=333&&
         !(gridFocus&&cell&&(a==' '||a==339)))return;
  if(gridFocus){
   p=point(lane,cell);v=pairValue(p);
   pairSet(p,a==339?0:a==' '?(v?0:100):limit(v+delta,0,128));
  }else if(fieldArp==7)editPatch.block[0][16]^=1;
  else{
   p=arp()+fieldArp;
   v=limit((fieldArp==6?pairValue(p):*p)+delta,minimum[fieldArp],maximum[fieldArp]);
   if(fieldArp==6)pairSet(p,v);else *p=v;
  }
 }
 localEdit=1;say("Local change. Enter sends only the section named on the button.");
}
