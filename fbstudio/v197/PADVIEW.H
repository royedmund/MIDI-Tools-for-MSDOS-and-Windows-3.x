/* The suggested layout numbers the bottom row first. A different
   physical order works too, provided pads are learned in that order. */
static void drawPads(void){
 int p,i,x,y,hot;
 text(337,13,5,"F7   /   AXIOM 25");
 text(16,69,5,"AXIOM 25    /    EIGHT PADS");
 text(376,69,4,"RD-6 + RD-8   /   SHARED VOICES");
 button(750,61,125,'I',0,"I Input %02d",padChannel);
 text(901,69,4,"Output %02d",k.channel);
 box(16,113,992,51,10);
 if(training>=0)text(36,130,9,"LEARN   %d / 8     Strike pad %d for %s",training+1,training+1,name[training]);
 else text(36,130,5,"TEST    Strike an Axiom pad, click a tile or press 1-8 to audition.");
 for(p=0;p<8;p++){
  x=16+(p%4)*250;y=p<4?374:186;i=rowForPad(p);
  if(i<0)continue;
  hot=inside(x,y,241,175);
  box(x,y,241,175,hot?7:2);
  box(x,y,241,5,training==p?9:lastPad==p?5:3);
  text(x+17,y+23,training==p?9:5,"PAD  %02d",p+1);
  if(training==p)text(x+147,y+23,9,"STRIKE");
  else if(lastPad==p)text(x+145,y+23,4,"VEL %03d",lastVelocity);
  text(x+17,y+65,4,"%s",name[i]);
  if(training>=0&&p>=training)text(x+17,y+113,3,"IN  ---");
  else text(x+17,y+113,4,"IN  %03d",trial[p]);
  text(x+136,y+113,5,"OUT %03d",note[i]);
  if(lastPad==p)box(x+17,y+150,lastVelocity*207/127,7,5);
  if(hot)picked='1'+p;
 }
 text(16,578,4,"L learns pads 1-4 along the bottom, then 5-8 along the top. Use eight different MIDI notes.");
 text(16,612,3,"Keep the keys on a separate channel. Enter applies this map. W in the drum editor saves it with the project.");
 button(16,669,240,'L',training>=0,"L Learn all eight");
 button(265,669,240,'D',0,"D Studio defaults");
 button(514,669,240,13,training<0,"Enter Apply");
 button(763,669,245,27,0,"Esc Cancel");
}
