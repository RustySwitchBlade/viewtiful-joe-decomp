#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 state93;
    u8 state94;
    u8 pad95[0xA4 - 0x95];
    f32 timerA4;
    f32 timerA8;
    u8 padAC[0x2AC - 0xAC];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    u8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[0x2D4 - 0x2C0];
    f32 referenceY;
    u8 pad2D8[0x794 - 0x2D8];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u8 pad7E8[0x7EC - 0x7E8];
    f32 value7EC;
    u8 pad7F0[0x830 - 0x7F0];
    u8 state830;
    u8 pad831[0x1100 - 0x831];
    f32 value1100;
    u8 pad1104[0x111A - 0x1104];
    s16 value111A;
    s16 value111C;
    u8 pad111E[0x112A - 0x111E];
    s16 value112A;
    u8 pad112C[0x28FA - 0x112C];
    u8 value28FA;
    u8 pad28FB[0x2960 - 0x28FB];
    s16 value2960;
} Player;

/* An object fn_800C503C returns. */
typedef struct Effect {
    u8 pad0[0x88];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    u8 padA0[0xB4 - 0xA0];
    f32 valueB4;
    u8 padB8[0xD4 - 0xB8];
    s16 valueD4;
    u8 padD6[0x10B - 0xD6];
    u8 value10B;
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    u32 flags114;
    u8 pad118[0x238 - 0x118];
    f32 value238;
} Effect;

typedef struct GameWork {
    u8 pad0[0xE0];
    s16 valueE0;
    u8 padE2[0xF1 - 0xE2];
    u8 valueF1;
    u8 padF2[0xF4 - 0xF2];
    u32 flagsF4;
    u8 padF8[0xAA4 - 0xF8];
    u32 flagsAA4;
    u8 padAA8[0x19E8 - 0xAA8];
    GameVec3 position19E8;
    u8 pad19F4[0x52484 - 0x19F4];
    f32 value52484;
    u8 pad52488[0x524AC - 0x52488];
    u32 value524AC;
    u32 flags524B0;
} GameWork;

/* The 0x38-byte entries of lbl_802230B8. */
typedef struct Entry {
    u8 pad0[0x16];
    u8 value16;
    u8 pad17;
    u8 value18;
    u8 pad19;
    u8 value1A;
    u8 pad1B[0x38 - 0x1B];
} Entry;

