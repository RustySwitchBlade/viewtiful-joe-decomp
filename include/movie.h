#ifndef GAME_MOVIE_H
#define GAME_MOVIE_H
#include "types.h"

/* Names describe observed use; the original declarations are unknown. */
typedef struct MovieReadBlock {
    void* buffer;
    u32 flags;
    u32 savedOffset;
    u32 offset;
} MovieReadBlock;

typedef struct MovieReader {
    u8 fileInfo[0x3C];
    s32 entry;
    u32 fileLength;
    u32 readPosition, readLength;
    u32 flags;
    MovieReadBlock* blocks;
    void* buffer;
    u32 blockCount, blockSize;
    u32 fillIndex;
    u32 bufferedIndex;
    u32 consumedIndex;
} MovieReader;
extern void* (*lbl_803381DC)(u32 size);
extern void (*lbl_803381E0)(void* pointer);

typedef struct MovieAudioChunk {
    u32 length;
    u16 frame;
    u16 padding;
    void* buffer;
} MovieAudioChunk;

typedef struct MovieVideoFrame {
    s16 frame;
    u16 padding;
    void* buffer;
} MovieVideoFrame;

typedef struct MovieHandle {
    MovieReader* decoder;
    u32 state;
    u32 flags;
    u8 padC[0x28 - 0xC];
    s32 frameCount;
    u8 pad2C[0x4C - 0x2C];
    u32 sampleRate;
    u8 pad50[0x64 - 0x50];
    u16 currentFrame;
    u8 pad66[0x84 - 0x66];
    void* buffer84;
    void* buffer88;
    u16 width, height;
    u8 pad90[0x98 - 0x90];
    void* buffer98;
    MovieVideoFrame videoFrames[3];
    u32 nextAudioFrame;
    u8 padB8[0xF4 - 0xB8];
    void* bufferF4;
    void* bufferF8;
    void* bufferFC;
    u8 pad100[0x110 - 0x100];
    void* defaultAudioBuffer;
    u32 defaultAudioLength;
    MovieAudioChunk audioChunks[3];
    s32 transitionFrames;
} MovieHandle;


typedef struct MovieSlot {
    u32 flags;
    u8 state;
    u8 index;
    u16 scale;
    MovieHandle* handle;
    s16 unkC, unkE;
    void* audioBuffer;
    void (*previousAudioCallback)(void);
} MovieSlot;

typedef struct MovieWork {
    u16 width, height;
    u32 unk4;
    f32 verticalScale;
    MovieSlot slots[1];
} MovieWork;
extern MovieWork* lbl_80337674;

typedef struct MovieDefinition {
    const char* path;
    u32 parameter;
    u16 unk8, unkA, unkC, unkE;
    u32 flags;
} MovieDefinition;
extern MovieDefinition lbl_802233D8[];

typedef struct MovieOpenArgs {
    u32 blockSize;
    u32 blockCount;
} MovieOpenArgs;
MovieHandle* fn_800E7858(const char* path, MovieOpenArgs* args);
MovieReader* fn_800E858C(const char* path, int blockSize, int blockCount);

void fn_800E79CC(MovieHandle* handle);
int fn_800E875C(MovieReader* reader);

int fn_800E89A0(MovieReader* reader);
int fn_800E8A34(MovieReader* reader);
void fn_800E8A10(s32 result, MovieReader* reader);
int fn_800E87B4(MovieReader* reader);

void fn_800E8690(MovieReader* reader);
int fn_800E8700(MovieReader* reader);
u32 fn_800E8A94(MovieReader* reader);
void fn_800E78F8(MovieHandle* handle);

void fn_800E8310(MovieHandle* handle);
void fn_800E8354(MovieHandle* handle);
u16 fn_800E841C(MovieHandle* handle);
u16 fn_800E8424(MovieHandle* handle);
u32 fn_800E8564(MovieHandle* handle);
u32 fn_800E856C(MovieHandle* handle);
u32 fn_800E8578(MovieHandle* handle);
void fn_800E8584(MovieHandle* handle, int frames);

#endif
