#include "game.h"

/*
 * Stage scripts from 0x8017D9D0 to 0x80180B14: one source file. Its float
 * pools run back to back from 0x8020C340, which follows the padding word that
 * ends the previous file, and fn_8017E9D4 and fn_8017F504 share their two
 * vector initializers at 0x8020C458.
 */

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub;
    u8 sub92;
    u8 pad93[0x9C - 0x93];
    s16 timer;
    u8 pad9E[0xA0 - 0x9E];
    s16 timerA0;
    u8 padA2[0xA4 - 0xA2];
    f32 valueA4;
    u8 padA8[0xB0 - 0xA8];
    f32 valueB0;
    u8 padB4[0xD8 - 0xB4];
    GameEntity *objs[4]; /* 0xD8 */
    u8 padE8[0x198 - 0xE8];
    s32 fade;
    u8 pad19C[0x1A0 - 0x19C];
    s16 step1A0;
    s16 count1A2;
    u8 pad1A4[0x204 - 0x1A4];
    s32 done204;
} StageCtl;

/* The object fn_8017E564 runs on: a float at 0xB8 and two counters. */
typedef struct {
    u8 pad0[0xB8];
    f32 valueB8;
    u8 padBC[0x1A0 - 0xBC];
    s16 state1A0;
    u8 pad1A2[0x1A4 - 0x1A2];
    s16 angle1A4;
} Bobber;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x8];
    u8 *actors8; /* 0xA88-byte entries */
    u8 padC[0x13C - 0xC];
    u32 flags13C;
    u8 pad140[0x144 - 0x140];
    u32 flags144;
    u8 pad148[0x158 - 0x148];
    u8 value158;
    u8 value159;
    u8 pad15A[0xA90 - 0x15A];
    u32 bitsA90[2];
    u8 padA98[0xAC0 - 0xA98];
    u32 flagsAC0;
    u8 padAC4[0xC60 - 0xAC4];
    u32 flagsC60;
    u8 padC64[0xC6C - 0xC64];
    s32 indexC6C;
    s32 indexC70;
    u8 padC74[0xC97 - 0xC74];
    u8 valueC97;
    u8 padC98[0x1BA8 - 0xC98];
    f32 value1BA8;
    f32 value1BAC;
    u8 pad1BB0[0x1BB4 - 0x1BB0];
    f32 value1BB4;
    u8 pad1BB8[0x1BC0 - 0x1BB8];
    f32 value1BC0;
    u8 pad1BC4[0x1BC8 - 0x1BC4];
    f32 value1BC8;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

extern GameEntity lbl_802C6280;

s32 fn_8009F76C(s32);
GameEntity *fn_8009F844(s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
s32 fn_8019CF9C(void *e);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800FE8C0(void *, s32, s32);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_8018B180(s32, s32);
void fn_8018A744(void *e, int a);
void fn_8018F640(void *, s32, s32, s32, s32, f32, f32, f32);
f64 fn_801B5398(f64);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))
s32 fn_80129D10(s32, s32);
void fn_800D7704(GameVec3, GameVec3, s32, s32);
void fn_800EA618(void *, GameEntity *, int);
s32 fn_8018A114(void *object, s32 index);
void fn_8019CD98(s32);
s32 fn_8019C7CC(void *o);
void fn_8018B500(s32, s32, s32);
void fn_800D79D8(void);
void fn_80003568(void);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_8018B6EC(GameEntity *, s32);
void fn_80193028(GameVec3 point, GameVec3 center, GameVec3 radius, s32 bit);
void fn_80192EDC(GameEntity *, s32, s32);
void fn_800E2A5C(s32);
void fn_800F5528(GameEntity *, s32, f32);

extern u8 lbl_80248E10[];
extern u8 lbl_80248EF0[];
extern u8 lbl_80249040[];
extern u8 lbl_80249048[];
void fn_8018D1FC(void *, s32, void *, void *, s32);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_8017DF54(GameEntity *obj, GameVec3 start, GameVec3 step, f32 timer);
void fn_8017DF94(StageCtl *e);
void fn_8017F0F8(StageCtl *e);
void fn_8017FBA4(StageCtl *e);
void fn_8017FE10(f32 from, f32 to);
void fn_8017FE64(StageCtl *e, s32 which);
void fn_80180668(StageCtl *e, s32 mode);