extern GameWork *lbl_803381B0;
extern Entry lbl_802230B8[];

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800A0430(void);
Effect *fn_800C503C(s32, s32, u32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E91BC(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FA450(Player *, s32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
struct HitRecord *fn_800FE970(Player *, Player *, s32, GameVec3 *, f32, u32, s8);
void fn_8010F73C(Player *, int, int);
s32 fn_80129D10(s32, s32);
s32 fn_80192A6C(void);
u32 fn_8019D630(void);

/*
 * State machine on state92. State 0 sets up two objects, starts one of five animations by value2960 and calls
 * fn_800FE970, whose power also follows value2960 when valueF1 is set. State 1 passes fn_80129D10 one of five ids,
 * picked at random, once timerA8 reaches 5 and turns the entity towards position19E8 until timerA4 reaches 50.
 * State 2 leaves through fn_800FE8C0/fn_800FE8D8.
 */
void fn_8010A748(Player *e)
{
    f32 dt = lbl_803381B0->value52484;
    f32 step = dt * e->value1100;
    GameVec3 position;
    GameVec3 rotation;
    Effect *effect;
    int i;
    f32 angle;

    switch (e->state92) {
    case 0:
        if (e->state94 == 6) {
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
            fn_800A0430();
        }
        effect = fn_800C503C(0x12F, 1, e->value84, 2);
        if (effect != NULL) {
            effect->flags10C = 0x01040100;
            effect->valueB4 = 180.0f;
            effect->value98 = 0.2f;
            effect->value10B = 8;
            effect->value238 = 40.0f;
            effect->value88 = 87.890625f;
            effect->value9C = 0.4f;
            effect->valueD4 = -1;
            effect->flags114 |= 2;
        }
        effect = fn_800C503C(0x12F, 1, e->value84, 2);
        if (effect != NULL) {
            effect->flags10C = 0x01040100;
            effect->valueB4 = 180.0f;
            effect->value98 = 0.2f;
            effect->value10B = 8;
            effect->value238 = 40.0f;
            effect->value88 = -87.890625f;
            effect->value9C = 0.4f;
            effect->valueD4 = -1;
            effect->flags114 |= 2;
        }
        fn_80129D10(0, 0x58);
        fn_80129D10(0, 0x68);
        fn_80129D10(0, 0xA8);
        if (lbl_803381B0->valueF1 != 0 && !(lbl_803381B0->flagsF4 & 0x80000000)) {
            lbl_803381B0->valueE0 = 0;
            e->value112A = 0;
        }
        if (e->value2960 < 700) {
            i = 0;
        } else if (e->value2960 < 900) {
            i = 1;
        } else if (e->value2960 < 1100) {
            i = 2;
        } else if (e->value2960 < 1300) {
            i = 3;
        } else {
            i = 4;
        }
        switch (i) {
        case 0:
            fn_800E348C(e, 0x58, 0, 0, 5);
            fn_8010F73C(e, 0xC, 9);
            break;
        case 1:
            fn_800E348C(e, 0x57, 0, 0, 5);
            fn_8010F73C(e, 0xC, 8);
            break;
        case 2:
            fn_800E348C(e, 0x56, 0, 0, 5);
            fn_8010F73C(e, 0xC, 8);
            break;
        case 3:
            fn_800E348C(e, 0x5A, 0, 0, 5);
            fn_8010F73C(e, 0xC, 9);
            break;
        case 4:
        default:
            fn_800E348C(e, 0x59, 0, 0, 5);
            fn_8010F73C(e, 0xC, 8);
            break;
        }
        e->value2BF = 1;
        e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
        e->value2B4 = lbl_802230B8[fn_80192A6C()].value1A;
        lbl_803381B0->value524AC = (u8)(fn_8019D630() % 10) + 5;
        lbl_803381B0->flags524B0 |= 2;
        position.x = 0.0f;
        position.y = 50.0f;
        position.z = 0.0f;
        if (lbl_803381B0->valueF1 == 0) {
            fn_800FE970(e, e, 1, &position, 200.0f, 0x2800, 30);
        } else {
            fn_800FE970(e, e, 1, &position, 200.0f, 0x2800, (i + 1) * 10);
        }
        e->flags7A8 |= 0x10;
        e->value28FA = 0;
        e->timerA4 = 0.0f;
        e->timerA8 = 0.0f;
        e->state92++;
        e->state93 = 0;
    case 1:
        e->value7EC = step * 1.8f;
        fn_800E36CC(e);
        e->timerA8 += dt;
        if (e->timerA8 >= 5.0f && e->state93 == 0) {
            fn_800FA450(e, 5);
            i = fn_8019D630() & 7;
            switch (i) {
            case 0:
                fn_80129D10(0, 0x61);
                break;
            case 3:
                fn_80129D10(0, 0x66);
                break;
            case 4:
                fn_80129D10(0, 0x67);
                break;
            case 1:
            case 5:
                fn_80129D10(0, 0x62);
                break;
            case 2:
            case 6:
                fn_80129D10(0, 0x63);
                break;
            case 7:
                fn_80129D10(0, 0x66);
                break;
            }
            e->state93++;
        }
        fn_800067D0(e->group794, e->flags8C & 0x80000, &e->transform.position, &e->transform.rotation, NULL, &position,
                    &rotation, 0);
        angle = fn_800E91BC(&position, &lbl_803381B0->position19E8);
        angle = fn_800E93E8(rotation.y, angle, step * 0.41887903f);
        e->transform.rotation.y += angle;
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        e->timerA4 += dt;
        if (e->timerA4 >= 50.0f) {
            e->state92++;
        }
        break;
    case 2:
        if (!(lbl_803381B0->flagsAA4 & 0x01000000)) {
            e->value2BF = 1;
            e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            e->value2B4 = lbl_802230B8[fn_80192A6C()].value16;
            lbl_803381B0->value524AC = 0;
        } else {
            e->value2BF = 1;
            e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            e->value2B4 = lbl_802230B8[fn_80192A6C()].value18;
            lbl_803381B0->value524AC = (u8)(fn_8019D630() % 10) + 5;
            lbl_803381B0->flags524B0 |= 2;
        }
        e->flags7A8 |= 0x10000000;
        e->value111A = 120;
        if (lbl_803381B0->valueE0 <= 0) {
            e->value111C = 0;
            e->flags8C |= 0x10;
            e->flags8C &= ~0x700;
        } else {
            e->value111C = 190;
        }
        e->state830 = 0;
        e->flags7A8 |= 0x10;
        fn_8010F73C(e, 0xA, 7);
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            e->state7E7 |= 1;
        }
        if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
            fn_800FE8C0(e, 1, 0xF);
        } else if (e->state7E7 != 0) {
            fn_800FE8D8(e, 1, 0xF, 0, 1);
        } else {
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}
