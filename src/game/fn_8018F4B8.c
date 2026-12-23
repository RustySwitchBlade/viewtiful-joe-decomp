#include "game.h"

#define PI 3.14159274f

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[4];
    s16 valueA2;
    f32 valueA4;
    u8 padA8[0xB0 - 0xA8];
    f32 valueB0;
    u8 padB4[0xD8 - 0xB4];
    struct Actor *objD8;
    struct Actor *objDC;
} Ctl;

/* The entity fields this file touches, by offset. */
typedef struct Actor {
    u8 pad0[0x78];
    f32 value78;
    f32 value7C;
    f32 scale80;
    u8 pad84[8];
    u32 flags8C;
    u32 word90;  /* kind << 24 | state << 16 */
    u8 pad94[0xA0 - 0x94];
    s16 valueA0;
    u8 padA2[0x184 - 0xA2];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 vector19C;
    u8 pad1A8[0x214 - 0x1A8];
    f32 value214;
    u8 pad218[0x2BF - 0x218];
    u8 value2BF;
    u8 pad2C0[0x2D4 - 0x2C0];
    f32 referenceY;
    u8 pad2D8[0x790 - 0x2D8];
    u32 flags790;
    s8 group794;
    u8 pad795[0xA14 - 0x795];
    u32 flagsA14;
    u8 padA18[0xB38 - 0xA18];
    u8 blockB38[0x1060 - 0xB38];
    struct Actor *links1060[3];
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A world-object slot at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x144];
    u32 bits144[12];
    u8 pad174[0xC5C - 0x174];
    u32 bitsC5C[12];
    union {
        u32 word; /* kind << 24 | sub << 16 */
        struct {
            s8 kind, sub, b2, b3;
        } b;
    } wC8C;
    u8 padC90[0x19E8 - 0xC90];
    GameVec3 position19E8;
    u8 pad19F4[0x1B00 - 0x19F4];
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0xDF20 - 0x1B0C];
    Marker markerDF20;
    u8 padDF30[0x52440 - 0xDF30];
    u16 value52440;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define GAME lbl_803381B0
#define GW GAME_WORDS
#define STAGE (GW->wC8C.word & 0xFFFF0000)

/* The words of a world object from 0x114 on. */
typedef struct {
    f32 value0;
    u32 flags4;
    f32 value8;
} Tail114;

extern u32 lbl_8026E958[];