void fn_8017D9D0(StageCtl *e) {
    GameVec3 start = {0.0f, 1300.0f, 10050.0f};
    GameVec3 step = {0.0f, 900.0f, 7130.0f};
    GameEntity *obj;

    if (GAME_WORDS->flags144 & 0x40000000) {
        fn_8019CF9C(e);
        return;
    }
    switch (e->state) {
    case 0:
        if (lbl_803381B0->flagsC58 & 0x40000000) {
            lbl_803381B0->flagsA8C |= 0x80;
            obj = fn_8009F3C4(-1, 0x6B707, 0xCF, 0, 4, 0.0f, 2400.0f, -1000.0f, 12370.0f, 0x200202, 0xFF, 0);
            if (obj != NULL) {
                fn_8017DF54(obj, start, step, 1300.0f);
            }
            obj = fn_8009F3C4(-1, 0x6B707, 0xCF, 1, 4, 0.0f, 2500.0f, -1000.0f, 10620.0f, 0x200202, 0xFF, 0);
            if (obj != NULL) {
                fn_8017DF54(obj, start, step, 900.0f);
            }
            GAME_WORDS->flagsAC0 |= 0x8000000;
            e->state++;
        }
        break;
    case 1:
        if (fn_8009F76C(0xCF) == 1) {
            obj = fn_8009F844(0xCF);
            if (obj != NULL) {
                if (obj->state95 == 1) {
                    obj = fn_8009F3C4(-1, 0x6B707, 0xCF, 0, 4, 0.0f, 2400.0f, -1000.0f, 12370.0f, 0x200202, 0xFF, 0);
                    if (obj != NULL) {
                        fn_8017DF54(obj, start, step, 1300.0f);
                    }
                } else {
                    obj = fn_8009F3C4(-1, 0x6B707, 0xCF, 1, 4, 0.0f, 2500.0f, -1000.0f, 10620.0f, 0x200202, 0xFF, 0);
                    if (obj != NULL) {
                        fn_8017DF54(obj, start, step, 900.0f);
                    }
                }
            }
            if (++e->timer > 4) {
                lbl_803381B0->flagsA90 |= 0x80000000;
                e->state++;
            }
        }
        fn_8017DF94(e);
        break;
    case 2:
        if (fn_8009F76C(0xCF) == 0) {
            obj = fn_8009F3C4(-1, 0x6B707, 0xD0, 0, 4, 0.0f, 2700.0f, -1000.0f, 10950.0f, 0x200202, 0xFF, 0);
            if (obj != NULL) {
                fn_8017DF54(obj, start, step, 1200.0f);
                lbl_803381B0->flagsA90 |= 0x40000000;
                e->state++;
            }
        }
        fn_8017DF94(e);
        break;
    case 3:
        if (fn_8009F76C(0xD0) == 0) {
            obj = fn_8009F3C4(-1, 0x6B707, 0xD8, 0, 4, 0.0f, 3000.0f, -2000.0f, 11800.0f, 0x200202, 0xFF, 0);
            if (obj != NULL) {
                fn_8017DF54(obj, start, step, 1250.0f);
                e->state++;
                lbl_803381B0->flagsA90 |= 0x20000000;
            }
        }
    case 4:
        fn_8017DF94(e);
        break;
    }
}

void fn_8017DF54(GameEntity *obj, GameVec3 start, GameVec3 step, f32 timer) {
    obj->timer9D8 = timer;
    *(GameVec3 *)&obj->value7AC = start;
    *(GameVec3 *)&obj->value7C4 = step;
}

void fn_8017DF94(StageCtl *e) {
    f32 lanes[3] = {10700.0f, 11700.0f, 12700.0f};
    GameEntity *player = &lbl_802C6280;
    s16 nearest = 0;
    f32 distance = 30000.0f;
    s16 i;

    e->valueB0 += lbl_803381B0->value52484;
    if (e->valueB0 > 180.0f) {
        for (i = 0; i < 3; i++) {
            if (distance > ABS(player->position184.z - lanes[i])) {
                nearest = i;
                distance = ABS(player->position184.z - lanes[i]);
            }
        }
        fn_8009F3C4(-1, 0x1016B707, 0xDB, 0, 4, 0.0f, 0.0f, 700.0f, lanes[nearest], 0x202, 0xFF, 0);
        e->valueB0 = 0.0f;
    }
}

