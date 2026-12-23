/* A state routine: steps state92 through five states on the timer valueA8, creating objects 0x245, 0x247 and
   0x8246 at the entity's position (some offset in x) and keeping five of them in objectsFB8[10..14]. Calls
   fn_800FE8C0 once valueA4 has counted up to valueB0 * 120, and passes one damage record per kept object to
   fn_800DD9A0. */
#include "game.h"
#include "game_entity.h"

/* A damage record (fn_800DD9A0). */
typedef struct {
    s32 value0;
    GameVec3 position;
    u32 words10[3];
    f32 value1C;
    u32 words20[6];
} DamageRecord;

/* The fields of the entity this routine uses. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x92 - 0x6C];
    u8 state92;
    u8 pad93[0xA4 - 0x93];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0xB0 - 0xAC];
    f32 valueB0;
    u8 padB4[0xB34 - 0xB4];
    s32 soundB34;
    u8 padB38[0xFB8 - 0xB38];
    GameWorldObject *objectsFB8[15];
} Entity;

extern const DamageRecord lbl_8021EF98;
extern f32 lbl_8033817C;

int fn_80129E1C(Entity *, s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_8012A688(s32 *, s32, void *, s32, s32);
void fn_800FE8C0(Entity *, s32, s32);
void fn_800DD9A0(Entity *, const void *);

void fn_800BB654(Entity *e) {
    GameVec3 position = e->position;
    GameWorldObject *object;
    s16 i;

    switch (e->state92) {
    case 0:
        fn_80129E1C(e, 0, 0);
        object = fn_800C513C(0x245, 1, &position);
        if (object != 0) {
            object->flagsD0 |= 0x2000;
            object->position90.z = e->valueB0 * 2.2f;
        }
        object = fn_800C513C(0x247, 1, &position);
        if (object != 0) {
            object->flagsD0 |= 0x2000;
            object->position90.z = e->valueB0 * 2.3f;
        }
        e->objectsFB8[10] = object;
        e->valueA4 = 0.0f;
        e->valueA8 = 0.0f;
        e->state92++;
        break;
    case 1:
        e->valueA8 += lbl_8033817C;
        if (e->valueA8 >= e->valueB0 * 9.0f) {
            object = fn_800C513C(0x8246, 1, &position);
            if (object != 0) {
                object->flagsD0 |= 0x2004;
                object->position.x += e->valueB0 * 120.0f;
                object->position90.z = e->valueB0 * 2.2f;
            }
            object = fn_800C513C(0x8246, 1, &position);
            if (object != 0) {
                object->flagsD0 |= 0x2000;
                object->position.x -= e->valueB0 * 120.0f;
                object->position90.z = e->valueB0 * 2.2f;
            }
            e->valueA8 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        e->valueA8 += lbl_8033817C;
        if (e->valueA8 >= e->valueB0 * 6.0f) {
            fn_80129E1C(e, 1, 0);
            object = fn_800C513C(0x247, 1, &position);
            if (object != 0) {
                object->flagsD0 |= 0x2004;
                object->position.x += e->valueB0 * 60.0f;
                object->position90.z = e->valueB0 * 2.0f;
            }
            e->objectsFB8[13] = object;
            object = fn_800C513C(0x247, 1, &position);
            if (object != 0) {
                object->flagsD0 |= 0x2000;
                object->position.x -= e->valueB0 * 60.0f;
                object->position90.z = e->valueB0 * 2.0f;
            }
            e->objectsFB8[14] = object;
            e->valueA8 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        e->valueA8 += lbl_8033817C;
        if (e->valueA8 >= e->valueB0 * 6.0f) {
            fn_80129E1C(e, 2, 0);
            object = fn_800C513C(0x247, 1, &position);
            if (object != 0) {
                object->flagsD0 |= 0x2004;
                object->position.x += e->valueB0 * 120.0f;
                object->position90.z = e->valueB0 * 2.3f;
            }
            e->objectsFB8[11] = object;
            object = fn_800C513C(0x247, 1, &position);
            if (object != 0) {
                object->flagsD0 |= 0x2000;
                object->position.x -= e->valueB0 * 120.0f;
                object->position90.z = e->valueB0 * 2.3f;
            }
            e->objectsFB8[12] = object;
            e->valueA8 = 0.0f;
            e->state92++;
        }
        break;
    case 4:
        fn_8012A688(&e->soundB34, 3, e, 0, 0);
        break;
    }

    e->valueA4 += lbl_8033817C;
    if (e->valueA4 >= e->valueB0 * 120.0f) {
        fn_80129E1C(e, 4, 0);
        fn_800FE8C0(e, 3, 0);
    }

    for (i = 0; i < 5; i++) {
        object = e->objectsFB8[i + 10];
        if (object != 0) {
            DamageRecord record = lbl_8021EF98;

            record.position = object->position;
            record.value1C = e->valueB0 * 20.0f;
            fn_800DD9A0(e, &record);
        }
    }
}
