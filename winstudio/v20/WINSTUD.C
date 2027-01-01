/* MIDI Studio for Windows 3.1x. Single instance, large-model Win16 C.
   GDI and window messages only. Windows owns the sound card and PIT. */
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SONG.H"
#include "PORTS.H"

enum {NEW=100,LOAD,SAVE,EXITAPP,RECORD,PLAY,STOP,UNDO,TEST,PANIC,
      LIST,FOCUS,ZOOM,PREV,NEXT,LOWER,HIGHER,THRU,PADS,SENDVOICE,
      BANK,PROGDOWN,PROGUP,HELPBOX,REMOVE,ORIGINAL,CH=300,DEV=400};
#define LEFT 60
#define TOP 88
#define BLUE RGB(0,0,128)
#define CYAN RGB(0,255,255)
#define GOLD RGB(255,255,0)
#define WHITE RGB(255,255,255)
#define GRAY RGB(192,192,192)
#define DARK RGB(42,44,51)
#define BLACK RGB(0,0,0)
static HWND win;
static HINSTANCE app;
static HMENU menu;
static Song *song,*backup,*scratch;
static int release[LIMIT],held[2048];
static int dirty,canUndo,oldDirty,mode,cursor,sel=-1,chan=15,thru=1,pads=1;
static int list,focus,top=83,rows,rowH,width,height,step=20;
static int dev=1,bank[3]={0,1,2},pc[3]={0,20,0},limit[3]={128,48,64};
static int target[3]={0,15,14},banks[3]={1,5,4};
static int drag,downX,downY,tip,preview=-1,modal;
static MS base,origin,played,testAt;
static char label[80]="Untitled",status[100]="Choose MIDI Out and MIDI In, or open a file to edit offline.";
static char dir[160],ini[180],voice[25],gm[128][22];
static char *module[]={"SC-55","FB-01","GAIA"};
static char *profile[]={"SC55.INI","FB01.INI","GAIA.INI"};
static char *tools[]={"Open","Save","Record","Play","Stop","Undo","Test","Panic"};
static int buttons[]={LOAD,SAVE,RECORD,PLAY,STOP,UNDO,TEST,PANIC};
static void redraw(void){InvalidateRect(win,NULL,FALSE);}
static void note(const char *s){lstrcpyn(status,s,sizeof(status));redraw();}
static void caption(void){
    char b[120];
    wsprintf(b,"MIDI Studio 2.0.1   -   %s%s",label,dirty?" *":"");
    SetWindowText(win,b);
}
static void title(char *name){
    char *p=strrchr(name,'\\');
    lstrcpyn(label,p?p+1:name,sizeof(label));caption();
}
static int maxpc(void){return dev==2&&bank[2]==3?8:limit[dev];}
static void loadVoice(void){
    char path[180],line[128];FILE *f;
    int n=bank[dev]*limit[dev]+pc[dev];
    wsprintf(voice,"Program %d",pc[dev]);
    lstrcpy(path,dir);lstrcat(path,profile[dev]);
    f=fopen(path,"rt");if(!f)return;
    while(fgets(line,sizeof(line),f)){
        if(strlen(line)<5 || line[3]!='=')continue;
        line[strcspn(line,"\r\n")]=0;
        if(dev==0 && (unsigned)atoi(line)<128)lstrcpyn(gm[atoi(line)],line+4,21);
        if(atoi(line)==n)lstrcpyn(voice,line+4,21);
    }
    fclose(f);
}
static int pref(char *k,int def,int max){
    UINT n=GetPrivateProfileInt("Studio",k,def,ini);
    return n<=(UINT)max?(int)n:def;
}
static void preferences(void){
    int saved;
    GetModuleFileName(app,dir,sizeof(dir)-1);
    if(strrchr(dir,'\\'))strrchr(dir,'\\')[1]=0;else dir[0]=0;
    lstrcpy(ini,dir);lstrcat(ini,"WINSTUD.INI");
    chan=pref("Channel",16,16)-1;if(chan<0)chan=15;
    thru=pref("Thru",1,1);pads=pref("Pads",1,1);
    saved=pref("Device",1,2);
    for(dev=0;dev<3;dev++){
        bank[dev]=pref(profile[dev],bank[dev],banks[dev]-1);
        pc[dev]=pref(module[dev],pc[dev],maxpc()-1);
    }
    dev=0;loadVoice();dev=saved;loadVoice();
}
static int setting(char *key,int n){
    char b[10];wsprintf(b,"%d",n);return WritePrivateProfileString("Studio",key,b,ini);
}
static int store(void){
    int i,ok;
    ok=setting("Channel",chan+1)&&setting("Thru",thru)&&setting("Pads",pads)&&setting("Device",dev);
    for(i=0;i<3;i++)ok=ok&&setting(profile[i],bank[i])&&setting(module[i],pc[i]);
    return ok;
}
static void indexSong(void){
    int i,k;Event *e;
    memset(held,-1,sizeof(held));
    for(i=0;i<song->n;i++){
        e=&song->e[i];release[i]=-1;k=(e->s&15)*128+e->a;
        if(ON(*e)||OFF(*e)){
            if(held[k]>=0)release[held[k]]=i;
            held[k]=ON(*e)?i:-1;
        }
    }
}
static void snapshot(void){
    memcpy(backup,song,sizeof(int)+song->n*sizeof(Event));
    oldDirty=dirty;canUndo=1;
}
static void changed(void){dirty=1;indexSong();caption();redraw();}
static MS span(void){return (MS)(width-LEFT)*step;}
static void center(void){
    Event *e;
    if(sel<0)return;
    e=&song->e[sel];chan=e->s&15;
    if(e->at<base||e->at>=base+span())base=e->at/span()*span();
    if(ON(*e)&&(e->a>top||e->a<=top-rows)){
        top=e->a+rows/2;if(top>127)top=127;if(top<rows-1)top=rows-1;
    }
}
static void selectChannel(int c){
    int i;
    chan=c;sel=-1;
    for(i=0;i<song->n;i++)if(ON(song->e[i])&&(song->e[i].s&15)==chan){sel=i;break;}
    center();redraw();
}
static void firstNote(void){
    int i;
    sel=-1;base=0;
    for(i=0;i<song->n;i++)if(ON(song->e[i])){sel=i;center();break;}
    redraw();
}
static void edit(int id,int pitch,MS at,MS end,int vel){
    int k;
    if(mode)return;
    /* Try the complete edit in a spare segment. A collision must not
       consume the previous undo or alter the running event order. */
    memcpy(scratch,song,sizeof(int)+song->n*sizeof(Event));
    k=changePair(scratch,id,pitch,at,end,vel);
    if(k<0){note("Check pitch, gate, overlapping notes or capacity.");return;}
    snapshot();{Song *tmp=song;song=scratch;scratch=tmp;}
    sel=k;changed();center();note("Note updated. Ctrl+Z undoes one change.");
}
/* Close held keys and sustain in the exported take too. Hardware panic
   alone would leave these notes hanging in another MIDI player. */