void fn_8017E0C8(StageCtl *e) {
    GameEntity *door = e->objs[0];
    f32 dt = lbl_803381B0->value52484;

    switch (e->state) {
    case 0:
        switch (e->sub) {
        case 0:
            e->objs[0] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xA2, 0, 6, 0.0f, 0.0f, 900.0f, 13135.0f, 0x202, 0);
            e->sub++;
            if (GAME_WORDS->flags144 & 0x40000000) {
                fn_8019CF9C(e);
            }
            break;
        case 1:
            if (GAME_WORDS->flags144 & 0x40000000) {
                e->sub++;
            }
            break;
        case 2:
            e->valueA4 += dt;
            if (e->valueA4 > 60.0f) {
                fn_8018A344(3, 3);
                fn_8009FEC0(0xA2, 4, 6);
                lbl_803381B0->flagsA80 |= 0xE0000;
                fn_800FE8C0(e, ++e->state, 0);
                e->sub++;
            }
            break;
        }
        break;
    case 1:
        switch (e->sub) {
        case 0:
            e->sub++;
            break;
        case 1:
            fn_800050EC(0, 0, 0);
            fn_80004FF8(289.0f, 1100.0f, 10204.0f, 0.11f, 3.87f, 1000.0f);
            e->valueA4 = 0.0f;
            e->sub++;
            break;
        case 2:
            e->valueA4 += 1.0f;
            if (e->valueA4 > 30.0f) {
                fn_80129E1C(door, 0, 4);
                e->sub++;
            }
            break;
        case 3:
            door->position184.y += 4.0f;
            if (door->position184.y > door->angle7B0 + 330.0f) {
                fn_80129E1C(door, 1, 4);
                e->valueA4 = 0.0f;
                e->sub++;
            }
            break;
        case 4:
            e->valueA4 += 1.0f;
            if (e->valueA4 > 10.0f) {
                e->sub++;
            }
            break;
        case 5:
            fn_8018A744(e, 0);
            fn_800FE8C0(e, ++e->state, 0);
            break;
        }
        break;
    case 2:
        if (lbl_803381B0->flagsAB0 & 0x1000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xA2, 4, 6);
            lbl_803381B0->flagsA80 |= 0xE0000;
            fn_800FE8C0(e, ++e->state, 0);
        }
        break;
    case 3:
        switch (e->sub) {
        case 0:
            e->sub++;
            break;
        case 1:
            fn_800050EC(0, 0, 0);
            fn_80004FF8(34.0f, 1070.0f, 10080.0f, 0.11f, 5.75f, 660.0f);
            e->valueA4 = 0.0f;
            e->sub++;
            break;
        case 2:
            e->valueA4 += 1.0f;
            if (e->valueA4 > 30.0f) {
                fn_80129E1C(door, 2, 4);
                e->sub++;
            }
            break;
        case 3:
            door->position184.y -= 8.0f;
            if (door->position184.y < 900.0f) {
                fn_80129E1C(door, 3, 4);
                e->valueA4 = 0.0f;
                e->sub++;
            }
            break;
        case 4:
            e->valueA4 += 1.0f;
            if (e->valueA4 > 20.0f) {
                fn_800FE8C0(e, ++e->state, 0);
            }
            break;
        }
        break;
    case 4:
        fn_8018B180(0x10, 1);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_8017E564(Bobber *e) {
    GameEntity *target = fn_8009F844(0x89);
    GameVec3 delta;
    f32 y;

    switch (e->state1A0) {
    case 0:
        target = fn_8009F844(0xC);
        if (target == NULL) {
            e->state1A0++;
        }
        break;
    case 1:
        fn_8018F640(e, 0, 3, -1, 1, 1200.0f, 9500.0f, 0.0f);
        break;
    }
    if (target != NULL) {
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            switch (e->state1A0) {
            case 0:
                e->state1A0++;
                e->valueB8 = 1200.0f;
                break;
            case 1:
                y = target->position184.y;
                target->position184.y = y + fn_801B5398((f32)e->angle1A4 * 3.14159274f / 180.0f);
                e->angle1A4++;
                if (e->angle1A4 > 0x167) {
                    target->position184.y = 1200.0f;
                    e->angle1A4 -= 0x168;
                }
                delta.x = target->position184.x - F32AT(target, 0x1B4);
                delta.y = target->position184.y - F32AT(target, 0x1B8);
                delta.z = target->position184.z - F32AT(target, 0x1BC);
                fn_800E9730(*(s32 *)((u8 *)target + 0x304), &delta, 1, 1);
                break;
            }
        }
    }
}

void fn_8017E720(StageCtl *e) {
    switch (e->state) {
    case 0:
        fn_8018A344(3, 3);
        e->state++;
        break;
    case 1:
        e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 90, 0);
        e->state++;
        break;
    case 2:
        if (fn_800E2A20(e->fade) != 0) {
            fn_8018A744(e, 0);
            GAME_WORDS->valueC97 = 1;
            GAME_WORDS->value158 = 6;
            GAME_WORDS->value159 = 2;
            e->sub++;
        }
        break;
    }
}

