#include "game.h"

typedef struct {
    u8 pad0[0x58];
    GameVec3 velocity58;
    u8 pad64[0x27C - 0x64];
    GameVec3 position27C;
} Spawned;

typedef struct {
    u8 pad0[0x91];
    u8 state;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    s16 count9E;
    u8 padA0[0xD8 - 0xA0];
    GameEntity *objD8;
    GameEntity *objDC;
    u8 padE0[0x158 - 0xE0];
    Spawned *spawned158;
} Ctl58554;

/* A field of the main work area that game.h does not name yet. */
typedef struct {
    u8 pad0[0x144];
    u32 flags144;
} GameFlags;

void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void *fn_8009F844(s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void *fn_800C513C(s32, s32, GameVec3 *);
f32 fn_800E9124(GameVec3 *, GameVec3 *);
void fn_800F89C4(GameMatrix, GameVec3);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void fn_8018A744(void *e, int a);
void fn_8019CF9C(void *);

/* Runs a nine-step sequence on the controller's two entities: step 3 creates a type 0x342 object each time timer9C
 * passes 30, and step 6 toggles bit 0x08000000 of the second entity's flags at the intervals listed in delays. */
void fn_80158554(Ctl58554 *e) {
    GameEntity *objD8 = e->objD8;
    GameEntity *obj = e->objDC;
    GameVec3 offset;
    GameVec3 rotation = {0.0f, 0.0f, 0.0f};
    s16 delays[7] = {10, 2, 10, 2, 10, 2, -1};
    GameMatrix matrix;
    Spawned *spawned;

    if (((GameFlags *)lbl_803381B0)->flags144 & 0xFC000000) {
        fn_8019CF9C(e);
        return;
    }
    switch (e->state) {
    case 0:
        if (!(lbl_803381B0->flagsA90 & 0x200) && (lbl_803381B0->flagsA8C & 0x2000)) {
            fn_8012A478();
            e->objD8 = fn_8009F844(0xB1);
            e->state++;
        }
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(0x16);
            fn_8018A344(3, 3);
            fn_8009FEC0(0xB7, 3, 6);
            fn_8009FEC0(0xB1, 3, 6);
            fn_8009FEC0(0x37, 3, 6);
            fn_8009FEC0(0x42, 4, 6);
            fn_8009FEC0(0xBC, 4, 6);
            fn_8009FEC0(0x38, 4, 6);
            fn_8009FEC0(0x39, 4, 6);
            lbl_803381B0->flagsA70 |= 8;
            obj = fn_8009F844(0xB7);
            if (obj != NULL) {
                objD8->value9E4 = 300.0f;
                objD8->timerA00 = 300.0f;
                obj->value1B8 = 300.0f;
                obj->position184.y = 300.0f;
            }
            objD8->flags8C &= ~2;
            e->state++;
        }
        break;
    case 2:
        lbl_803381B0->flagsA80 |= 0xC0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(objD8->vector19C.x, objD8->vector19C.y + 90.0f, objD8->vector19C.z, 0.15f, 4.71f, 260.0f);
        e->state++;
        break;
    case 3:
        e->timer9C++;
        e->count9E++;
        if (e->timer9C > 30) {
            offset.x = 0.0f;
            offset.y = 165.0f;
            offset.z = -30.0f;
            fn_800067D0(objD8->group794, objD8->flags8C & 0x80000, &objD8->transform.position,
                        &objD8->transform.rotation, &offset, &offset, NULL, 0);
            spawned = fn_800C513C(0x342, 1, &offset);
            if (spawned != NULL) {
                obj = fn_8009F844(0xB7);
                if (obj != NULL) {
                    obj->flagsA14 &= ~0x08000000;
                    e->objDC = obj;
                    rotation.x = fn_800E9124(&spawned->position27C, &obj->vector19C);
                    offset.x = 0.0f;
                    offset.y = 0.0f;
                    offset.z = 3.0f;
                    rotation.x -= 3.1415927f;
                    fn_800F89C4(matrix, rotation);
                    PSMTXMultVec(matrix, &offset, &offset);
                    spawned->velocity58.x += offset.x;
                    spawned->velocity58.y += offset.y;
                    spawned->velocity58.z += offset.z;
                }
                e->spawned158 = spawned;
            }
            e->timer9C = 0;
        }
        if (e->count9E > 90) {
            e->state++;
        }
        break;
    case 4:
        obj->flagsA14 &= ~0x08000000;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(827.0f, 330.0f, 813.0f, -0.13f, 3.52f, 200.0f);
        lbl_803381B0->flagsA78 |= 0x8000000;
        lbl_803381B0->value1BFC = 0.2f;
        lbl_803381B0->value1C00 = 0.2f;
        obj->value9E4 = 300.0f;
        lbl_803381B0->flagsA98 |= 0x80;
        e->count9E = 0;
        e->state++;
        break;
    case 5:
        e->count9E++;
        if (e->count9E > 40) {
            lbl_803381B0->flagsA98 &= ~0x80;
            e->timer9C = 0;
            e->count9E = 0;
            e->state++;
        }
        break;
    case 6:
        e->timer9C++;
        if (e->timer9C > delays[e->count9E]) {
            e->timer9C = 0;
            obj->flagsA14 ^= 0x08000000;
            e->count9E++;
            if (delays[e->count9E] == -1) {
                obj->flagsA14 |= 0x08000000;
                e->state++;
            }
        }
        break;
    case 7:
        e->timer9C++;
        if (e->timer9C > 60) {
            e->state++;
        }
        break;
    case 8:
        objD8->flags8C |= 2;
        lbl_803381B0->flagsA80 &= ~0x80000;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}
