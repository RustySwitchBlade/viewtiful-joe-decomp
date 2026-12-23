#include "game.h"
#include "game_entity.h"

/* One 0x7C8-byte entry of the array at Game+0xC (count at Game+0x40). */
typedef struct Prop7C8 {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x7B8 - 0x6C];
    u16 kind7B8;
    u8 pad7BA[0x7C4 - 0x7BA];
    GameWorldObject *object7C4;
} Prop7C8;

typedef struct Stage {
    u8 pad0[0xC];
    Prop7C8 *props;
    u8 pad10[0x40 - 0x10];
    u32 count40;
} Stage;

#define STAGE ((Stage *)lbl_803381B0)

f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
f32 sqrtf(f32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800EA618(void *, Prop7C8 *, int);
void fn_8019CAC0(void *);

/* Gives each entry of kind 0x75, 0x80, 0x10E, 0x10F or 0x110 an object of type 0x200, and each of kind 0x65 one of type
   0x202, while the player is within 1500 of it, and releases the object when the player is farther away. */
void fn_80134088(void)
{
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;
    Prop7C8 *prop;

    if (lbl_803381B0->flagsA70 & 0x08000000) {
        return;
    }
    for (prop = STAGE->props; prop < STAGE->props + STAGE->count40; prop++) {
        if (prop->kind7B8 == 0x75 || prop->kind7B8 == 0x80 || prop->kind7B8 == 0x10E || prop->kind7B8 == 0x10F
            || prop->kind7B8 == 0x110) {
            if (sqrtf(fn_800E90A4(&prop->position, &player->vector19C)) < 1500.0f) {
                if (prop->object7C4 == NULL) {
                    object = fn_800C513C(0x200, 0, &prop->position);
                    if (object != NULL) {
                        fn_800EA618(&object->unk258, prop, -1);
                        object->flagsD0 |= 0x100000;
                        object->value24E = 4;
                        object->value234 = 155.0f;
                        object->position90.z = 1.4375f;
                        prop->object7C4 = object;
                    }
                }
            } else if (prop->object7C4 != NULL) {
                fn_8019CAC0(prop->object7C4);
                prop->object7C4 = NULL;
            }
        }
        if (prop->kind7B8 == 0x65) {
            if (sqrtf(fn_800E90A4(&prop->position, &player->vector19C)) < 1500.0f) {
                if (prop->object7C4 == NULL) {
                    object = fn_800C513C(0x202, 0, &prop->position);
                    if (object != NULL) {
                        fn_800EA618(&object->unk258, prop, -1);
                        object->flagsD0 |= 0x100000;
                        object->value24E = 4;
                        object->value234 = 400.0f;
                        object->position90.z = 2.338983f;
                        prop->object7C4 = object;
                    }
                }
            } else if (prop->object7C4 != NULL) {
                fn_8019CAC0(prop->object7C4);
                prop->object7C4 = NULL;
            }
        }
    }
}