void fn_8017E7F8(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *door = e->objs[0];

    switch (e->sub) {
    case 0:
        e->objs[0] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xA2, 0x80, 0xFF, 0.0f, 0.0f, 0.0f, 2950.0f, 0x202, 0);
        if (GAME_WORDS->flags13C & 0x8000) {
            fn_8019CF9C(e);
            break;
        }
        fn_8018A344(1, 0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 170.0f, 214.0f, 0.15f, 4.71f, 560.0f);
        player->position184.z = 2720.0f;
        e->sub++;
        break;
    case 1:
        door->position184.y = 285.0f;
        fn_800F93A4(player, 2, 0, 1, 0);
        e->sub++;
        break;
    case 2:
        if (++e->timer > 10) {
            if (player->position184.z > 3050.0f) {
                door->state91 = 4;
                door->angle7B0 = 0.0f;
            }
            player->position184.z += 4.0f;
            if (player->position184.z > 3100.0f) {
                e->sub++;
            }
        }
        break;
    case 3:
        fn_8018A744(e, 1);
        GAME_WORDS->flags13C |= 0x8000;
        fn_8019CF9C(e);
        break;
    }
}

void fn_8017E9D4(StageCtl *e) {
    GameVec3 left = {0.0f, -200.0f, -340.0f};
    GameVec3 right = {0.0f, -200.0f, 340.0f};
    GameEntity *player = &lbl_802C6280;
    GameEntity *lift = e->objs[0];
    GameEntity *other = e->objs[1];
    GameEntity *first;
    GameEntity *second;

    switch (e->state) {
    case 0:
        if (GAME_WORDS->flags144 & 0x80000000) {
            e->objs[1] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xA2, 0, 4, 0.0f, 0.0f, 900.0f, 10055.0f, 0x4202, 0);
            fn_8019CF9C(e);
            break;
        }
        fn_8009F3C4(-1, 0x6B747, 0x86, 0, 0, 0.0f, 0.0f, 800.0f, 3900.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B747, 0x86, 0, 0, 0.0f, 0.0f, 800.0f, 4700.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x6B747, 0x86, 0, 1, 0.0f, 0.0f, 800.0f, 5300.0f, 0x202, 0xFF, 0);
        e->objs[0] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0x20, 0, 3, 0.0f, 0.0f, -200.0f, 3548.0f, 0x202, 0);
        e->objs[1] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xA2, 0, 4, 0.0f, 0.0f, 900.0f, 10055.0f, 0x4202, 0);
        if (e->objs[0] != NULL) {
            e->state++;
        }
        break;
    case 1:
        switch (e->sub) {
        case 0:
            if (lbl_803381B0->flagsAB0 & 0x20000000) {
                fn_80129D10(1, 4);
                lift->state91 = 1;
                lift->valueA8 = 10.0f;
                fn_800D7704(left, right, 1, 1);
                first = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC70 * 0xA88);
                first->flags8C &= ~0x40000;
                fn_800EA618(&first->unk250, PTRAT(lift, 0x808), 0);
                first->state95 = 1;
                PTRAT(first, 0x808) = lift;
                second = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC6C * 0xA88);
                second->flags8C &= ~0x40000;
                fn_800EA618(&second->unk250, PTRAT(lift, 0x808), 0);
                e->sub++;
            }
            break;
        case 1:
            if (fn_8018A114(&lift->transform.position, 3) != 0) {
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 1, 0.0f, 0.0f, 730.0f, 6240.0f, 0x202, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 1, 0.0f, 0.0f, 995.0f, 6840.0f, 0x202, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 2, 0.0f, 0.0f, 1260.0f, 7440.0f, 0x202, 0xFF, 0);
                fn_8018B180(1, 1);
                e->sub++;
            }
            break;
        case 2:
            fn_8017FE64(e, 0);
            break;
        case 3:
            e->sub++;
            break;
        case 4:
            if (lift->position184.z > 8000.0f) {
                fn_8009F3C4(-1, 0x6B747, 0x86, 0, 2, 0.0f, 0.0f, 1690.0f, 8500.0f, 0x202, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B747, 0x86, 0, 3, 0.0f, 0.0f, 1690.0f, 9300.0f, 0x202, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 0, 3, 0.0f, 0.0f, 1300.0f, 9730.0f, 0x202, 0xFF, 0);
                fn_8018B180(2, 1);
                e->sub++;
            }
            break;
        case 5:
            fn_8017FE64(e, 1);
            break;
        case 6:
            if (lift->position184.z > 9450.0f) {
                second = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC6C * 0xA88);
                if (second != NULL && second->state94 == 0x5A) {
                    fn_8019CD98((s32)PTRAT(second, 0x780));
                    fn_8019C7CC(second);
                }
                lift->flags8C &= ~0x8000;
                fn_8018B180(4, 1);
                lift->state91 = 0;
                fn_80129D10(1, 7);
                e->sub++;
            }
            break;
        case 7:
            if (e->done204 != 0) {
                fn_8018B500(0x101, 3, 1);
                e->state++;
            }
            break;
        }
        if (e->sub != 0) {
            fn_8017F0F8(e);
        }
        if ((u32)(e->sub - 1) <= 5) {
            fn_8017FE10(lift->position184.z - 340.0f, lift->position184.z + 340.0f);
        }
        break;
    case 2:
        if (GAME_WORDS->flags144 & 0x80000000) {
            fn_80003568();
            if (player->position184.z < other->position184.z) {
                other->state91 = 1;
            }
            if (player->position184.z > other->position184.z + 50.0f) {
                other->state91 = 4;
            }
        } else {
            lbl_803381B0->value1BA8 = 50.0f;
            lbl_803381B0->value1BC8 = 200.0f;
            lbl_803381B0->value1BB4 = 50.0f;
        }
        if (GAME_WORDS->bitsA90[other->state95 >> 5] & (0x80000000 >> (other->state95 & 0x1F))) {
            fn_800D79D8();
            fn_8018B180(8, 1);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_8017F0F8(StageCtl *e) {
    GameEntity *lift = e->objs[0];
    GameEntity *base = PTRAT(lift, 0x808);
    f32 lanes[3] = {lift->position184.z + 240.0f, lift->position184.z, lift->position184.z - 240.0f};
    GameEntity *obj;

    if (e->done204 == 0) {
        switch (e->step1A0) {
        case 0:
            if (fn_8009F76C(0xC2) <= 2) {
                obj = fn_8009F3C4(-1, 0x6B707, 0xC2, (s16)(e->count1A2 % 3), 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[(s16)(e->count1A2 % 3)], 0x100511, 0xFF, 0);
                if (obj != NULL) {
                    fn_8018B6EC(obj, 0);
                    if (++e->count1A2 > 5) {
                        e->count1A2 = 0;
                        e->step1A0++;
                    }
                }
            }
            break;
        case 1:
            if (fn_8009F844(0xC2) == NULL) {
                e->step1A0++;
            }
            break;
        case 2:
            if (fn_8009F76C(0xB) <= 1) {
                obj = fn_8009F3C4(-1, 0x6B707, 0xB, (s16)(e->count1A2 % 3), 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[(s16)(e->count1A2 % 3)], 0x100511, 0xFF, 0);
                if (obj != NULL) {
                    fn_8018B6EC(obj, 0);
                    if (++e->count1A2 > 1) {
                        e->count1A2 = 0;
                        e->step1A0++;
                    }
                }
            }
            break;
        case 3:
            if (fn_8009F844(0xB) == NULL) {
                e->step1A0++;
            }
            break;
        case 4:
            if (fn_8009F76C(0xC) <= 1) {
                obj = fn_8009F3C4(-1, 0x6B707, 0xC, (s16)(e->count1A2 % 3), 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[(s16)(e->count1A2 % 3)], 0x100511, 0xFF, 0);
                if (obj != NULL) {
                    fn_8018B6EC(obj, 0);
                    if (++e->count1A2 > 1) {
                        e->count1A2 = 0;
                        e->step1A0++;
                    }
                }
            }
            break;
        case 5:
            if (fn_8009F844(0xC) == NULL) {
                e->step1A0++;
            }
            break;
        case 6:
            if (fn_8009F76C(0xF) <= 2) {
                obj = fn_8009F3C4(-1, 0x6B707, 0xF, (s16)(e->count1A2 % 3), 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[(s16)(e->count1A2 % 3)], 0x100511, 0xFF, 0);
                if (obj != NULL) {
                    fn_8018B6EC(obj, 0);
                    if (++e->count1A2 > 2) {
                        e->count1A2 = 0;
                        e->step1A0++;
                    }
                }
            }
            break;
        case 7:
            if (fn_8009F844(0xF) == NULL) {
                e->step1A0++;
            }
            break;
        case 8:
            e->done204 = 1;
            e->step1A0++;
            break;
        }
    }
}

void fn_8017F504(StageCtl *e) {
    GameVec3 left = {0.0f, -200.0f, -340.0f};
    GameVec3 right = {0.0f, -200.0f, 340.0f};
    GameEntity *player = &lbl_802C6280;
    GameEntity *lift = e->objs[0];
    GameEntity *other = e->objs[1];
    GameEntity *first;
    GameEntity *second;

    switch (e->state) {
    case 0:
        if (GAME_WORDS->flags144 & 0x40000000) {
            if (GAME_WORDS->flags144 & 0x20000000) {
                e->objs[1] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xA2, 0, 0xFF, 0.0f, 0.0f, 1791.0f, 20265.0f, 0x4202, 0);
                fn_8019CF9C(e);
                break;
            }
            fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 6, 0.0f, 0.0f, 1300.0f, 14300.0f, 0x202, 0xFF, 0);
            fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 6, 0.0f, 0.0f, 1300.0f, 15000.0f, 0x202, 0xFF, 0);
            fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 7, 0.0f, 0.0f, 1300.0f, 15600.0f, 0x202, 0xFF, 0);
            e->objs[0] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0x20, 1, 8, 0.0f, 0.0f, 700.0f, 13745.0f, 0x202, 0);
            e->objs[1] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xA2, 0, 0xFF, 0.0f, 0.0f, 1791.0f, 20265.0f, 0x4202, 0);
            e->state++;
        }
        break;
    case 1:
        switch (e->sub) {
        case 0:
            if (lbl_803381B0->flagsAB0 & 0x400000) {
                fn_8018B180(0x1F, 1);
                fn_80129D10(1, 4);
                lift->state91 = 1;
                lift->valueA8 = 10.0f;
                fn_800D7704(left, right, 1, 1);
                first = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC70 * 0xA88);
                first->flags8C &= ~0x40000;
                fn_800EA618(&first->unk250, PTRAT(lift, 0x808), 0);
                first->state95 = 1;
                PTRAT(first, 0x808) = lift;
                second = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC6C * 0xA88);
                second->flags8C &= ~0x40000;
                fn_800EA618(&second->unk250, PTRAT(lift, 0x808), 0);
                e->sub++;
            }
            break;
        case 1:
            if (lift->position184.z > 15900.0f) {
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 7, 0.0f, 0.0f, 1660.0f, 16430.0f, 0x202, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 7, 0.0f, 0.0f, 1920.0f, 17040.0f, 0x202, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 8, 0.0f, 0.0f, 2170.0f, 17630.0f, 0x202, 0xFF, 0);
                fn_8018B180(1, 1);
                e->sub++;
            }
            break;
        case 2:
            fn_8017FE64(e, 0);
            break;
        case 3:
            e->sub++;
            break;
        case 4:
            if (lift->position184.z > 18200.0f) {
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 8, 0.0f, 0.0f, 2150.0f, 19500.0f, 0x202, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B747, 0xDC, 1, 8, 0.0f, 0.0f, 2150.0f, 20000.0f, 0x202, 0xFF, 0);
                fn_8018B180(0x80, 1);
                e->sub++;
            }
            break;
        case 5:
            fn_8017FE64(e, 1);
            break;
        case 6:
            if (lift->position184.z > 19650.0f) {
                second = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC6C * 0xA88);
                if (second != NULL && second->state94 == 0x5A) {
                    fn_8019CD98((s32)PTRAT(second, 0x780));
                    fn_8019C7CC(second);
                }
                lift->flags8C &= ~0x8000;
                lift->state91 = 0;
                fn_80129D10(1, 7);
                e->sub++;
            }
            break;
        case 7:
            if (e->done204 != 0) {
                e->state++;
            }
            break;
        }
        if (e->sub != 0) {
            fn_8017FBA4(e);
        }
        if ((u32)(e->sub - 1) <= 5) {
            fn_8017FE10(lift->position184.z - 340.0f, lift->position184.z + 340.0f);
        }
        break;
    case 2:
        if (GAME_WORDS->flags144 & 0x20000000) {
            if (player->position184.z < other->position184.z) {
                other->state91 = 1;
            }
            if (player->position184.z > other->position184.z + 50.0f) {
                other->state91 = 4;
            }
        }
        if (GAME_WORDS->bitsA90[other->state95 >> 5] & (0x80000000 >> (other->state95 & 0x1F))) {
            fn_800D79D8();
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_8017FBA4(StageCtl *e) {
    GameEntity *lift = e->objs[0];
    GameEntity *base = PTRAT(lift, 0x808);
    f32 lanes[3] = {lift->position184.z + 240.0f, lift->position184.z, lift->position184.z - 240.0f};
    GameEntity *first;
    GameEntity *second = NULL;

    if (e->step1A0 == 0) {
        if (fn_8009F76C(0xD) <= 0) {
            if (e->count1A2 == 2) {
                if ((s8)*((u8 *)lbl_803381B0 + 0xF1) > 1) {
                    first = fn_8009F3C4(-1, 0x6B707, 0xD, 2, 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[0], 0x102511, 0xFF, 0);
                    second = fn_8009F3C4(-1, 0x6B707, 0xD, 2, 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[2], 0x100511, 0xFF, 0);
                } else {
                    first = fn_8009F3C4(-1, 0x6B707, 0xD, (s16)(e->count1A2 % 3), 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[(s16)(e->count1A2 % 3)], 0x102511, 0xFF, 0);
                }
            } else {
                first = fn_8009F3C4(-1, 0x6B707, 0xD, (s16)(e->count1A2 % 3), 0xFF, 0.0f, 0.0f, base->transform.position.y + 50.0f, lanes[(s16)(e->count1A2 % 3)], 0x100511, 0xFF, 0);
            }
            if (second != NULL) {
                fn_8018B6EC(second, 0);
            }
            if (first != NULL) {
                fn_8018B6EC(first, 0);
                if (++e->count1A2 > 2) {
                    e->done204 = 1;
                    e->count1A2 = 0;
                    e->step1A0++;
                }
            }
        }
    }
}

void fn_8017FE10(f32 from, f32 to) {
    GameEntity *actor;
    void *handle;

    actor = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC70 * 0xA88);
    if (actor != NULL) {
        handle = PTRAT(actor, 0x780);
        if (handle != NULL) {
            F32AT(handle, 4) = from;
        }
    }
    actor = (GameEntity *)(GAME_WORDS->actors8 + GAME_WORDS->indexC6C * 0xA88);
    if (actor != NULL) {
        handle = PTRAT(actor, 0x780);
        if (handle != NULL) {
            F32AT(handle, 4) = to;
        }
    }
}

