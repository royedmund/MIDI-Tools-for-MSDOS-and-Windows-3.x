/* DOS 8.3 browser. Build absolute names without changing the working
   directory, so W always writes to the same Studio folder. */
#include <dos.h>
#include <direct.h>
typedef struct {char file[13];int dir;unsigned long bytes;} Item;
static Item items[1024];
static int total,choice;
static char folder[128];
static int compareItem(const void *a,const void *b){
 const Item *x=a,*y=b;
 return x->dir!=y->dir?y->dir-x->dir:stricmp(x->file,y->file);
}
static void scan(void){
 char path[160];struct find_t f;int r;
 if(!*folder&&!getcwd(folder,sizeof folder)){say("Cannot read directory");return;}
 if(folder[strlen(folder)-1]!=92)strcat(folder,"\\");
 sprintf(path,"%s*.*",folder);total=choice=0;browse=1;
 r=_dos_findfirst(path,_A_SUBDIR|_A_RDONLY,&f);
 if(!r){
  do{
   char *ext=strrchr(f.name,'.');
   if(!strcmp(f.name,".")||!strcmp(f.name,".."))continue;
   if(!(f.attrib&_A_SUBDIR)){
    if(!ext)continue;
    if(drumFiles?stricmp(ext,".R19"):(stricmp(ext,".MID")&&stricmp(ext,".SMF")))continue;
   }
   items[total].dir=!!(f.attrib&_A_SUBDIR);items[total].bytes=f.size;
   strcpy(items[total++].file,f.name);
  }while(total<1024&&!_dos_findnext(&f));
  _dos_findclose(&f);
 }
 qsort(items,total,sizeof(Item),compareItem);
 say(total==1024?"Showing first 1024 entries":"Enter opens   Backspace parent   PgUp / PgDn   Esc back");
}
static void browseKey(int a){
 char path[160];Item *it;
 if(a==27){browse=0;say("Ready");return;}
 if(a==8){
  if(strlen(folder)>3){folder[strlen(folder)-1]=0;strrchr(folder,92)[1]=0;scan();}
  return;
 }
 if(!total)return;
 if(a>=2000&&a<3024){choice=a-2000;a=13;}
 if(a==328||a==336||a==329||a==337)
  choice=limit(choice+(a==328?-1:a==336?1:a==329?-16:16),0,total-1);
 if(a!=13||choice>=total)return;
 it=&items[choice];sprintf(path,"%s%s",folder,it->file);
 if(it->dir){
  if(strlen(path)>125){say("Folder path too long");return;}
  strcpy(folder,path);scan();
 }else if(drumFiles){
  if(loadProject(path)){strcpy(project,it->file);browse=0;say("Project opened");}
  else say("Invalid RD-6 project");
 }else openMidi(path,it->file);
}
