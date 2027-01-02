/* New files only. Suggest a free DOS basename independently for each
   extension. The open call also checks exclusivity at creation time. */
#include <errno.h>
static int replaceText,exitAfter;
static char stem[9],problem[82];
static const char *extension(void){return naming==1?"R19":"MID";}
static void askName(int mode,int exiting){
 int i;char path[16];
 naming=mode;exitAfter=exiting;replaceText=1;problem[0]=0;
 for(i=1;i<=999;i++){
  if(mode==3)sprintf(stem,"TAKE%03d",i);
  else sprintf(stem,"DRUM%02d",i);
  sprintf(path,"%s.%s",stem,extension());
  if(access(path,0))return;
 }
 stem[0]=0;
}
static void nameKey(int a){
 char path[16];int n=strlen(stem),ok;
 if(a==27){naming=exitAfter=0;say("Cancelled");return;}
 if(a==8){if(n)stem[n-1]=0;replaceText=0;problem[0]=0;return;}
 if(a!=13){
  if(a<128&&(isalnum(a)||a=='_'||a=='-')){
   if(replaceText)n=0;
   replaceText=0;
   if(n<8){stem[n]=a;stem[n+1]=0;problem[0]=0;}
  }
  return;
 }
 if(!n){strcpy(problem,"Enter a name first");return;}
 if(!strcmp(stem,"CON")||!strcmp(stem,"AUX")||!strcmp(stem,"PRN")||!strcmp(stem,"NUL")||
    (n==4&&isdigit(stem[3])&&(!strncmp(stem,"COM",3)||!strncmp(stem,"LPT",3)))){
  strcpy(problem,"Reserved DOS name. Choose a different name.");replaceText=1;return;
 }
 sprintf(path,"%s.%s",stem,extension());replaceText=1;
 if(access(path,0)==0){strcpy(problem,"File already exists. Type another name.");return;}
 errno=0;
 ok=naming==3?saveSong(path,&take):saveProject(path,naming==2);
 if(!ok){sprintf(problem,"Write failed (%d) %.49s",errno,errno?strerror(errno):"Check disk space or permissions");return;}
 if(naming==3){changed=0;strcpy(title,path);}
 if(naming==1)strcpy(project,path);
 sprintf(status,"%s %s",naming==2?"Exported":"Saved",path);
 naming=0;
 if(exitAfter){if(dirty)askName(1,1);else quit=1;}
}
