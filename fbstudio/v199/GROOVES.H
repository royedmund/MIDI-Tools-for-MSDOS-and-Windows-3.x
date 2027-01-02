/* Each four-character group is a beat. X accent, x normal, o soft.
   Rows follow the physical editor, not General MIDI note order.
   The first four grids follow Roy's sketches, including layered hats. */
typedef struct {
 const char *title;
 int bpm,swing;
 const char *lane[8];
} Groove;
#define REST ".... .... .... ...."
#define FOUR "X... x... X... x..."
#define BACK ".... X... .... X..."
#define EIGHT "x.o. x.o. x.o. x.o."
#define OFFBEAT "..x. ..x. ..x. ..x."
static const Groove library[]={
/*  Kick, clap, snare, closed hat, low tom, open hat, high tom, cymbal */
 {"Four-floor House",124,50,
 {FOUR,BACK,BACK,OFFBEAT,REST,".... ..X. .... ..X.",REST,REST}},
 {"Acid Techno",132,50,
 {FOUR,REST,BACK,EIGHT,".... .... ...x ....",OFFBEAT,".... .... .... ..o.",REST}},
 {"Boom Bap",90,56,
 {"X... ..x. ..X. ....",REST,BACK,EIGHT,REST,".... .... .... ..x.",REST,REST}},
 {"Electro Breaks",128,50,
 {"X... ..x. ..X. ....",REST,".... X... ..x. ..X.",EIGHT,REST,REST,REST,"X... .... .... ...."}},
 {"Post-punk",148,50,
 {"X... ...x X.x. ....",REST,BACK,"x.x. x.o. x.x. x...",".o.. .... .x.. ..x.",REST,".... ..o. .... ...x",REST}},
 {"Darkwave",112,50,
 {"X... ..o. X... .x..",".... o... .... x...",BACK,"..x. .o.. ..x. .o..","...x .... ...x ....",REST,REST,"x... .... .... ...."}},
 {"New Wave",136,50,
 {"X..o x... X..x ....",BACK,".... .... .... X...","X.ox x... X.ox x...",REST,".... ..x. .... ..x.",".x.. .... .x.. ....",REST}},
 {"Synthpop",118,50,
 {"X... x.x. X... x...",".... X... .... X..o",REST,"x.o. x.o. x..o x...",REST,".... .... ..x. ..x.",".... .... .... .o..",REST}},
 {"Straight Rock",116,50,
 {"X... .... X.x. ....",REST,BACK,EIGHT,REST,REST,REST,"X... .... .... ...."}},
 {"Indie Shuffle",122,65,
 {"X..x .... X..o ..x.",REST,".... X..o .... X...","x..o x..o x..o x...",REST,".... .... .... ...x",REST,REST}},
 {"Disco",120,50,
 {FOUR,BACK,".... x... .... x...","x..o x..o x..o x..o",REST,OFFBEAT,REST,REST}},
 {"Funk Pocket",103,55,
 {"X..x ..o. .x.. ..x.",REST,".... X..o ..o. X...","Xoxo x.o. Xoxo x..o",REST,".... .... .... ..x.",REST,REST}},
 {"Soul Backbeat",94,58,
 {"X... ..x. X... ...o",".... o... .... x...",".... X... ...o X...","x.o. x.o. x.o. x...",REST,".... .... .... ..o.",REST,REST}},
 {"Reggae One Drop",76,53,
 {".... .... X... ....",REST,".... .... X... ...o","o.x. o.x. o.x. o...",REST,".... .... .... ..x.",REST,REST}},
 {"Dub Space",72,57,
 {"X... .... ..x. ....",REST,".... .... X... ....","..o. ..x. .... ..o.",".... ..o. .... ...x",REST,".... .... .o.. ....",REST}},
 {"Latin Pop",104,50,
 {"X... ..x. X... ..x.","x..x ..x. .... ....",".... .... .... X...","x.o. x.o. x.o. x...",".... ...x .... ..x.",REST,".... .x.. .... ...o",REST}},
 {"Half-time Trap",142,50,
 {"X... .x.. ...o ..x.",".... .... X... ....",".... .... x... ...o","x.x. xoxo x.x. .oxx",REST,".... .... .... x...",REST,REST}},
 {"Drum and Bass",172,50,
 {"X... .... ..X. ....",REST,".... X..o .... X..o","x.ox x.x. x.ox x...",REST,".... .... .... ..x.",REST,"X... .... .... ...."}},
 {"Industrial",126,50,
 {"X.x. ...x X... ..x.",REST,".... X... .... X.x.","x... x... x... x...","..X. .... ..X. ...o",REST,"...o ..x. ...o ....","X... .... x... ...."}},
 {"Tom Turnaround",120,50,
 {"X... .... X... ....",REST,".... X... oo.. ....","x.o. x.o. .... ....",".... .... ...x .xXX",REST,".... .... ..x. X...","X... .... .... ...."}}
};
#define GROOVE_COUNT ((int)(sizeof library/sizeof library[0]))
static void unpackGroove(int id,Pattern *p){
 int i,j;static const int normal[]={108,94,102,78,94,87,96,98};
 memset(p,0,sizeof *p);p->steps=16;
 for(i=0;i<8;i++)for(j=0;j<16;j++){
  char b=library[id].lane[i][j+j/4];
  p->hit[i][j]=b=='X'?124:b=='x'?normal[i]:b=='o'?55:0;
 }
}
