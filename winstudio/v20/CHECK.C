/* Run in a fresh test directory with TAKE01.MID. No MIDI ports needed. */
#include <stdio.h>
#include <stdlib.h>
#include "SONG.H"
#define CHECK(x) if(!(x)){printf("FAIL line %d\n",__LINE__);return 1;}
int main(void){
    /* 96 PPQN. Tempo changes at tick 96. Running status releases at 192. */
    static U8 sample[]={
        'M','T','h','d',0,0,0,6,0,1,0,2,0,96,
        'M','T','r','k',0,0,0,14,96,255,81,3,15,66,64,0,193,5,0,255,47,0,
        'M','T','r','k',0,0,0,12,0,144,60,88,129,64,60,0,0,255,47,0};
    Song *s=malloc(sizeof(Song)),*t=malloc(sizeof(Song));
    FILE *f;int i;
    CHECK(s&&t);
    CHECK(!readSong("TAKE01.MID",s)&&s->n>1);
    CHECK((f=fopen("UNIT.BIN","wb"))!=NULL);
    fwrite(sample,1,sizeof(sample)-1,f);fclose(f);
    CHECK(readSong("UNIT.BIN",s)!=NULL);
    f=fopen("UNIT.BIN","wb");CHECK(f);
    fwrite(sample,1,sizeof(sample),f);fclose(f);
    CHECK(!readSong("UNIT.BIN",s)&&s->n==3);
    CHECK(s->e[0].at==0&&s->e[1].at==500&&s->e[2].at==1500);
    CHECK(pairEnd(s,0)==2);
    CHECK(changePair(s,-1,60,5,250,33)<0);
    CHECK(changePair(s,0,62,10,300,70)==0);
    CHECK(changePair(s,-10,36,3000000UL,3000200UL,127)==3);
    CHECK(saveSong("UNIT.MID",s));
    CHECK(!saveSong("UNIT.MID",t));
    CHECK(!readSong("UNIT.MID",t)&&t->n==s->n);
    for(i=0;i<s->n;i++){
        CHECK(s->e[i].s==t->e[i].s&&s->e[i].a==t->e[i].a);
        CHECK(s->e[i].b==t->e[i].b&&s->e[i].at==t->e[i].at);
    }
    remove("UNIT.BIN");remove("UNIT.MID");
    puts("PASS import, bounds, tempo merge, note edits, VLQ, save protection and reload");
    return 0;
}