static int finishTake(void){
    int i,j;
    Event e;
    int sustain[16];
    memset(sustain,0,sizeof(sustain));
    indexSong();
    for(i=0;i<song->n;i++){
        e=song->e[i];
        if((e.s&240)==176&&e.a==64)sustain[e.s&15]=e.b>=64;
    }
    e.at=timeGetTime()-origin;if(e.at>268435455UL)e.at=268435455UL;
    e.b=e.pad=0;
    for(i=0;i<16;i++){
        for(j=0;j<128;j++)if(held[i*128+j]>=0){
            e.s=(U8)(128+i);e.a=(U8)j;if(put(song,e)<0)return 0;
        }
        if(sustain[i]){e.s=(U8)(176+i);e.a=64;if(put(song,e)<0)return 0;}
    }
    return 1;
}
static void stop(void){
    int was=mode,ok=1;
    mode=0;preview=-1;quiet();
    if(was==1){ok=finishTake();indexSong();firstNote();caption();}
    played=0;note(ok?"Stopped.":"Event limit. Some notes may have no release.");
}
static int confirm(void);
static int fileDialog(int save){
    OPENFILENAME of;
    char path[160];int ok;const char *err;
    path[0]=0;
    memset(&of,0,sizeof(of));of.lStructSize=sizeof(of);of.hwndOwner=win;
    of.lpstrFilter="MIDI files (*.MID;*.SMF)\0*.MID;*.SMF\0All files\0*.*\0";
    of.lpstrFile=path;of.nMaxFile=sizeof(path);of.lpstrDefExt="MID";
    of.Flags=OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_PATHMUSTEXIST;
    if(!save)of.Flags|=OFN_FILEMUSTEXIST;
    of.lpstrTitle=save?"Save a new MIDI file":"Open a MIDI file";
    modal=1;ok=save?GetSaveFileName(&of):GetOpenFileName(&of);modal=0;
    if(!ok)return 0;
    if(save){
        if(!saveSong(path,song)){note("Save failed. Use a NEW name and check the disk.");return 0;}
        dirty=0;canUndo=0;title(path);note("Saved a new Type 0 MIDI file.");
    }else{
        Song *tmp;
        err=readSong(path,scratch);if(err){note(err);return 0;}
        tmp=song;song=scratch;scratch=tmp;
        dirty=canUndo=0;title(path);indexSong();firstNote();
        note("Loaded. Space plays file channels. Tab selects a part.");
    }
    return 1;
}
static int confirm(void){
    int r;
    if(!dirty)return 1;
    modal=1;r=MessageBox(win,"Save this take to a new MIDI file?","MIDI Studio",MB_YESNOCANCEL|MB_ICONQUESTION);
    modal=0;
    return r==IDNO||(r==IDYES&&fileDialog(1));
}
/* A driver accepting a message does not guarantee the synth heard it. */
static void portError(void){
    char detail[80],msg[110];
    if(!outError){note("MIDI Out is busy. Please try again.");return;}
    if(midiOutGetErrorText(outError,detail,sizeof(detail)))lstrcpy(detail,"Driver error");
    wsprintf(msg,"MIDI Out %u - %s",outError,detail);note(msg);
}
static void audition(int key){
    char msg[100];
    if(!output){note("Choose MIDI Out first.");return;}
    if(preview>=0)quiet();
    preview=key;testAt=timeGetTime();
    if(!sendMidi(MAKELONG((144+chan)|(key<<8),92))){preview=-1;portError();return;}
    wsprintf(msg,"Test sent to %s on CH %02d, key %d.",outName,chan+1,key);note(msg);
}
static void applyVoice(void){
    if(!setVoice(dev,bank[dev],pc[dev])){note("Select MIDI Out or wait for the driver.");return;}
    preview=-1;selectChannel(target[dev]);note("Live patch sent. File playback still follows its own channels.");
}
static void incoming(DWORD m){
    Event e;int cmd=(int)m&240;
    if(modal||(drag&&!mode&&cmd==192)||cmd<128||cmd>=240)return;
    e.a=(U8)((m>>8)&127);e.b=(U8)((m>>16)&127);e.pad=0;
    if(!mode && cmd==176 && (e.a==20||e.a==21)){
        if(e.a==20 && e.b<3)dev=e.b;
        if(e.a==21 && e.b<banks[dev]){bank[dev]=e.b;pc[dev]=0;}
        loadVoice();note("Program Change or Enter sends the selected instrument.");return;
    }
    if(!mode&&cmd==192){
        if(e.a<maxpc()){pc[dev]=e.a;loadVoice();applyVoice();}
        else note("Program outside selected bank.");
        return;
    }
    if(mode==2)return;
    e.s=(U8)(cmd|(pads&&(m&15)==9?9:chan));
    if(thru&&output)sendMidi((m&0xffff00UL)|e.s);
    if(mode==1){
        e.at=timeGetTime()-origin;
        if(e.at>268435455UL||song->n>=LIMIT-160||put(song,e)<0){stop();note("Recording limit reached. Save the take.");return;}
        dirty=1;
    }
}
static void tick(void){
    MS now=timeGetTime();Event *e;static MS painted;
    flushPacket();
    if(preview>=0&&now-testAt>=450){if(!sendMidi(MAKELONG((128+chan)|(preview<<8),0)))portError();preview=-1;}
    if(!mode)return;
    played=now-origin;
    if(mode==2){
        while(cursor<song->n&&song->e[cursor].at<=played){
            e=&song->e[cursor++];
            if(!sendMidi(MAKELONG(e->s|(e->a<<8),e->b))){UINT err=outError;stop();outError=err;portError();return;}
        }
        if(cursor==song->n&&played>=song->e[cursor-1].at+100){stop();return;}
    }
    if(now-painted>=80){
        painted=now;
        if(played>=base+span())base=played/span()*span();
        if(mode==1)indexSong();
        redraw();
    }
}

