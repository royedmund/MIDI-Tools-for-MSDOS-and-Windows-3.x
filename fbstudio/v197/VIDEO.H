/* DOS/4GW maps the first megabyte. Use conventional VESA windows, no LFB.
   Only accept 1024x768 8-bit with a writable A000 window and 1024 pitch. */
#include <i86.h>
#include <conio.h>
#include <string.h>
typedef unsigned char Byte;
static Byte pixels[768][1024],last[768][1024];
static int stride,selectedBank=-1,failed;
static unsigned short *vb;
static int bios(int a,int b,int c,int d){
 union REGS r;
 memset(&r,0,sizeof r);r.w.ax=a;r.w.bx=b;r.w.cx=c;r.w.dx=d;
 int386(0x10,&r,&r);return r.w.ax;
}
/* DPMI simulated real-mode interrupt frame, offsets per 0300h. */
static Byte font[4096];
static int vinfo(unsigned seg){
 union REGS r;
 struct SREGS s;
 unsigned short frame[26];
 memset(frame,0,sizeof frame);
 segread(&s);s.es=s.ds;
 memset(&r,0,sizeof r);
 frame[14]=0x4f01;frame[12]=0x105;frame[17]=seg;
 r.w.ax=0x300;r.w.bx=16;r.x.edi=(unsigned)frame;
 int386x(0x31,&r,&r,&s);
 if(r.x.cflag||frame[14]!=79)return 0;
 memset(frame,0,sizeof frame);frame[14]=0x1130;frame[8]=0x600;
 segread(&s);s.es=s.ds;
 memset(&r,0,sizeof r);r.w.ax=0x300;r.w.bx=16;r.x.edi=(unsigned)frame;
 int386x(0x31,&r,&r,&s);
 if(r.x.cflag||!frame[17])return 0;
 memcpy(font,(void*)(((unsigned)frame[17]<<4)+frame[4]),4096);
 return 1;
}
static int video(void){
 union REGS r;
 unsigned sel;
 int ok;
 memset(&r,0,sizeof r);
 r.w.ax=0x100;r.w.bx=16;int386(0x31,&r,&r);
 if(r.x.cflag)return 0;
 sel=r.w.dx;vb=(unsigned short *)((unsigned)r.w.ax<<4);
 ok=vinfo(r.w.ax)&&(vb[0]&17)==17&&(vb[1]&5)==5&&vb[2]&&64%vb[2]==0&&vb[3]==64&&vb[4]==0xa000&&vb[8]==1024&&vb[9]==1024&&vb[10]==768&&((Byte*)vb)[25]==8;
 if(ok)stride=64/vb[2];
 r.w.ax=0x101;r.w.dx=sel;int386(0x31,&r,&r);
 return ok&&bios(0x4f02,0x105,0,0)==79;
}
static void box(int x,int y,int w,int h,int c){
 while(h-->0)memset(pixels[y++]+x,c,w);
}
static void flip(void){
 int y,b;
 for(y=0;y<768;y++){
  if(!memcmp(last[y],pixels[y],1024))continue;
  b=y/64;
  if(b!=selectedBank){
   if(bios(0x4f05,0,0,b*stride)!=79){failed=1;return;}
   selectedBank=b;
  }
  memcpy((Byte*)0xa0000+(y%64)*1024,pixels[y],1024);
  memcpy(last[y],pixels[y],1024);
 }
}
