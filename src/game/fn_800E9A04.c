#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Box {
    u32 flags;
    u8 box4[0xC];
    u8 box10[0xC];
    u8 box1C[0x10];
    void *x2C;
    u8 pad30[0x60 - 0x30];
} Box;

s32 fn_800DDBAC(s32, void *, void **, s16 *);
s32 fn_800DE5C4(void *, void *, void *, void *, void *);

void fn_800E9A04(s32 index, const GameVec3 *delta, int update)
{
    GameEntity *list[0x100];
    s16 part;
    Box *boxes;
    Box *box;
    s16 i;
    s32 count;
    fn_800DDBAC(7, 0, (void **)&boxes, &part);
    box = &boxes[index];
    if (box->flags & 1) {
        count = fn_800EA708(list, 0x2003, 0x80);
        for (i = 0; i < count; i++) {
            GameEntity *entity = list[i];
            if (!(AT(u32, entity, 0x178) & 0x200000)
                && fn_800DE5C4((u8 *)entity + 0x19C, box->x2C, box->box4, box->box10, box->box1C) != 0) {
                fn_800E9AD8(entity, delta, update);
            }
        }
    }
}
