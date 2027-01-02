/* Optional host utility for older Studio builds. Build in a clean folder
   with gcc -x c BANK.C -o bank. Does not replace existing files. */
#include "BEAT.H"
static int routeLocked(void){return 0;}
#include "GROOVES.H"
int main(void){
 int i;
 init();
 for(i=0;i<GROOVE_COUNT;i++)unpackGroove(i,&k.pat[i]);
 return valid(&k)&&saveProject("GROOVES.R19",0)?0:1;
}
