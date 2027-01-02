/* SC-55 device 17. Both devices hear the DIN stream. Suppress just the
   eight RD-6 keys at the receiver, leaving the rest of Map 1 playable.
   State records requests only. No return cable or ACK is assumed. */
enum { NORMAL, EXCLUSIVE, SPLIT, GMFILE };
static int reserved10,routeAsk,spare=-1,routeFailed;
static int routeLocked(void){return reserved10!=0;}
/* Many GM sequences initialise all sixteen parts before the first bar.
   Prefer an empty channel. As a fallback, allow only early patch and
   mix setup. A note anywhere (even at the end) disqualifies a channel.
   Original events stay in the song. send3 drops the borrowed channel's
   setup BEFORE remapping Part 10, so it cannot overwrite the drum kit. */
static int setupOnlyEvent(const Event *e){
 if(e->at>2000)return 0;
 if((e->s&240)==192)return 1;
 if((e->s&240)!=176)return 0;
 switch(e->a){
 case 0:case 32:case 7:case 10:case 11:case 91:case 93:
 case 6:case 38:case 98:case 99:case 100:case 101:return 1;
 }
 return 0;
}
static int occupied(const Song *data,int allowSetup){
 int i,mask=0;
 for(i=0;i<data->n;i++){
  const Event *e=&data->e[i];
  if(!allowSetup||!setupOnlyEvent(e))mask|=1<<(e->s&15);
 }
 return mask;
}
static int freeChannel(void){
 int i,pass,mask;
 for(pass=0;pass<2;pass++){
  mask=occupied(&take,pass)|(1<<9);
  for(i=15;i>=0;i--)if(!(mask&(1<<i)))return i;
 }
 return -1;
}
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
 if(mode)reserved10=mode;
 routeFailed=1;
 if(reserved10==GMFILE){
  int block=0x10+(spare<9?spare+1:spare);
  if(mode){
   /* Stop the melodic part from doubling the redirected drums. */
   if(!scWrite(64,block,2,16)||!scWrite(64,16,21,1)||
      !scWrite(64,16,2,spare))return 0;
  }else{
   if(!scWrite(64,16,2,9)||!scWrite(64,block,2,spare))return 0;
   spare=-1;
  }
 }else if(reserved10==SPLIT){
  if(mode&&(!scWrite(64,16,21,1)||!scWrite(64,16,2,9)))return 0;
  for(i=0;i<8;i++)if(!scWrite(0x41,8,note[i],mode?0:1))return 0;
 }else if(!scWrite(0x40,0x10,2,mode?16:9))return 0;
 reserved10=mode;routeFailed=0;
 return 1;
}
static void routeKey(int a){
 int mode=reserved10?NORMAL:a=='G'?GMFILE:a=='R'?EXCLUSIVE:SPLIT;
 routeAsk=0;
 if(a!='Y'&&(reserved10||(a!='R'&&a!='G'))){say("SC-55 unchanged");return;}
 if(mode==GMFILE){
  spare=freeChannel();
  if(spare<0){say("No free channel. Mute RD-6 audio for SC-55 only or use F5 Y split.");return;}
 }
 if(!scPart10(mode)){say("Send failed. Check SC-55 part channels and Map 1. F5 retries restore.");return;}
 if(mode==GMFILE){
  sprintf(status,"SC-55 drums via CH %02d. RD-6 pads and patterns stay on CH 10.",spare+1);
  return;
 }
 say(mode==SPLIT?"Split sent. RD-6 on eight keys, SC-55 on remaining percussion.":
     mode?"Sent Part 10 OFF. F5 to restore.":"Sent SC-55 drum defaults.");
}
static const char *device(int c){
 if(reserved10==GMFILE)return c==spare?"RSVD":"SC-55";
 return c+1!=k.channel?"SC-55":reserved10==SPLIT?"Split":reserved10?"RD-6":"Both";
}
