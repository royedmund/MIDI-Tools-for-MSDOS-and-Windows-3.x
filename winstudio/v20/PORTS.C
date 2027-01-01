#include <string.h>
#include <windows.h>
#include "PORTS.H"
HMIDIIN input;
HMIDIOUT output;
UINT outError;
char outName[40]="Disconnected";
static HMENU ins,outs;
static int inChoice=INBASE,outChoice=OUTBASE;
static HGLOBAL block;
static MIDIHDR FAR *hdr;

/* Windows supplies the driver list. The MIDI Mapper is optional.
   An absent sound card must not prevent offline editing. */
void portMenus(HMENU im,HMENU om) {
    MIDIINCAPS ic;
    MIDIOUTCAPS oc;
    UINT i;
    ins=im;outs=om;
    AppendMenu(im,MF_STRING|MF_CHECKED,INBASE,"Disconnected");
    AppendMenu(om,MF_STRING|MF_CHECKED,OUTBASE,"Disconnected");
    AppendMenu(om,MF_STRING,OUTBASE+1,"MIDI Mapper");
    for(i=0;i<midiInGetNumDevs()&&i<128;i++)
        if(!midiInGetDevCaps(i,&ic,sizeof(ic)))AppendMenu(im,MF_STRING,INBASE+1+i,ic.szPname);
    for(i=0;i<midiOutGetNumDevs()&&i<128;i++)
        if(!midiOutGetDevCaps(i,&oc,sizeof(oc)))AppendMenu(om,MF_STRING,OUTBASE+2+i,oc.szPname);
}
int sendMidi(DWORD m) {
    if(!output)return 0;
    outError=midiOutShortMsg(output,m);
    return !outError;
}
void quiet(void) {
    int i;
    if(!output)return;
    for(i=0;i<16;i++){
        sendMidi(0x40b0UL+i); /* sustain released */
        sendMidi(0x7bb0UL+i); /* all notes off */
        sendMidi(0x4000e0UL+i);
    }
}
/* Driver owns this locked, shared block until unprepare succeeds. */
int flushPacket(void) {
    if(!hdr)return 1;
    if(midiOutUnprepareHeader(output,hdr,sizeof(*hdr)))return 0;
    GlobalUnlock(block);GlobalFree(block);hdr=NULL;return 1;
}
int setInput(HWND w,int id) {
    HMIDIIN h;
    if(input){
        midiInStop(input);midiInReset(input);
        if(midiInClose(input))return 0;
        input=0;
    }
    CheckMenuItem(ins,inChoice,MF_UNCHECKED);
    inChoice=INBASE;
    if(id!=INBASE && !midiInOpen(&h,id-INBASE-1,(DWORD)(UINT)w,0,CALLBACK_WINDOW)){
        input=h;
        if(!midiInStart(h))inChoice=id;
        else {midiInClose(h);input=0;}
    }
    CheckMenuItem(ins,inChoice,MF_CHECKED);
    return inChoice==id;
}
int setOutput(int id) {
    HMIDIOUT h;
    MIDIOUTCAPS caps;
    outError=0;
    if(output){
        quiet();midiOutReset(output);
        if(!flushPacket()||(outError=midiOutClose(output))!=0)return 0;
        output=0;
    }
    CheckMenuItem(outs,outChoice,MF_UNCHECKED);
    outChoice=OUTBASE;
    lstrcpy(outName,"Disconnected");
    /* The mapper has ID -1. A physical device starts at zero. */
    if(id!=OUTBASE && !(outError=midiOutOpen(&h,(UINT)(id-OUTBASE-2),0L,0L,0))){
        lstrcpy(outName,id==OUTBASE+1?"MIDI Mapper":"MIDI output");
        if(id>=OUTBASE+2&&!midiOutGetDevCaps(id-OUTBASE-2,&caps,sizeof(caps)))
            lstrcpyn(outName,caps.szPname,sizeof(outName));
        output=h;outChoice=id;
    }
    CheckMenuItem(outs,outChoice,MF_CHECKED);
    return outChoice==id;
}
static int patch(int ch,int msb,int lsb,int pc) {
    return sendMidi(MAKELONG(176+ch,msb)) &&
           sendMidi(MAKELONG(0x20b0+ch,lsb)) &&
           sendMidi(MAKELONG((192+ch)|(pc<<8),0));
}
int setVoice(int module,int bank,int pc) {
    static BYTE commands[24]={240,67,117,0,24,1,15,247,
         240,67,117,0,24,4,0,247,240,67,117,0,24,5,0,247};
    static int lsb[]={0,32,64,64};
    if(!output||!flushPacket())return 0;
    quiet();
    if(module==0)return patch(0,0,0,pc);
    if(module==2)return patch(14,bank==3?88:87,lsb[bank],pc);
    /* FB-01 system 1, instrument 1, receive CH16, ROM banks 3-7.
       Only temporary parameters are sent, never a memory store. */
    commands[14]=(BYTE)(bank+2);commands[22]=(BYTE)pc;
    block=GlobalAlloc(GHND|GMEM_SHARE,sizeof(MIDIHDR)+24);
    if(!block)return 0;
    hdr=(MIDIHDR FAR*)GlobalLock(block);
    if(!hdr){GlobalFree(block);return 0;}
    hdr->lpData=(LPSTR)(hdr+1);
    hdr->dwBufferLength=24;
    _fmemcpy(hdr->lpData,commands,24);
    if(midiOutPrepareHeader(output,hdr,sizeof(*hdr))){
        GlobalUnlock(block);GlobalFree(block);hdr=NULL;return 0;
    }
    if(midiOutLongMsg(output,hdr,sizeof(*hdr))){flushPacket();return 0;}
    return 1;
}
