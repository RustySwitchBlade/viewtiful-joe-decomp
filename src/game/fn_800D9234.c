#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

/* One 0x7C8-byte entry of the array at Game+0xC (count at Game+0x40). */
typedef struct Prop7C8 {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x7C8 - 0x90];
} Prop7C8;

typedef struct Stage {
    u8 pad0[0xC];
    Prop7C8 *props;
    u8 pad10[0x40 - 0x10];
    u32 count40;
    u8 pad44[0xA70 - 0x44];
    s32 valueA70;
} Stage;

int fn_800EA708(GameEntity **entities, u32 flags, int limit);
void fn_801A5A78(void *);

void fn_800D9234(void)
{
    GameEntity *list[256];
    Prop7C8 *prop;
    s32 count;
    s16 i;

    count = fn_800EA708(list, 3, 0);
    for (i = 0; i < count; i++) {
        if (AT(u8 *, list[i], 0x254) == (u8 *)lbl_803381B0 + 0x4E1BC) {
            fn_801A5A78(list[i]);
        }
    }
    for (i = 0; i < count; i++) {
        if (AT(u8 *, list[i], 0x254) != (u8 *)lbl_803381B0 + 0x4E1BC) {
            fn_801A5A78(list[i]);
        }
    }
    if (((Stage *)lbl_803381B0)->valueA70 < 0) {
        for (prop = ((Stage *)lbl_803381B0)->props;
             prop < ((Stage *)lbl_803381B0)->props + ((Stage *)lbl_803381B0)->count40; prop++) {
            if ((prop->flags8C & 3) == 3) {
                fn_801A5A78(prop);
            }
        }
    }
}