/* Pixel positions are page-relative so 16-bit GDI coordinates never
   hold a whole performance. Each row is one semitone. */
static void box(HDC dc,int x,int y,int r,int b,COLORREF c){
    RECT q;HBRUSH br;
    if(r<=x||b<=y)return;
    SetRect(&q,x,y,r,b);
    br=CreateSolidBrush(c);FillRect(dc,&q,br);DeleteObject(br);
}
static void text(HDC dc,int x,int y,COLORREF c,const char *s){
    SetTextColor(dc,c);TextOut(dc,x,y,s,lstrlen(s));
}
static int noteRect(int i,RECT *r){
    Event *e=&song->e[i];
    MS end;
    if(!ON(*e)||e->a>top||e->a<=top-rows||e->at>=base+span())return 0;
    end=release[i]<0?e->at+100:song->e[release[i]].at;
    if(end<=base)return 0;
    r->left=e->at<base?LEFT:LEFT+(int)((e->at-base)/step);
    r->right=end>base+span()?width:LEFT+(int)((end-base)/step);
    if(r->right<r->left+4)r->right=r->left+4;
    r->top=TOP+(top-e->a)*rowH;r->bottom=r->top+rowH-1;return 1;
}
static int listStart(void){
    return sel>5?sel-5:0;
}
static void paint(HDC dc){
    int i,j,k,y,x,a,b,pass,pg=-1;
    MS t;
    RECT r;
    char buf[150];
    Event *e;
    HFONT old;
    static int black[]={0,1,0,1,0,0,1,0,1,0,1,0};
    static COLORREF colors[]={CYAN,RGB(0,255,128),RGB(200,128,255),RGB(96,160,255),
        RGB(255,160,80),RGB(0,200,200),RGB(160,200,255),RGB(32,192,96)};
    old=SelectObject(dc,GetStockObject(ANSI_FIXED_FONT));SetBkMode(dc,TRANSPARENT);
    box(dc,0,0,width,height,BLACK);
    for(i=0;i<8;i++){
        x=i*width/8;
        box(dc,x,0,(i+1)*width/8-1,23,(i==2||i==7)?RGB(128,0,0):BLUE);
        text(dc,x+5,4,WHITE,tools[i]);
    }
    for(i=0;i<16;i++){
        x=i*width/16;box(dc,x,25,(i+1)*width/16-1,45,chan==i?CYAN:DARK);
        wsprintf(buf,"%02d",i+1);text(dc,x+5,27,chan==i?BLACK:i==9?GOLD:WHITE,buf);
    }
    wsprintf(buf,"Live  %s  Bank %d  PC %03d  %-20s   IN %s   OUT %s",
        module[dev],bank[dev],pc[dev],voice,input?"ON":"--",output?"ON":"--");
    text(dc,5,49,CYAN,buf);
    box(dc,0,67,width,TOP,RGB(58,66,83));
    if(list){
        text(dc,6,69,WHITE,"EVENT      TIME ms     CH      MESSAGE      DATA 1    DATA 2");
        for(i=listStart(),y=TOP;i<song->n&&y+17<height-61;i++,y+=17){
            static char *kind[]={"Off","On","Key AT","Control","Program","Chan AT","Bend"};
            e=&song->e[i];
            if(i==sel)box(dc,0,y,width,y+17,BLUE);
            wsprintf(buf,"%05d   %10lu     %02d      %-10s     %03d       %03d",i+1,e->at,(e->s&15)+1,
                OFF(*e)?"Off":kind[(e->s>>4)-8],e->a,e->b);
            text(dc,6,y,i==sel?GOLD:(e->s&15)==chan?CYAN:GRAY,buf);
        }
    }else{
        for(i=0;i<rows;i++){
            y=TOP+i*rowH;k=top-i;
            box(dc,LEFT,y,width,y+rowH,black[k%12]?RGB(16,22,32):RGB(30,38,50));
            box(dc,0,y,LEFT-3,y+rowH-1,WHITE);
            if(black[k%12])box(dc,0,y,LEFT-20,y+rowH-1,BLACK);
            if(k%12==0){wsprintf(buf,"C%d",k/12-1);text(dc,3,y,BLACK,buf);}
        }
        for(t=base-base%500;t<base+span();t+=500){
            if(t<base)continue;
            x=LEFT+(int)((t-base)/step);
            box(dc,x,TOP,x+1,TOP+rows*rowH,t%2000?RGB(44,53,65):RGB(76,90,110));
            if(t%2000==0){wsprintf(buf,"%lus",t/1000);text(dc,x+2,69,WHITE,buf);}
        }
        for(pass=0;pass<3;pass++){
            if(focus&&pass==0)continue;
            for(i=0;i<song->n;i++){
                e=&song->e[i];j=e->s&15;
                if((i==sel?2:j==chan?1:0)!=pass||!noteRect(i,&r))continue;
                box(dc,r.left,r.top,r.right-1,r.bottom,i==sel?GOLD:j==9?RGB(255,80,80):pass==0?RGB(96,108,126):colors[j%8]);
                if(i==sel)box(dc,r.right-2,r.top,r.right,r.bottom,WHITE);
            }
        }
        if(mode&&played>=base&&played<base+span()){
            x=LEFT+(int)((played-base)/step);box(dc,x,TOP,x+1,TOP+rows*rowH,WHITE);
        }
    }
    y=height-60;box(dc,0,y,width,height,DARK);
    for(i=0;i<song->n&&(sel<0||i<=sel);i++)
        if(song->e[i].s==(192|chan))pg=song->e[i].a;
    wsprintf(buf,"%s  CH %02d  %-20s  %d events    %lu ms   %s",
        mode==1?"REC ":mode==2?"PLAY":"EDIT",chan+1,chan==9?"GM Drums":pg<0?"No program":gm[pg],
        song->n,mode?played:base,dirty?"UNSAVED":"");
    text(dc,5,y+2,CYAN,buf);
    if(sel>=0 && ON(song->e[sel])){
        e=&song->e[sel];a=e->a;b=e->b;
        wsprintf(buf,"Key %03d   Velocity %03d   Start %lu ms   Gate %lu ms",a,b,e->at,
            release[sel]>=0?song->e[release[sel]].at-e->at:0UL);
    }else lstrcpy(buf,"Tab Part   K Roll   E Events   Z Zoom   Space Play/Stop   F1 Help");
    text(dc,5,y+21,WHITE,buf);text(dc,5,y+40,GOLD,status);
    SelectObject(dc,old);
}
static void press(int x,int y,int right){
    int i,k;MS t;RECT r;POINT p;
    if(x<0||x>=width||y<0)return;
    if(y<24){SendMessage(win,WM_COMMAND,buttons[(long)x*8/width],0);return;}
    if(mode)return;
    if(y<46){quiet();preview=-1;selectChannel((int)((long)x*16/width));return;}
    if(y<TOP||y>=height-61)return;
    if(list){
        i=listStart()+(y-TOP)/17;
        if(i<song->n){stop();sel=i;center();redraw();}
        return;
    }
    if(y>=TOP+rows*rowH)return;
    k=top-(y-TOP)/rowH;
    if(x<LEFT){audition(k);return;}
    t=base+(MS)(x-LEFT)*step;
    if(right){edit(-chan-1,k,t,t+250,90);return;}
    p.x=x;p.y=y;
    for(i=song->n-1;i>=0;i--){
        if((song->e[i].s&15)!=chan||!noteRect(i,&r)||!PtInRect(&r,p))continue;
        sel=i;tip=x>=r.right-2;downX=x;downY=y;drag=1;
        SetCapture(win);redraw();return;
    }
}
static void lift(int x,int y){
    int j,k;long d;MS a,b;Event *e;
    if(!drag)return;
    drag=0;ReleaseCapture();
    if(mode||x<LEFT||x>=width||y<TOP||y>=TOP+rows*rowH||sel<0)return;
    j=pairEnd(song,sel);if(j<0){note("No unique release for this note.");return;}
    e=&song->e[sel];a=e->at;b=song->e[j].at;k=e->a;
    d=(long)(x-downX)*step;
    if(!tip)k+=((downY-TOP)/rowH)-((y-TOP)/rowH);
    if(!d&&k==e->a)return;
    if(d<0 && (MS)(-d)>(tip?b:a))return;
    edit(sel,k,tip?a:a+d,b+d,e->b);
}
/* All entry points, including the toolbar, use the same transport guards. */
static void command(int id){
    int i,j,d;
    Song *tmp;
    if(modal||drag)return;
    if(id==EXITAPP){SendMessage(win,WM_CLOSE,0,0);return;}
    if(id==STOP||id==PANIC||(mode&&id==PLAY)){
        stop();if(id==PANIC&&output)midiOutReset(output);return;
    }
    if(id==LIST){list=!list;redraw();return;}
    if(id==ZOOM){step=step==5?40:step/2;if(!mode)center();redraw();return;}
    if(id==FOCUS){focus=!focus;redraw();return;}
    if(mode){note("Stop before editing or changing ports.");return;}
    if(id==TEST){audition(sel>=0&&ON(song->e[sel])?song->e[sel].a:60);return;}
    if(id>=INBASE){
        stop();
        i=id>=OUTBASE?setOutput(id):setInput(win,id);
        if(id>=OUTBASE){
            char msg[100];
            if(!i){portError();return;}
            if(!output){note("MIDI Out disconnected.");return;}
            wsprintf(msg,"MIDI Out - %s. Press T to test CH %02d.",outName,chan+1);note(msg);
        }else note(i?"MIDI In selection updated.":"Cannot open or close MIDI In.");
        return;
    }
    if(id>=DEV&&id<DEV+3){dev=id-DEV;loadVoice();note("B bank   +/- program   Enter sends live patch");return;}
    if(id>=CH&&id<CH+16){stop();selectChannel(id-CH);return;}
    switch(id){
    case NEW:case LOAD:case RECORD:
        if(id==RECORD&&!input){note("Choose MIDI In first.");return;}
        stop();if(!confirm())return;
        if(id==LOAD){fileDialog(0);return;}
        song->n=0;dirty=canUndo=0;title("Untitled");firstNote();
        if(id==RECORD){mode=1;origin=timeGetTime();note("Recording a new take. S stops.");}
        break;
    case SAVE: stop();fileDialog(1);break;
    case PLAY:
        if(!output){note("Choose a port from MIDI Out before playback.");return;}
        if(!song->n){note("MIDI Out is open. No events. L loads a file, R records, T tests output.");return;}
        stop();cursor=0;base=0;mode=2;origin=timeGetTime();note("Playing file channels.");tick();break;
    case UNDO:
        if(canUndo){tmp=song;song=backup;backup=tmp;canUndo=0;dirty=oldDirty;
            indexSong();firstNote();caption();note("Last edit undone.");}
        break;
    case REMOVE:
        j=pairEnd(song,sel);
        if(j<0){note("Select a note with a unique release.");break;}
        snapshot();drop(song,j);drop(song,sel);sel=-1;changed();note("Note deleted.");break;
    case THRU:case PADS:
        stop();if(id==THRU)thru=!thru;else pads=!pads;
        CheckMenuItem(menu,id,(id==THRU?thru:pads)?MF_CHECKED:MF_UNCHECKED);break;
    case SENDVOICE:applyVoice();break;
    case BANK:case PROGUP:case PROGDOWN:
        if(id==BANK){bank[dev]=(bank[dev]+1)%banks[dev];pc[dev]=0;}
        else pc[dev]=(pc[dev]+maxpc()+(id==PROGUP?1:-1))%maxpc();
        loadVoice();note("Press Enter to send the patch.");break;
    case PREV:case NEXT:
        d=id==PREV?-1:1;
        for(i=sel<0?(d<0?song->n-1:0):sel+d;i>=0&&i<song->n;i+=d){
            if(list||(ON(song->e[i])&&(song->e[i].s&15)==chan)){
                if(chan!=(song->e[i].s&15))stop();
                sel=i;center();redraw();break;
            }
        }
        break;
    case LOWER:case HIGHER:
        top+=id==LOWER?-12:12;if(top>127)top=127;if(top<rows-1)top=rows-1;redraw();break;
    case HELPBOX:
        stop();modal=1;
        MessageBox(win,"L Open   W Save As   R New take   Space Play/Stop   S Stop\n"
          "Tab Channel   K Roll   E Events   Z Zoom   F Focus   T Test\n"
          "Left/Right Select   Up/Down Pitch   Shift+Up/Down Velocity\n"
          "Comma/Period Move 10 ms   [ ] Gate   Delete Remove   U Undo\n"
          "PgUp/PgDn Time   Home/End Pitch range   P Panic\n"
          "Right-click inserts. Drag a note to move or its right edge to trim.\n"
          "B Bank   +/- Patch   Enter Send   Esc Exit","MIDI Studio 2.0.1",MB_OK);
        modal=0;break;
    }
}
static void key(int k){
    int i,j,d=GetKeyState(VK_SHIFT)<0;
    MS a,b;Event *e;
    if(modal||drag)return;
    switch(k){
    case VK_F1:command(HELPBOX);return;
    case VK_ESCAPE:command(EXITAPP);return;
    case VK_TAB:command(CH+((chan+(d?15:1))%16));return;
    case VK_LEFT:command(PREV);return;
    case VK_RIGHT:command(NEXT);return;
    case VK_DELETE:command(REMOVE);return;
    case VK_HOME:command(HIGHER);return;
    case VK_END:command(LOWER);return;
    case VK_RETURN:command(SENDVOICE);return;
    case VK_SPACE:command(PLAY);return;
    case 'U':command(UNDO);return;
    case 'Z':command(GetKeyState(VK_CONTROL)<0?UNDO:ZOOM);return;
    case 'L':command(LOAD);return;
    case 'W':command(SAVE);return;
    case 'R':command(RECORD);return;
    case 'S':command(STOP);return;
    case 'T':command(TEST);return;
    case 'P':command(PANIC);return;
    case 'F':command(FOCUS);return;
    case 'B':command(BANK);return;
    case 'K':case 'E':list=k=='E';redraw();return;
    case VK_ADD:case 187:command(PROGUP);return;
    case VK_SUBTRACT:case 189:command(PROGDOWN);return;
    }
    if(mode)return;
    if(k==VK_PRIOR||k==VK_NEXT){
        if(k==VK_PRIOR)base=base>span()?base-span():0;
        else if(base+span()<268435455UL)base+=span();
        redraw();return;
    }
    if(list&&(k==VK_UP||k==VK_DOWN)){command(k==VK_UP?PREV:NEXT);return;}
    j=pairEnd(song,sel);if(j<0)return;
    e=&song->e[sel];a=e->at;b=song->e[j].at;i=k==VK_UP?1:-1;
    if(k==VK_UP||k==VK_DOWN)edit(sel,e->a+(d?0:i),a,b,e->b+(d?i:0));
    else if(k==188||k==190||k==219||k==221){
        i=(k==188||k==219)?-10:10;
        if(i<0&&(b<10||(k==188&&a<10)))return;
        edit(sel,e->a,k<200?a+i:a,b+i,e->b);
    }
}
static HMENU popup(char *name){
    HMENU m=CreatePopupMenu();AppendMenu(menu,MF_POPUP,(UINT)m,name);return m;
}
#define ITEM(id,name) AppendMenu(m,MF_STRING,id,name)
static void menus(void){
    HMENU m,in,out;int i;
    menu=CreateMenu();
    m=popup("&File");ITEM(NEW,"&New");ITEM(LOAD,"&Open...\tL");ITEM(SAVE,"Save &As...\tW");ITEM(EXITAPP,"E&xit");
    m=popup("&Edit");ITEM(UNDO,"Undo\tCtrl+Z");ITEM(REMOVE,"Delete note\tDel");
    ITEM(LIST,"Roll / Events\tK / E");ITEM(FOCUS,"Toggle focus\tF");ITEM(ZOOM,"Zoom\tZ");
    in=popup("MIDI &In");out=popup("MIDI &Out");portMenus(in,out);
    m=popup("&Live");
    for(i=0;i<3;i++)ITEM(DEV+i,module[i]);
    ITEM(BANK,"Next bank\tB");ITEM(PROGDOWN,"Previous patch\t-");ITEM(PROGUP,"Next patch\t+");
    ITEM(SENDVOICE,"Send patch\tEnter");ITEM(THRU,"Live Thru");ITEM(PADS,"Keep CH10 pads");
    CheckMenuItem(m,THRU,thru?MF_CHECKED:MF_UNCHECKED);
    CheckMenuItem(m,PADS,pads?MF_CHECKED:MF_UNCHECKED);
    m=popup("&Help");ITEM(HELPBOX,"Controls\tF1");
}
static int leave(void){
    int ok;
    if(modal)return 0;
    stop();
    if(dirty){if(!confirm())return 0;}
    else{
        modal=1;ok=MessageBox(win,"Exit MIDI Studio?","MIDI Studio",MB_YESNO|MB_ICONQUESTION);
        modal=0;if(ok!=IDYES)return 0;
    }
    if(!setInput(win,INBASE)||!setOutput(OUTBASE)){note("Driver busy. Try closing again.");return 0;}
    if(!store())MessageBox(win,"Cannot save WINSTUD.INI.","MIDI Studio",MB_OK);
    return 1;
}
LRESULT FAR PASCAL __export StudioProc(HWND h,UINT msg,WPARAM w,LPARAM l){
    PAINTSTRUCT ps;HDC dc,mem;HBITMAP bmp,old;
    switch(msg){
    case WM_CREATE:win=h;width=640;height=400;rows=27;rowH=9;if(!SetTimer(h,1,20,NULL))return -1;return 0;
    case WM_GETMINMAXINFO:((POINT FAR*)l)[3].x=600;((POINT FAR*)l)[3].y=340;return 0;
    case WM_SIZE:
        if(w==SIZE_MINIMIZED)return 0;
        width=LOWORD(l);height=HIWORD(l);
        if(width<100)width=100;if(height<200)height=200;
        rowH=height>=600?12:9;rows=(height-61-TOP)/rowH;
        if(rows>128)rows=128;if(top<rows-1)top=rows-1;
        if(!mode)center();redraw();return 0;
    case WM_ERASEBKGND:return 1;
    case WM_PAINT:
        dc=BeginPaint(h,&ps);
        mem=CreateCompatibleDC(dc);bmp=mem?CreateCompatibleBitmap(dc,width,height):0;
        if(bmp){
            old=SelectObject(mem,bmp);paint(mem);BitBlt(dc,0,0,width,height,mem,0,0,SRCCOPY);
            SelectObject(mem,old);DeleteObject(bmp);
        }else paint(dc);
        if(mem)DeleteDC(mem);EndPaint(h,&ps);return 0;
    case WM_COMMAND:command(w);return 0;
    case WM_KEYDOWN:if(!(l&0x40000000L)||w!=VK_SPACE)key(w);return 0;
    case WM_LBUTTONDOWN:case WM_RBUTTONDOWN:
        if(!modal&&!drag)press((int)LOWORD(l),(int)HIWORD(l),msg==WM_RBUTTONDOWN);return 0;
    case WM_LBUTTONUP:lift((int)LOWORD(l),(int)HIWORD(l));return 0;
    case WM_CANCELMODE:if(drag){drag=0;ReleaseCapture();}break;
    case MM_MIM_DATA:if(input&&w==(UINT)input)incoming((DWORD)l);return 0;
    case WM_TIMER:tick();return 0;
    case WM_QUERYENDSESSION:return leave();
    case WM_CLOSE:if(leave())DestroyWindow(h);return 0;
    case WM_DESTROY:KillTimer(h,1);PostQuitMessage(0);return 0;
    }
    return DefWindowProc(h,msg,w,l);
}
int PASCAL WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR line,int show){
    WNDCLASS wc;MSG msg;
    (void)line;
    if(prev){MessageBox(NULL,"Studio is already running.","MIDI Studio",MB_OK);return 0;}
    app=inst;
    song=malloc(sizeof(Song));backup=malloc(sizeof(Song));scratch=malloc(sizeof(Song));
    if(!song||!backup||!scratch){MessageBox(NULL,"Insufficient memory.","MIDI Studio",MB_OK);return 0;}
    song->n=0;preferences();menus();
    memset(&wc,0,sizeof(wc));wc.hInstance=inst;wc.lpfnWndProc=StudioProc;
    wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.hIcon=LoadIcon(NULL,IDI_APPLICATION);
    wc.lpszClassName="MidiStudio20";
    if(!RegisterClass(&wc))return 0;
    win=CreateWindow(wc.lpszClassName,"MIDI Studio",WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,0,CW_USEDEFAULT,0,NULL,menu,inst,NULL);
    if(!win)return 0;
    caption();ShowWindow(win,show==SW_SHOWNORMAL?SW_SHOWMAXIMIZED:show);UpdateWindow(win);
    while(GetMessage(&msg,NULL,0,0)){TranslateMessage(&msg);DispatchMessage(&msg);}
    free(song);free(backup);free(scratch);return 0;
}