s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8009F65C(s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
Actor *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_8018A634(Actor *, s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, s32, GameVec3 *, GameVec3 *, s32);
void PSMTXRotRad(void *, s32, f32);
void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
void fn_800050EC(s32, s32, s32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
s32 fn_80129E1C(Actor *, s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80096E88(Actor *, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A4FC(s32, s32);
void fn_8018AA64(Actor *, s32);
void fn_800FE8D8(Actor *, s32, s32, s32, s32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_800FE8C0(Actor *, s32, s32);
void fn_8018AB50(Actor *, f32, f32, f32, s32);
void fn_8012A78C(void *);
void fn_8012A548(s32, s32);
s32 fn_8012A584(s32, s32);
void fn_8018A744(Ctl *, s32);
u32 fn_8019D630(void);
s32 fn_80129D10(s32, u16);
void fn_80097028(Actor *);
s32 fn_8009F7C4(s32);
void fn_8012A0E4(s32, s32);
void fn_800970B0(Actor *);
void fn_800F6B54(Actor *, s32);

s32 fn_8018F740(Ctl *e, f32 x, f32 y, s32 mark, f32 rotation, s32 owner, s32 count);
s32 fn_80190690(Ctl *e);
s32 fn_801908C8(Ctl *e, s32 set);

/* Creates one effect at position, of a random kind out of three, and calls fn_80129D10 with a random id out of five. */
void fn_8018F4B8(s32 unused, GameVec3 *position, f32 size, f32 speed, s32 color, f32 value)
{
    s32 kinds[3] = {0x286, 0x287, 0x288};
    s32 sounds[5] = {0x32, 0x33, 0x34, 0x35, 0x36};
    GameWorldObject *effect;
    Tail114 *tail;

    effect = fn_800C513C(kinds[(u8)(fn_8019D630() % 3)], 0, position);
    if (effect != NULL) {
        fn_800C52FC(effect, 0, color, 0xFF, 0, 0.98f, size, speed, 0.0f);
        effect->vector58.y = 5.0f;
        if (fn_8019D630() & 1) {
            effect->flagsD0 |= 4;
        }
        tail = (Tail114 *)&effect->vector114;
        tail->flags4 |= 3;
        tail->value8 = value;
    }
    fn_80129D10(1, sounds[(u8)(fn_8019D630() % 5)]);
}

/* Runs fn_8018F740, fn_80190690 and fn_801908C8 one after the other (state91). Returns 1 when all three are over, or
   at once if bit `mark` of Game+0x144 is set. */
s32 fn_8018F640(Ctl *e, s32 mark, s32 owner, s32 count, s32 set, f32 x, f32 y, f32 rotation)
{
    if (mark != -1 && (GW->bits144[mark >> 5] & (0x80000000 >> (mark & 0x1F)))) {
        return 1;
    }
    switch (e->state91) {
    case 0:
        if (fn_8018F740(e, x, y, mark, rotation, owner, count) != 0) {
            e->state92 = 0;
            e->state91++;
        }
        break;
    case 1:
        if (fn_80190690(e) != 0) {
            e->state92 = 0;
            e->state91++;
        }
        break;
    case 2:
        if (fn_801908C8(e, set) != 0) {
            e->state92 = 0;
            e->state91++;
            return 1;
        }
        break;
    }
    return 0;
}

/* An effect at `pos`: one of fn_8018F4B8's three kinds on stage 0x0201, kind 0x128 elsewhere. */
#define SPARKLE(speed, kind)                                                      \
    if (STAGE == 0x02010000) {                                                    \
        fn_8018F4B8(0, &pos, speed, 0.02f, 0xF8, 30000.0f);                       \
    } else {                                                                      \
        o = fn_800C513C(0x128, 0, &pos);                                          \
        if (o != NULL) {                                                          \
            fn_800C52FC(o, 0x8000, 0xF0, kind, 1, 0.96f, scale * 3.0f, 0.06f, 0.0f); \
        }                                                                         \
    }

/* A boss's entrance: the boss and its stand are spawned at the given place, the camera
   swings around them, the sparkles and the name call play, and the player is set up for the
   fight. Returns 1 when the entrance is over. */
s32 fn_8018F740(Ctl *e, f32 x, f32 y, s32 mark, f32 rotation, s32 owner, s32 count) {
    GameVec3 pos;
    GameVec3 out;
    GameVec3 out2;
    GameVec3 v;
    f32 mtx[3][4];
    Actor *a = e->objD8;
    Actor *b = e->objDC;
    Actor *p = PLAYER;
    Marker *marker = &GW->markerDF20;
    s32 counts[10] = {9, 6, 6, 7, 9, 4, 8, 8, 8, 8};
    f32 scale;
    f32 ground;
    s16 variant;
    GameWorldObject *o;
    Actor *link;
    s16 i;
    u8 state;

    if (STAGE == 0x01000000) {
        scale = 0.25f;
    } else {
        scale = 1.0f;
    }
    if (STAGE == 0x04000000) {
        ground = 0.0f;
    } else {
        ground = 500.0f;
    }
    variant = STAGE == 0x01000000;
    if (STAGE == 0x01010000) {
        variant = 2;
    }
    if (STAGE == 0x02010000) {
        variant = 2;
    }
    if (STAGE == 0x04000000) {
        variant = 3;
    }
    if (STAGE == 0x06030000) {
        variant = 4;
    }
    if (e->state92 >= 2 && e->state92 <= 0x63 && (lbl_8026E958[0] & 0x10)) {
        fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
        e->state92 = 100;
    }
    state = e->state92;
    switch (state) {
    case 0:
        fn_8009F65C(1);
        GAME->flagsA70 |= 0x01000000;
        e->timer9C = 0;
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 1:
        fn_8018A344(3, 3);
        GAME->flagsA80 |= 0x000C0000;
        fn_8009FEC0(0x89, 3, 6);
        fn_8009FEC0(0xBE, 4, 6);
        fn_8009FEC0(0x14, 3, 6);
        if (STAGE == 0x01000000) {
            fn_8009FEC0(0xC6, 4, 6);
        }
        if (STAGE == 0x04000000) {
            fn_8009FEC0(0xD8, 4, 6);
        }
        if (STAGE == 0) {
            fn_8009FEC0(0x43, 3, 6);
        }
        if (STAGE == 0x01010000) {
            fn_8009FEC0(0x86, 3, 4);
            fn_8009FEC0(0x21, 4, 6);
            fn_800A0094(0x22D, 6);
            fn_800A0094(0x296, 6);
        }
        if (STAGE == 0x02010000) {
            fn_8009FEC0(0xA3, 4, 6);
            fn_8009FEC0(0xDF, 4, 6);
            fn_8009FEC0(0xE0, 4, 6);
            fn_8009FEC0(0xE1, 4, 6);
        }
        if (STAGE == 0x06030000) {
            fn_8009FEC0(0xDC, 3, 4);
            fn_8009FEC0(0x86, 3, 4);
            fn_8009FEC0(0x20, 4, 6);
            fn_8009FEC0(0xA2, 4, 6);
            fn_8009FEC0(0x22, 4, 6);
            fn_800A0094(0x22D, 6);
            fn_800A0094(0x296, 6);
        }
        e->valueB0 = x;
        pos.x = 0.0f;
        pos.y = x + ground;
        pos.z = y;
        a = fn_8009F3C4(-1, 0x6B747, 0x89, 0, 0.0f, owner, 0.0f, pos.y, y, 0x20202, 0xFF, 0);
        e->objD8 = a;
        if (a != NULL) {
            a->valueA0 = count;
            a->flagsA14 |= 0x00400000;
            a->scale80 = a->value7C = a->value78 = scale;
        }
        b = fn_8009F3C4(-1, 0x6B747, 0x14, variant, rotation, owner, pos.x, pos.y, pos.z, 0x110201, 0xFF, 0);
        e->objDC = b;
        fn_8018A634(b, 1);
        b->flags8C &= ~0x6;
        fn_800067D0(a->group794, 0x80000, &pos, NULL, 0, &out, &out2, 0);
        v.x = -223.15f;
        v.y = 100.0f;
        v.z = -317.66f;
        PSMTXRotRad(mtx, 'y', out2.y);
        PSMTXMultVec(mtx, &v, &v);
        fn_800050EC(0, 0, 0);
        fn_80005078(out.x, out.y + 50.0f, out.z, out.x + v.x, e->valueB0 + v.y, out.z + v.z);
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        fn_80005078(a->vector19C.x, a->vector19C.y + scale * 50.0f, a->vector19C.z, GW->position19E8.x, GW->position19E8.y, GW->position19E8.z);
        GAME->value1BFC = 0.2f;
        GAME->value1C00 = 0.2f;
        a->position184.y -= 15.0f;
        if (a->position184.y <= e->valueB0) {
            a->position184.y = e->valueB0;
            fn_80129E1C(a, 5, 0);
            if (STAGE != 0x06030000) {
                pos.x = a->vector19C.x + scale * 100.0f;
                pos.y = a->vector19C.y + scale * 50.0f;
                pos.z = a->vector19C.z;
                SPARKLE(30.0f, 0x10)
                pos.x = a->vector19C.x - scale * 100.0f;
                pos.y = a->vector19C.y + scale * 50.0f;
                pos.z = a->vector19C.z;
                SPARKLE(10.0f, 0x10)
                pos.x = a->vector19C.x;
                pos.y = a->vector19C.y + scale * 50.0f;
                pos.z = a->vector19C.z + scale * 100.0f;
                SPARKLE(50.0f, 0x10)
                pos.x = a->vector19C.x;
                pos.y = a->vector19C.y + scale * 50.0f;
                pos.z = a->vector19C.z - scale * 100.0f;
                SPARKLE(100.0f, 8)
            }
            fn_80005378(2, 0x14, 5.0f);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        if (e->valueA4++ > 2.0f) {
            a->flagsA14 |= 0x54000000;
            e->valueA2 = 9;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(a->vector19C.x, a->vector19C.y + scale * 130.0f, a->vector19C.z, 0.0f, a->value214 + 4.68f, 280.0f);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 4:
        if (e->valueA4++ > 30.0f && (a->word90 & 0xFFFF0000) == 0x01010000) {
            fn_80096E88(a, e->valueA2);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 5:
        if (e->valueA4++ > 20.0f) {
            fn_80096E88(a, e->valueA2);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 6:
        if (e->valueA4++ > 20.0f) {
            fn_80096E88(a, e->valueA2);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 7:
        if (++e->valueA4 > 30.0f) {
            v.x = -560.0f;
            v.y = 100.0f;
            v.z = 0.0f;
            PSMTXRotRad(mtx, 'y', p->value214);
            PSMTXMultVec(mtx, &v, &v);
            fn_800050EC(0, 0, 1);
            fn_80005078(a->vector19C.x, a->vector19C.y + scale * 150.0f, a->vector19C.z, a->vector19C.x + v.x, e->valueB0 + v.y * scale, a->vector19C.z + v.z);
            fn_8012A1C0(0);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 8:
        if (e->valueA4++ < 30.0f) {
            return 0;
        }
        if (fn_8012A200(0) != 0) {
            fn_8012A4FC(0, counts[GW->wC8C.b.kind]);
            b->position184.x = a->position184.x;
            b->position184.y = a->position184.y + scale * 200.0f;
            b->position184.z = a->position184.z;
            b->referenceY = b->position184.y;
            fn_8018AA64(b, 0);
            fn_800FE8D8(b, 1, 9, 4, 0);
            b->flags8C |= 6;
            fn_80129E1C(b, 0x35, 0);
            marker->flags |= 1;
            fn_8019D768(b->vector19C, &marker->position);
            GAME->flagsA98 |= 0x100;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 9:
        fn_8019D768(b->vector19C, &marker->position);
        fn_800050EC(0, 0, 1);
        fn_80005078(b->vector19C.x, b->vector19C.y + 50.0f, b->vector19C.z, GW->cameraPos1B00.x, GW->cameraPos1B00.y, GW->cameraPos1B00.z);
        GAME->value1BFC = 0.3f;
        GAME->value1C00 = 0.3f;
        if ((s32)e->valueA4 == 30) {
            fn_80129E1C(b, 0x35, 0);
        }
        if (e->valueA4++ > 60.0f) {
            e->state92 = 0xC8;
        }
        break;
    case 100:
        fn_800FE8C0(a, 1, 0);
        fn_8018AB50(a, e->valueB0, y, 0.0f, 0);
        fn_8012A78C(a->blockB38);
        a->value2BF = 0;
        a->flags8C |= 0x00800000;
        a->flagsA14 |= 0x50000000;
        a->flagsA14 &= ~0x00400000;
        a->flagsA14 &= ~0x08000000;
        for (i = 0; i <= 2; i++) {
            link = a->links1060[i];
            link->valueA0 = 9;
            fn_800FE8C0(link, 1, 4);
        }
        fn_8012A548(0, counts[GW->wC8C.b.kind]);
        e->state92++;
        break;
    case 101:
        if (fn_8012A584(0, counts[GW->wC8C.b.kind]) != 0) {
            fn_8018AB50(b, e->valueB0 + 300.0f, y - 200.0f, PI, 1);
            fn_8012A4FC(0, counts[GW->wC8C.b.kind]);
            e->state92 = 0xC8;
            e->valueA4 = 0.0f;
        }
        break;
    case 200:
        if (mark != -1) {
            GW->bitsC5C[mark >> 5] |= 0x80000000 >> (mark & 0x1F);
        }
        fn_8018A744(e, 0);
        return 1;
    }
    return 0;
}

/* Waits for one of three bits in Game+0xAAC, then passes valueA2 (12 or 10, by one of the bits) to fn_80096E88 three
   times, some frames apart. Returns 1 if none of the bits is set and fn_8009F7C4(0x14) is not 0. */
s32 fn_80190690(Ctl *e)
{
    Actor *a = e->objD8;

    switch (e->state92) {
    case 0:
        if (GAME->flagsAAC & 0x03800000) {
            s16 *value = &e->valueA2; /* matching aid: a store through it stays before the next load of GAME */

            fn_80097028(a);
            a->flagsA14 |= 0x5C000000;
            fn_80129E1C(a, 3, 0);
            *value = 10; /* repeated below: the second store is what keeps 10 in its own register */
            if (!(GAME->flagsAAC & 0x00800000)) {
                *value = 10;
            } else {
                *value = 12;
            }
            GAME->flagsAAC &= ~0x03800000;
            e->valueA4 = 0.0f;
            e->state92++;
            return 0;
        }
        if (fn_8009F7C4(0x14) != 0) {
            return 1;
        }
        break;
    case 1:
        if ((a->word90 & 0xFFFF0000) == 0x01010000) {
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        if (e->valueA4++ > 30.0f) {
            fn_80096E88(a, e->valueA2);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        if (e->valueA4++ > 20.0f) {
            fn_80096E88(a, e->valueA2);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 4:
        if (e->valueA4++ > 20.0f) {
            fn_80096E88(a, e->valueA2);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 5:
        if ((a->word90 & 0xFFFF0000) == 0x01000000) {
            e->valueA4 = 0.0f;
            e->state92 = 0;
        }
        break;
    }
    return 0;
}

/* Four steps (state92); `set` is passed on to fn_800F6B54 for each of the three links of objD8.
   Returns 1 when they are over. */
s32 fn_801908C8(Ctl *e, s32 set) {
    Actor *a = e->objD8;
    s16 i;

    switch (e->state92) {
    case 0:
        fn_8012A1C0(0);
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 1:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, GW->value52440);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        if (a->flags790 & 0x40000) {
            a->flags790 &= ~0x40000;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        fn_800970B0(a);
        for (i = 0; i < 3; i++) {
            fn_800F6B54(a->links1060[i], set);
        }
        a->flagsA14 = (a->flagsA14 & ~0x10000000) | 0x45000000;
        e->valueA2 = -1;
        e->state92++;
        return 1;
    }
    return 0;
}
