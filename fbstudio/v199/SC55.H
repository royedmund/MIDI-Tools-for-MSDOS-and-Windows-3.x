/* SC-55 device 17. Both devices hear the DIN stream. Suppress just the
   eight RD-6 keys at the receiver, leaving the rest of Map 1 playable.
   State records requests only. No return cable or ACK is assumed. */
enum { NORMAL, EXCLUSIVE, SPLIT };
static int reserved10,routeAsk;
static int routeLocked(void){return reserved10!=0;}
static int scWrite(int page,int block,int key,int value){
 U8 packet[]={0xf0,0x41,0x10,0x42,0x12,0,0,0,0,0,0xf7};
 int i;
 packet[5]=page;packet[6]=block;packet[7]=key;packet[8]=value;
 packet[9]=(256-page-block-key-value)&127;
 for(i=0;i<11;i++)if(!tx(packet[i]))return 0;
#ifndef HOST_TEST
 { MS t=now();while(now()-t<45){} }
#endif
 return 1;
}
static int scPart10(int mode){
 int i;
 /* Keep restoration pending even on partial transmission. */
 if(mode)reserved10=mode;
 if(reserved10==SPLIT){
  for(i=0;i<8;i++)if(!scWrite(0x41,8,note[i],mode?0:1))return 0;
 }else if(!scWrite(0x40,0x10,2,mode?16:9))return 0;
 reserved10=mode;
 return 1;
}
static void routeKey(int a){
 int mode=reserved10?NORMAL:a=='R'?EXCLUSIVE:SPLIT;
 routeAsk=0;
 if(a!='Y'&&(reserved10||a!='R')){say("SC-55 unchanged");return;}
 if(!scPart10(mode)){say("Send failed. Check SC-55 Part 10 and Map 1. F5 retries restore.");return;}
 say(mode==SPLIT?"Split sent. RD-6 on eight keys, SC-55 on remaining percussion.":
     mode?"Sent Part 10 OFF. F5 to restore.":"Sent SC-55 drum defaults.");
}
static const char *device(int c){
 return c+1!=k.channel?"SC-55":reserved10==SPLIT?"Split":reserved10?"RD-6":"Both";
}
