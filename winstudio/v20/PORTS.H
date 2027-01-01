/* Win16 MIDI driver layer. Only called by the window's message loop. */
#include <mmsystem.h>
#define INBASE 1000
#define OUTBASE 1200
extern HMIDIIN input;
extern HMIDIOUT output;
void portMenus(HMENU im,HMENU om);
int setInput(HWND w,int id);
int setOutput(int id);
extern UINT outError;
extern char outName[40];
int sendMidi(DWORD m);
void quiet(void);
int setVoice(int module,int bank,int pc);
int flushPacket(void);
