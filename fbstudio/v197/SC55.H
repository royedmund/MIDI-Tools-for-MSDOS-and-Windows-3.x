/* GS DT1 for a stock SC-55, device number 17. Part 10 uses block
   zero. A single shared DIN lead cannot discover custom assignments.
   Only opt in if part 10 normally receives channel 10. */
static int reserved10,routeAsk;
static int scPart10(int reserve){
 U8 packet[]={0xf0,0x41,0x10,0x42,0x12,0x40,0x10,2,0,0,0xf7};
 int i;
 packet[8]=reserve?16:9;
 packet[9]=(128-0x40-0x10-2-packet[8])&127;
 for(i=0;i<11;i++)if(!tx(packet[i]))return 0;
 reserved10=reserve;
 return 1;
}
static void routeKey(int a){
 routeAsk=0;
 if(a!='Y'){say("SC-55 unchanged");return;}
 if(!scPart10(!reserved10)){say("Send failed. Check MIDI and SC-55 Part 10.");return;}
 say(reserved10?"Sent Part 10 OFF. F5 to restore channel 10.":"Sent SC-55 Part 10 receive channel 10.");
}