void fn_8017FE64(StageCtl *e, s32 which) {
    GameEntity *obj = e->objs[0];
    f32 dt = lbl_803381B0->value52484;

    switch (e->sub92) {
    case 0:
        lbl_803381B0->flagsA78 |= 0x800000;
        fn_800050EC(0, 1, 1);
        GAME_WORDS->value1BA8 = -120.0f;
        GAME_WORDS->value1BAC = -100.0f;
        GAME_WORDS->value1BB4 = -200.0f;
        GAME_WORDS->value1BC0 = -0.95f;
        GAME_WORDS->value1BC8 = 250.0f;
        e->valueA4 = 0.0f;
        e->sub92++;
        break;
    case 1:
        e->valueA4 += dt;
        if (lbl_803381B0->flagsAA4 & 0x8000000) {
            e->valueA4 = e->valueA4 + dt + dt;
        }
        if (e->valueA4 > 60.0f) {
            if (which == 0) {
                fn_800E348C(obj, 1, 0, 2, 0);
            } else {
                fn_800E348C(obj, 3, 0, 2, 0);
            }
            e->valueA4 = 0.0f;
            fn_80129D10(1, 6);
            e->sub92++;
        }
        break;
    case 2:
        e->valueA4 += dt;
        if (lbl_803381B0->flagsAA4 & 0x8000000) {
            e->valueA4 = e->valueA4 + dt + dt;
        }
        if (e->valueA4 > 60.0f) {
            fn_80003568();
            fn_800050EC(0, 2, 1);
            fn_800FE8C0(e, e->state, ++e->sub);
        }
        break;
    }
}

