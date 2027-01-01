/* Windows 3.1, 16-bit Microsoft Visual C++ 1.52c. One instance.
   Window callbacks keep MIDI processing out of interrupt context. */
#include <windows.h>
#include <mmsystem.h>
#include <string.h>
static HMIDIIN inPort;
static HMIDIOUT outPort;
static HWND dlg;
static MIDIHDR header;
static BYTE packet[8]={0xF0,0x43,0x75,0,0x18,1,15,0xF7};
static int stage,prepared,testing,vol=102,age;
static unsigned long events;
static int knob=-1, pending=-1;
static char *voices[]={"17  NewEP2","18  NewEP3","19  NewEP4","20  NewEP5",
 "21  EPiano1","22  EPiano2","23  EPiano3","24  EPiano4","25  EPiano5",
 "26  HighTin","27  HardTin","28  PercPf","29  WoodPf","30  EPStrng","31  EPBrass"};

#define status(s) SetDlgItemText(dlg,112,(s))
#define selectIndex(id) ((int)SendDlgItemMessage(dlg,id,CB_GETCURSEL,0,0L))

static void buttons(void)
{
 int i;
 EnableWindow(GetDlgItem(dlg,114),outPort && !stage);
 for(i=101;i<=103;i++) EnableWindow(GetDlgItem(dlg,i),!outPort);
 for(i=104;i<=111;i++) EnableWindow(GetDlgItem(dlg,i),outPort && (i==104 || i==111 || !stage));
}

static void send(int s,int a,int b)
{
 if(outPort && midiOutShortMsg(outPort,MAKELONG((s | (a << 8)),b)))
   status("MIDI output error. Check ports and reconnect.");
}

static void panic(void)
{
 pending=-1;
 KillTimer(dlg,3);
 testing=0;
 KillTimer(dlg,2);
 send(0xBF,64,0);
 send(0xBF,123,0);
 send(0xEF,0,64);
}

static int releasePacket(void)
{
 if(prepared && midiOutUnprepareHeader(outPort,&header,sizeof(header))) return 0;
 prepared=0;
 return 1;
}

static int disconnect(void)
{
 if(inPort){
   midiInStop(inPort);
   midiInReset(inPort);
   if(midiInClose(inPort)){status("Input busy. Retry Disconnect.");return 0;}
   inPort=0;
 }
 if(outPort){
   panic();
   midiOutReset(outPort);
   if(!releasePacket() || midiOutClose(outPort)){
     status("Output busy. Retry Disconnect.");return 0;
   }
   outPort=0;
 }
 KillTimer(dlg,1);
 stage=0;
 buttons();
 status("Disconnected.");
 return 1;
}

static void setup(void)
{
 panic();
 stage=1;
 age=0;
 buttons();
 status("Sending FB-01 setup. Release keys.");
 if(!SetTimer(dlg,1,250,NULL)){
   disconnect();
   status("No setup timer available.");
 }
}

/* Send one short SysEx block per tick. Reuse only after driver completion. */
static void tick(void)
{
 if(!stage || !outPort)return;
 if(prepared && !(header.dwFlags & MHDR_DONE)){
    if(++age<12)return;
    goto bad;
 }
 if(!releasePacket())goto bad;
 age=0;
 if(stage==4){
   KillTimer(dlg,1);
   stage=0;
   buttons();
   status("Ready. Play the keyboard.");
   send(0xBF,10,64);
   send(0xBF,7,vol);
   return;
 }
 packet[5]=(BYTE)(stage==1?1:stage+2);
 packet[6]=(BYTE)(stage==1?15:stage==2?3:16+selectIndex(105));
 memset(&header,0,sizeof(header));
 header.lpData=(LPSTR)packet;
 header.dwBufferLength=sizeof(packet);
 if(midiOutPrepareHeader(outPort,&header,sizeof(header)))goto bad;
 prepared=1;
 if(midiOutLongMsg(outPort,&header,sizeof(header)))goto bad;
 stage++;
 return;
bad:
 if(disconnect())status("SysEx transfer failed. Check external MIDI output.");
}

static void connectPorts(void)
{
 int i=selectIndex(101),o=selectIndex(102);
 HMIDIIN hi;
 HMIDIOUT ho;
 if(i<0 || o<0){status("Select both ports first.");return;}
 if(midiOutOpen(&ho,o,0L,0L,0)){
    status("Output unavailable. Close Cakewalk or choose another port.");return;
 }
 outPort=ho;
 if(midiInOpen(&hi,i,(DWORD)(UINT)dlg,0L,CALLBACK_WINDOW)){
    disconnect();status("Input unavailable. Check driver or close Cakewalk.");return;
 }
 inPort=hi;
 if(midiInStart(inPort)){disconnect();status("Cannot start MIDI input.");return;}
 events=0;
 setup();
}

