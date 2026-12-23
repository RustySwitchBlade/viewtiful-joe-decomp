#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Entry { u16 id; u8 pad[0x16]; } Entry;

void fn_801178F8(void *owner, s32 count, s32 from, s32 to)
{
    s32 i;
    for (i = 0; i < count; i++) {
        if (AT(Entry *, owner, 8)[i].id == from) {
            AT(Entry *, owner, 8)[i].id = to;
            return;
        }
    }
}
