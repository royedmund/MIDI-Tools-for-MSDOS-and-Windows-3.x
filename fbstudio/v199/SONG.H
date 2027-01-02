/* Timed events in flat DOS memory. U8 comes from BEAT.H. */
#ifndef SONG_H
#define SONG_H
#define LIMIT 65536
typedef unsigned long MS;
typedef struct { MS at; U8 s,a,b,pad; } Event;
typedef struct { int n; Event e[LIMIT]; } Song;
#define ON(v) (((v).s&240)==144 && (v).b)
#define OFF(v) (((v).s&240)==128 || (((v).s&240)==144 && !(v).b))
const char *readSong(const char *path,Song *dst);
int saveSong(const char *path,const Song *src);
int pairEnd(const Song *song,int i);
int put(Song *song,Event e);
void drop(Song *song,int i);
int changePair(Song *song,int i,int pitch,MS at,MS end,int vel);
#endif
