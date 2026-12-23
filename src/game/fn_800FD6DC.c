#include "game.h"

typedef struct Block64 {
    u32 words[16];
} Block64;

typedef struct Snapshot {
    Block64 pose;
    GameVec3 position;
    f32 unk4C;
    f32 angle;
    u32 pad54[4];
} Snapshot;

typedef struct History {
    Snapshot entries[60];
} History;

typedef struct HistoryTail {
    Snapshot entries[59];
} HistoryTail;

typedef struct Recorder {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0xCC - 0x78];
    Block64 pose;
    u8 pad10C[0x112C - 0x10C];
    History history;
} Recorder;

#define SCRATCH 0x805C8000

void fn_800FD6DC(Recorder *recorder)
{
    *(History *)SCRATCH = recorder->history;
    *(HistoryTail *)&recorder->history.entries[1] = *(HistoryTail *)SCRATCH;
    recorder->history.entries[0].pose = recorder->pose;
    recorder->history.entries[0].position.x = recorder->position.x;
    recorder->history.entries[0].position.y = recorder->position.y;
    recorder->history.entries[0].position.z = recorder->position.z;
    recorder->history.entries[0].angle = recorder->rotation.y;
}