static void route(DWORD m)
{
 int cmd=(int)(m&0xF0),ch=(int)(m&15)+1;
 int a=(int)((m>>8)&127),b=(int)((m>>16)&127);
 char buf[80];
 if(cmd<128 || cmd>=240 || cmd==192)return;
 if(cmd==176){
    if(a==120 || a==123){panic();return;}
    if(a<120 && knob==-2){
       knob=a;
       wsprintf(buf,"CC %d off",a);
       SetDlgItemText(dlg,114,buf);
       status("Knob mapped. Click CC off to clear.");
    }
    if(a==knob){
       pending=(b*15)/128;
       if(!SetTimer(dlg,3,330,NULL))status("Knob timer unavailable.");
       return;
    }
    if(a!=1 && a!=7 && a!=10 && a!=11 && a!=64)return;
    if(a==7){vol=b;SetDlgItemInt(dlg,109,vol,FALSE);}
 }
 send(cmd|15,a,b);
 events++;
 if(cmd==144 && b){
   wsprintf(buf,"In %d    Note %d    Velocity %d    Events %lu",ch,a,b,events);
   SetDlgItemText(dlg,113,buf);
 }
}

BOOL CALLBACK __export MainDlg(HWND h,UINT msg,WPARAM w,LPARAM l)
{
 UINT i;
 MIDIINCAPS ic;
 MIDIOUTCAPS oc;
 switch(msg){
 case WM_INITDIALOG:
   dlg=h;
   for(i=0;i<midiInGetNumDevs();i++)
     SendDlgItemMessage(h,101,CB_ADDSTRING,0,midiInGetDevCaps(i,&ic,sizeof(ic))?
                        (LPARAM)(LPSTR)"Unavailable":(LPARAM)(LPSTR)ic.szPname);
   for(i=0;i<midiOutGetNumDevs();i++)
     SendDlgItemMessage(h,102,CB_ADDSTRING,0,midiOutGetDevCaps(i,&oc,sizeof(oc))?
                        (LPARAM)(LPSTR)"Unavailable":(LPARAM)(LPSTR)oc.szPname);
   for(i=0;i<15;i++)SendDlgItemMessage(h,105,CB_ADDSTRING,0,(LPARAM)(LPSTR)voices[i]);
   SendDlgItemMessage(h,105,CB_SETCURSEL,4,0L);
   buttons();
   return TRUE;
 case MM_MIM_DATA:
   if(inPort && (HMIDIIN)w==inPort && !stage && !testing)route((DWORD)l);
   return TRUE;
 case MM_MIM_ERROR:
   if(outPort){panic();status("Input error. Release keys and retry.");}
   return TRUE;
 case WM_TIMER:
   if(w==3 && pending>=0 && outPort && !stage){
      KillTimer(h,3);
      if(pending!=selectIndex(105)){
        SendDlgItemMessage(h,105,CB_SETCURSEL,pending,0L);
        setup();
      }
      pending=-1;
   }
   if(w==1)tick();
   if(w==2 && testing){send(0x8F,60,0);testing=0;KillTimer(h,2);}
   return TRUE;
 case WM_CLOSE:
   if(disconnect())EndDialog(h,0);
   return TRUE;
 case WM_COMMAND:
   if(w==IDCANCEL){SendMessage(h,WM_CLOSE,0,0L);return TRUE;}
   if(w==103 && !outPort){connectPorts();return TRUE;}
   if(!outPort)return FALSE;
   if(w==104){disconnect();return TRUE;}
   if(w==111){panic();return TRUE;}
   if(stage)return FALSE;
   if(w==114){
      KillTimer(h,3);
      pending=-1;
      knob=knob==-1?-2:-1;
      SetDlgItemText(h,114,knob==-2?"Cancel":"&Knob learn");
      status(knob==-2?"Move an absolute knob.":"Voice knob off.");
      return TRUE;
   }
   if(w==106 || (w==105 && HIWORD(l)==CBN_SELCHANGE)){setup();return TRUE;}
   if(w==107){
     panic();
     if(SetTimer(h,2,400,NULL)){testing=1;send(0x9F,60,88);}
     return TRUE;
   }
   if(w==108 || w==110){
     if(w==108 && vol>0)vol--;
     if(w==110 && vol<127)vol++;
     send(0xBF,7,vol);
     SetDlgItemInt(h,109,vol,FALSE);
     return TRUE;
   }
 }
 return FALSE;
}

int PASCAL WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR args,int show)
{
 DLGPROC proc;
 int rc;
 if(prev)return 1;
 proc=(DLGPROC)MakeProcInstance((FARPROC)MainDlg,inst);
 if(!proc)return 1;
 rc=DialogBox(inst,MAKEINTRESOURCE(1),(HWND)0,proc);
 FreeProcInstance((FARPROC)proc);
 return rc;
}