void fn_80180030(StageCtl *e) {
    GameVec3 center = {0.0f, 0.0f, 21300.0f};
    GameVec3 radius = {0.0f, 3000.0f, 3000.0f};

    switch (e->sub) {
    case 0:
        if (GAME_WORDS->flags144 & 0x20000000) {
            if (e->objs[0] == NULL) {
                e->objs[0] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xB3, 2, 0xFF, 0.0f, 0.0f, 3250.0f, 21350.0f, 0x202, 0);
            }
            if (e->objs[1] == NULL) {
                e->objs[1] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xB3, 2, 0xFF, 0.0f, 0.0f, 4760.0f, 21350.0f, 0x202, 0);
            }
            if (e->objs[2] == NULL) {
                e->objs[2] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xB3, 2, 0xFF, 0.0f, 0.0f, 6260.0f, 21350.0f, 0x202, 0);
            }
            if (e->objs[3] == NULL) {
                e->objs[3] = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xB3, 2, 0xFF, 0.0f, 0.0f, 7720.0f, 21350.0f, 0x202, 0);
            }
            if (GAME_WORDS->flags144 & 0x200000) {
                e->fade = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                e->step1A0 = 3;
                e->sub = 7;
            } else if (GAME_WORDS->flags144 & 0x800000) {
                e->fade = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                e->step1A0 = 3;
                e->sub = 7;
            } else if (GAME_WORDS->flags144 & 0x2000000) {
                e->fade = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                e->step1A0 = 2;
                e->sub = 5;
            } else if (GAME_WORDS->flags144 & 0x8000000) {
                e->fade = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                e->step1A0 = 1;
                e->sub = 3;
            } else if (lbl_803381B0->flagsAB0 & 0x100000) {
                e->sub++;
                e->fade = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
            }
        }
        break;
    case 1:
        if (GAME_WORDS->flags144 & 0x8000000) {
            fn_80180668(e, 2);
            fn_8018B180(0x200, 1);
        } else if (GAME_WORDS->flagsC60 & 0x10000000) {
            center.y = 2300.0f;
            fn_80193028(lbl_802C6280.position184, center, radius, 0);
        }
        break;
    case 2:
        if (lbl_803381B0->flagsAB0 & 0x80000) {
            fn_80180668(e, 1);
            if (e->sub == 3) {
                e->step1A0++;
            }
        }
        break;
    case 3:
        fn_8018B180(0x200, 1);
        if (GAME_WORDS->flags144 & 0x2000000) {
            fn_80180668(e, 2);
            fn_8018B180(0x400, 1);
        } else if (GAME_WORDS->flagsC60 & 0x4000000) {
            center.y = 3800.0f;
            fn_80193028(lbl_802C6280.position184, center, radius, 0);
        }
        break;
    case 4:
        if (lbl_803381B0->flagsAB0 & 0x40000) {
            fn_80180668(e, 1);
            if (e->sub == 5) {
                e->step1A0++;
            }
        }
        break;
    case 5:
        fn_8018B180(0x400, 1);
        if (GAME_WORDS->flags144 & 0x800000) {
            fn_80180668(e, 2);
            fn_8018B180(0x800, 1);
        } else if (GAME_WORDS->flagsC60 & 0x1000000) {
            center.y = 5400.0f;
            fn_80193028(lbl_802C6280.position184, center, radius, 0);
        }
        break;
    case 6:
        if (lbl_803381B0->flagsAB0 & 0x20000) {
            fn_80180668(e, 1);
            if (e->sub == 7) {
                e->step1A0++;
            }
        }
        break;
    case 7:
        fn_8018B180(0x800, 1);
        if (GAME_WORDS->flags144 & 0x200000) {
            fn_80180668(e, 2);
            fn_8018B180(0x1000, 1);
        } else if (GAME_WORDS->flagsC60 & 0x400000) {
            center.y = 6900.0f;
            fn_80193028(lbl_802C6280.position184, center, radius, 0);
        }
        break;
    }
    fn_80192EDC(&lbl_802C6280, 60, 0);
}

