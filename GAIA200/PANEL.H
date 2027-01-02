/* Graph coordinates represent slider values, not calibrated seconds.
   A, D and R control segment width. The sustain node moves vertically. */
static void nodes(int *x,int *y){
 U8 *p=adsr();
 x[0]=68+p[0]*9/5;x[1]=x[0]+40+p[1]*9/5;x[2]=x[1]+160;x[3]=x[2]+40+p[3]*9/5;
 y[0]=170;y[1]=y[2]=424-2*p[2];y[3]=424;
}
static void moveNode(void){
 int x[4],y[4],v;
 nodes(x,y);
 v=drag==2?424-my:mx-(drag?x[drag-1]+40:68);
 adsr()[drag]=limit(drag==2?(v+1)/2:(v*5+4)/9,0,127);localEdit=refresh=1;
}
static void envelopePanel(void){
 static char *labels[]={"Attack","Decay","Sustain","Release"};
 int x[4],y[4],i,j,h,prior,l=28,b=424,c;
 nodes(x,y);
 for(i=0;i<3;i++)button(16+i*124,60,118,'1'+i,tone==i,"%d Tone %d",i+1,i+1);
 button(418,60,155,'A',!filterMode,"A Amplifier");button(580,60,155,'F',filterMode,"F Filter");
 text(17,117,4,"TONE %d  /  %s ENVELOPE",tone+1,filterMode?"FILTER":"AMP");
 text(593,117,3,"Relative time     /     Sustain is a level");
 box(16,150,992,308,0);
 for(i=0;i<4;i++){
  c=i==envStage?9:5;
  prior=b;
  for(j=l;j<x[i];j++){
   h=b+(y[i]-b)*(j-l)/(x[i]-l);
   box(j,h,1,425-h,i==envStage?7:2);
   box(j,h<prior?h:prior,1,3+abs(h-prior),c);prior=h;
  }
  l=x[i];b=y[i];
 }
 for(i=0;i<4;i++){
  c=i==envStage?9:5;
  box(x[i]-8,y[i]-8,17,17,c);box(x[i]-4,y[i]-4,9,9,0);
  text(x[i]-4,y[i]+12,c,"%.1s",labels[i]);
  if(inside(x[i]-15,y[i]-15,31,31))picked=7000+i;
  l=16+i*250;
  button(l,492,242,6200+i,envStage==i,"%s    %03d",labels[i],adsr()[i]);
  box(l,534,242,12,0);box(l,534,adsr()[i]*242/127,12,c);
 }
 text(17,586,4,"Drag A, D or R horizontally. Drag S vertically. Click a value to increase or right-click to decrease.");
 text(17,616,3,"Tab selects a stage     Left / Right fine adjustment     PgUp / PgDn change by 10");
}
static void arpPanel(void){
 static char *names[]={"Grid","Duration","Motif","Octaves","Accent","Velocity","End step","Switch"};
 static char *grids[]={"1/4","1/8","1/8 L","1/8 H","1/8 T","1/16","1/16 L","1/16 H","1/16 T"};
 static char *dur[]={"30%","40%","50%","60%","70%","80%","90%","100%","120%","Full"};
 static char *motif[]={"Up/L","Up/L&H","Up","Down/L","Down/L&H","Down","Up+Down/L","Up+Down/L&H","Up+Down","Random/L","Random","Phrase"};
 int i,j,x,y,v,last=pairValue(arp()+6);
 char label[24];
 for(i=0;i<8;i++){
  v=arp()[i];
  if(i==0)strcpy(label,grids[v]);
  else if(i==1)strcpy(label,dur[v]);
  else if(i==2)strcpy(label,motif[v]);
  else if(i==3)sprintf(label,"%+d",v-64);
  else if(i==5&&!v)strcpy(label,"Real");
  else if(i==7)strcpy(label,editPatch.block[0][16]?"ON":"OFF");
  else sprintf(label,"%d",i==6?last:v);
  button(16+i%4*249,53+i/4*38,242,6300+i,!gridFocus&&fieldArp==i,"%-10s %s",names[i],label);
 }
 text(18,152,5,"LANE   ORIGINAL NOTE");
 for(j=1;j<=32;j++)text(189+j*24,152,j>last?3:(j-1)%4?4:5,"%02d",j);
 for(i=0;i<16;i++){
  y=177+25*i;
  v=pairValue(point(i,0));
  box(16,y,184,22,gridFocus&&lane==i?5:2);
  text(25,y+3,gridFocus&&lane==i?0:4,"%02d      %03d",i+1,v);
  if(inside(16,y,184,22))picked=6400+i*33;
  for(j=1;j<=32;j++){
   x=186+j*24;v=pairValue(point(i,j));
   box(x,y,22,22,gridFocus&&lane==i&&cell==j?9:j>last?0:(j-1)%4?2:7);
   if(v)box(x+4,y+18-v*14/128,14,2+v*14/128,v==128?8:j>last?3:5);
   if(inside(x,y,22,22))picked=6400+i*33+j;
  }
 }
 text(16,596,9,"Lane %02d   %s %02d   Value %03d",lane+1,cell?"Step":"Note",cell,pairValue(point(lane,cell)));
 text(420,596,4,"Tab controls/grid   Arrows move   +/- edit   PgUp/Dn 10");
 text(16,624,3,"Space toggles a step. Del clears. Edit note in first column. Red = raw 128. Grey = after end step.");
}
static void patchPanel(void){
 const char *section=page==1?"ADSR":gridFocus?"lane":fieldArp==7?"switch":"settings";
 box(0,0,1024,42,0);text(16,13,5,"GAIA 2.00");
 button(122,5,145,315,page==1,"F1 Envelope");button(273,5,160,324,page==2,"F10 Arpeggio");
 button(454,5,156,6100,0,"[ ID %d ]",device);
 text(635,13,online?6:8,"%s",online?"SB MIDI":"OFFLINE");
 text(743,13,loaded?5:9,loaded?"Patch read / local copy":"Local buffer / unverified");
 if(page==1)envelopePanel();else arpPanel();
 button(16,667,205,'G',0,"G Read patch");button(231,667,260,13,1,"Enter Send %s",section);
 button(508,667,58,337,0,"-10");button(572,667,58,45,0,"-1");
 button(636,667,58,43,0,"+1");button(700,667,58,329,0,"+10");
 button(798,667,210,27,0,"Esc Back");
 text(16,712,3,"Temporary patch only    /    Local edits last until exit    /    Play the keyboard with Local ON");
 if(askRead){
  picked=0;box(172,304,680,144,0);box(172,304,680,4,9);
  text(198,335,4,"Replace both editors with a fresh copy from the GAIA?");
  button(198,383,190,'Y',0,"Y Read patch");button(411,383,190,27,1,"Esc Keep edits");
 }
}
