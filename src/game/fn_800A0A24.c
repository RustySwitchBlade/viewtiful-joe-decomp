#include "game.h"

/* The entity fields used here. */
typedef struct LinkOwner {
    u8 pad0[0x84];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x7A8 - 0x90];
    u32 flags7A8;
    u8 pad7AC[0xFB8 - 0x7AC];
    void *objectsFB8[4];
} LinkOwner;

/* The fields used here of the objects fn_800C503C returns. */
typedef struct LinkedObject {
    u8 pad0[0x88];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    u8 padA0[0xD0 - 0xA0];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x238 - 0xD6];
    f32 value238;
} LinkedObject;

LinkedObject *fn_800C503C(s32, s32, u32, s32);
s32 fn_800C3358(void *, s32);
void fn_8019CAC0(void *);

/* While value5245A is set, or three flag bits are, creates the missing ones of the entity's four objects of types
   0x58-0x5B (objectsFB8); otherwise destroys (fn_8019CAC0) those still of their type and clears the pointers. */
void fn_800A0A24(LinkOwner *entity, s32 arg1)
{
    LinkedObject *object;
    u32 i;

    if (lbl_803381B0->value5245A != 0 ||
        ((entity->flags7A8 & 0x100) && (entity->flags8C & 4) && (lbl_803381B0->flagsAA4 & 0x40000000))) {
        for (i = 0; i < 4; i++) {
            if (entity->objectsFB8[i] == NULL) {
                object = fn_800C503C(i + 0x58, 0x24, entity->value84, arg1);
                if (object != NULL) {
                    object->value98 = 1.6f;
                    object->value238 = 80.0f;
                    object->flagsD0 |= 0x2000;
                    switch (i) {
                    case 0:
                        break;
                    case 1:
                        object->value98 *= 1.25f;
                        break;
                    case 2:
                        object->flagsD0 |= 0x4000;
                        object->value88 = 87.890625f;
                        break;
                    case 3:
                        object->value88 = -43.9453125f;
                        break;
                    }
                    object->value9C = -0.05f;
                    object->valueD4 = -1;
                }
                entity->objectsFB8[i] = object;
            }
        }
    } else {
        if (entity->objectsFB8[0] != NULL) {
            if (fn_800C3358(entity->objectsFB8[0], 0x58)) {
                fn_8019CAC0(entity->objectsFB8[0]);
            }
            entity->objectsFB8[0] = NULL;
        }
        if (entity->objectsFB8[1] != NULL) {
            if (fn_800C3358(entity->objectsFB8[1], 0x59)) {
                fn_8019CAC0(entity->objectsFB8[1]);
            }
            entity->objectsFB8[1] = NULL;
        }
        if (entity->objectsFB8[2] != NULL) {
            if (fn_800C3358(entity->objectsFB8[2], 0x5A)) {
                fn_8019CAC0(entity->objectsFB8[2]);
            }
            entity->objectsFB8[2] = NULL;
        }
        if (entity->objectsFB8[3] != NULL) {
            if (fn_800C3358(entity->objectsFB8[3], 0x5B)) {
                fn_8019CAC0(entity->objectsFB8[3]);
            }
            entity->objectsFB8[3] = NULL;
        }
    }
}