void fn_80180668(StageCtl *e, s32 mode) {
    GameEntity *gate = e->objs[e->step1A0];
    f32 dt = lbl_803381B0->value52484;

    if (!(lbl_803381B0->flagsA70 & 0x8000)) {
        switch (e->sub92) {
        case 0:
            if (mode == 2) {
                e->valueA4 += dt;
                if (e->valueA4 > 60.0f) {
                    e->valueA4 = 0.0f;
                    e->sub92++;
                }
                break;
            }
            e->sub92++;
        case 1:
            fn_8018A344(3, 1);
            fn_8009FEC0(0xB3, 4, 6);
            fn_8009FEC0(0xF1, 4, 6);
            fn_8009FEC0(0xF2, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            if (mode == 2) {
                fn_800E2A5C(e->fade);
                fn_800E28FC(0x14000000, 0x44355260, 0, 80, 0);
            }
            if (mode == 1) {
                fn_80004FF8(gate->transform.position.x, gate->transform.position.y + 50.0f, gate->transform.position.z + 600.0f, -0.45f, 4.82f, 720.0f);
            }
            if (mode == 2) {
                fn_80004FF8(gate->transform.position.x, gate->transform.position.y, gate->transform.position.z, 0.67f, 5.1f, 780.0f);
            }
            e->sub92++;
            break;
        case 2:
            if (mode == 1) {
                fn_800F5528(gate, 1, 15.0f);
            }
            if (mode == 2) {
                fn_800F5528(gate, 2, 5.0f);
            }
            e->timer = 0;
            e->sub92++;
            break;
        case 3:
            if (*(s16 *)((u8 *)gate + 0x7C4) == mode) {
                e->sub92++;
            }
            break;
        case 4:
            if (mode == 1) {
                e->fade = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
            }
            fn_8018A744(e, 0);
            fn_800FE8C0(e, e->state, ++e->sub);
            break;
        }
    }
}

void fn_80180900(StageCtl *e) {
    switch (e->state) {
    case 0:
        if (GAME_WORDS->flags13C & 0x4000) {
            fn_8019CF9C(e);
            break;
        }
        fn_8018A344(3, 1);
        lbl_803381B0->flagsA8C |= 0x2000000;
        e->state++;
        break;
    case 1:
        switch (e->sub) {
        case 0:
            fn_800050EC(0, 0, 1);
            fn_80004FF8(57.0f, 2750.0f, 18669.0f, 0.15f, 4.29f, 560.0f);
            lbl_803381B0->value1BFC = 0.2f;
            lbl_803381B0->value1C00 = 0.2f;
            lbl_803381B0->flagsA78 |= 0x8000000;
            e->sub++;
            break;
        case 1:
            if (++e->timerA0 > 60) {
                e->sub++;
                e->timerA0 = 0;
            }
            break;
        case 2:
            if (++e->timerA0 > 120) {
                e->state++;
            }
            break;
        }
        break;
    case 2:
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_80180AA0(StageCtl *e) {
    fn_8018D1FC(e, 0x1C, lbl_80248EF0, lbl_80248E10, 0);
}

void fn_80180AD8(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_80249048, lbl_80249040, 1);
}

void fn_80180B10(void) {
}
