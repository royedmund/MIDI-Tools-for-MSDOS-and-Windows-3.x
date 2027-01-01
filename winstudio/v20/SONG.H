/* Flat, timed channel events shared by the Windows UI and host tests.
   Each array fits inside a single 16-bit segment. */
#ifndef SONG_H
#define SONG_H
#define LIMIT 7000
typedef unsigned char U8;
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
