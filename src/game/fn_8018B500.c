#include "game.h"

typedef struct Object208 {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x200 - 0x90];
    s32 id200;
    u8 pad204[0x208 - 0x204];
} Object208;

typedef struct ObjectList {
    u8 pad0[0x20];
    Object208 *objects20;
    u8 pad24[0x54 - 0x24];
    s32 count54;
} ObjectList;
#define OBJECT_LIST ((ObjectList *)lbl_803381B0)

/* Sets or clears the two low bits of flags8C in every 0x208-byte object whose id200 is `id`. The second
   argument is not used. */
void fn_8018B500(s32 id, s32 unused, s32 enable)
{
    Object208 *object;

    for (object = OBJECT_LIST->objects20; object < OBJECT_LIST->objects20 + OBJECT_LIST->count54; object++) {
        if (object->id200 == id) {
            if (enable) {
                object->flags8C |= 3;
            } else {
                object->flags8C &= ~3;
            }
        }
    }
}
