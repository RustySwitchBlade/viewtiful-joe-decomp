#include "game.h"

typedef struct Group { u32 unk0; u8 *items; u32 unk8; u32 unkC; } Group;
extern Group lbl_802DE2B4[];

void *fn_80126AA0(s32 group, s32 index)
{
    return lbl_802DE2B4[group].items + index * 16;
}
