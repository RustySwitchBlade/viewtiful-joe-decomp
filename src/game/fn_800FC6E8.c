/* fn_800FBCA4 to fn_800FC6E8 (UpdateVfxPowers): one file. Their pools run back to back from
   0x80202ED0, and fn_800FBEAC's holds doubles, so it cannot start at 0x80202EF4 on its own.
   UpdateVfxPowers handles the player's VFX powers: slow, mach speed and zoom in, with their
   start and stop conditions, the power meter's drain and refill, and the sound and screen
   cues around them. Its pool is 0x80202F7C..0x80202FA8; the six words after it are the pool
   of a function the linker stripped. */
#include "game.h"
#include "game_entity.h"
#include "game_math.h"

/* The player fields this file touches, by offset. */
typedef struct {
    u8 pad0[0x90];
    union {
        u32 word; /* compared as kind << 24 | state << 16 */
        struct {
            u8 kind, state, b2, b3;
        } b;
    } w90, w94;
    u8 pad98[0x250 - 0x98];
    u32 unk250;
    u8 pad254[0x2AC - 0x254];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    u8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[0x794 - 0x2C0];
    u8 group794;
    u8 pad795[0x10E4 - 0x795];
    u8 value10E4;
    u8 pad10E5[0x1110 - 0x10E5];
    u16 counter1110;
    u8 pad1112[0x112A - 0x1112];
    s16 vfxReserve;   /* 0x112A: gauge above its length (from the code; a guess) */
    u8 pad112C[0x28A8 - 0x112C];
    f32 value28A8;
    s16 value28AC;
    u8 value28AE;
    u8 pad28AF[0x28F6 - 0x28AF];
    u16 value28F6;
    u8 pad28F8[0x28FF - 0x28F8];
    u8 value28FF;
} Player;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xE0];
    s16 vfxGauge;       /* 0xE0: the VFX gauge (seen while Slow drains it) */
    s16 vfxGaugeLength; /* 0xE2: its length, 500 on a new game */
    u8 padE4[4];
    u8 valueE8;
    u8 padE9[0xF4 - 0xE9];
    s32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 value160;
    u8 pad161[0xDFF0 - 0x161];
    u8 flagDFF0;
    u8 padDFF1[5];
    u8 flagDFF6;
    u8 padDFF7[5];
    u8 flagDFFC;
    u8 padDFFD[0x5244C - 0xDFFD];
    u8 value5244C;  /* the previous mode */
    u8 value5244D;  /* a countdown */
    u8 mode5244E;   /* the VFX power in effect */
    u8 pad5244F[4];
    u8 value52453;
    u8 pad52454[2];
    s16 value52456;
    s16 value52458;
    u8 pad5245A[0x5246A - 0x5245A];
    s16 value5246A;
    u8 pad5246C[0x52478 - 0x5246C];
    f32 value52478;
    f32 value5247C;
    f32 value52480;
    f32 value52484;
    u8 pad52488[0x524AC - 0x52488];
    u32 value524AC;
    u32 flags524B0;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[4];
    u8 triggerLeft;
    u8 triggerRight;
    u8 pad6[0x14 - 0x6];
    u32 held;
    u32 pressed;
} PadState;
extern PadState lbl_8026E940;

/* The 0x38-byte entries of lbl_802230B8. */
typedef struct {
    u8 value0;
    u8 pad1[0x15];
    u8 value16;
    u8 pad17[0x38 - 0x17];
} Entry;
extern Entry lbl_802230B8[];

void fn_800FC564(s32);
s32 fn_80129D10(s32, s32);
void fn_800FC5E0(s32);
void fn_800FA434(void);
void fn_800FA4D4(Player *, s32);
f32 fn_800E9F74(f32 value, s32 mode);
void *fn_800F47C8(int a, int b, int c, int d, f32 x, f32 y, int e, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void *, Player *, int);
s32 fn_80192A6C(void);
u32 fn_8019D630(void);

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8019CAC0(void *);
void *fn_800C503C(s32, s32, s32, s32);
u8 *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_8010EC3C(u8 *icon, s32 row);

void fn_800FBCA4(u8 *obj)
{
    u32 i;
    u8 *p;
    u8 **slot;
    i = 0;
    slot = (u8 **)(obj + 0x834);
    do {
        if (*slot) {
            fn_8019CAC0(*slot);
        }
        p = *slot++ = fn_800C503C(0x11C, 4, AT(s32, obj, 0x84), i);
        if (p) {
            if (i == 4) {
                AT(f32, p, 0x40) = 0.0f;
                AT(f32, p, 0x44) = 20.0f;
                AT(f32, p, 0x48) = 0.0f;
                AT(f32, p, 0x98) = 2.5f;
            } else if (i == 1) {
                AT(f32, p, 0x98) = 2.4f;
            } else {
                AT(f32, p, 0x98) = 1.3f;
            }
        }
        i++;
    } while (i <= 19);
}

void fn_800FBD98(void *arg0) {
    s32 *var_r31;
    u32 var_r30;
    void *temp_r3;

    var_r30 = 0U;
    __asm__ volatile("" ::: "memory");
    var_r31 = arg0 + 0x834;
    do {
        { s32 temp_value = *var_r31; if (temp_value != 0) {
            fn_8019CAC0(temp_value);
            *var_r31 = 0;
        } }
        var_r30 += 1;
        var_r31 += 1;
    } while (var_r30 <= 0x13U);
    temp_r3 = fn_800C503C(0x11C, 4, (*(s32 *)((u8 *)arg0 + 0x84)), 1);
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0xB4)) = (f32) 255.0f;
        (*(f32 *)((u8 *)temp_r3 + 0xC4)) = (f32) 0.92f;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 15.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) ((*(f32 *)((u8 *)temp_r3 + 0x9C)) - 0.28f);
    }
}

typedef struct Actor1270 {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x1270 - 0x90];
} Actor1270;

typedef struct ActorCursor {
    u8 pad0[0x4];
    Actor1270 *actors4;
    u8 pad8[0x52451 - 0x8];
    u8 cursor;
} ActorCursor;

#define AC ((ActorCursor *)lbl_803381B0)

void fn_800FBE44(void)
{
    s32 i;
    Actor1270 *actor;

    for (i = 0; i < 0x38; i++) {
        AC->cursor++;
        if (AC->cursor > 0x37) {
            AC->cursor = 0;
        }
        actor = &AC->actors4[AC->cursor];
        if ((actor->flags8C & 3) == 3) {
            return;
        }
    }
}

#define P8(o) (*(u8 *)((u8 *)p + (o)))
#define PS8(o) (*(s8 *)((u8 *)p + (o)))
#define P16(o) (*(u16 *)((u8 *)p + (o)))
#define PS16(o) (*(s16 *)((u8 *)p + (o)))
#define P32(o) (*(u32 *)((u8 *)p + (o)))
#define PS32(o) (*(s32 *)((u8 *)p + (o)))
#define PF(o) (*(f32 *)((u8 *)p + (o)))
#define G8(o) (*(u8 *)((u8 *)lbl_803381B0 + (o)))
#define G32(o) (*(u32 *)((u8 *)lbl_803381B0 + (o)))
#define OF(o) (*(f32 *)((u8 *)object + (o)))

void *fn_800C503C(s32, s32, s32, s32);
f32 fn_8019D704(void);
void fn_800FA948(Player *);
void fn_800F9C20(Player *, s32);
void fn_800F97A4(Player *);
void fn_801208B0(s32);
void fn_800F9DD4(s32);
void fn_800FE8C0(Player *, s32, s32);
void fn_800FB054(Player *);
extern u32 lbl_8026E958[];

#define RELEASE()                                                              \
    do {                                                                       \
        fn_80129D10(0, 0x6E);                                                  \
        fn_800F9DD4(100);                                                      \
        fn_800FE8C0(p, 2, 2);                                                  \
        if ((p->w90.word & 0xFFFF0000) == 0x02020000 && *(s16 *)((u8 *)lbl_803381B0 + 0xE4) <= 0) { \
            fn_800FE8C0(p, 3, 0);                                              \
        }                                                                      \
    } while (0)

void fn_800FBEAC(Player *p)
{
    static const s8 shakes[18][2] = {
        {0, 0}, {10, -10}, {-10, 0}, {5, 10}, {0, 0}, {-5, 0}, {0, 5}, {-10, 0}, {0, -5},
        {10, 0}, {0, 0}, {-10, 5}, {-5, 0}, {0, -5}, {-5, -5}, {0, 5}, {-5, 0}, {0, 0},
    };
    f32 dt = GAME_WORDS->value52484;
    void *object;
    s8 n;
    f32 t = 10.0f;

    fn_800FBE44();
    P16(0x28E6) &= 3;
    if (p->value10E4 != 0) {
        G8(0xEC) = 0xFF;
        G8(0xED) = 0xFF;
    } else {
        G8(0xEC) = 3;
        G8(0xED) = 3;
    }
    if (P32(0x7A8) & 0x10000000) {
        if (!(G32(0xA70) & 0x8000000)) {
            P8(0x277) = P16(0x111C) + 0x32;
            P16(0x111C) += 8;
            if (PS16(0x111C) > 0xBE) {
                P16(0x111C) = 0;
            }
            if (PS16(0x111A) <= 0 || --PS16(0x111A) > 0) {
                goto done7A8;
            }
        }
        P32(0x8C) |= 0x700;
        P16(0x111A) = 0;
        P32(0x7A8) &= ~0x10;
        P32(0x8C) &= ~0x10;
        P32(0x7A8) &= ~0x10000000;
        P8(0x277) = 0xFF;
    }
done7A8:
    if (G32(0xA88) & 0x2000000) {
        P32(0x7A8) |= 2;
        PF(0x1100) = 0.7f;
    } else {
        P32(0x7A8) &= ~2;
        PF(0x1100) = 1.0f;
    }
    n = PS8(0x2902);
    if (n >= 0) {
        if (n > 99) {
            P8(0x2900) = (fn_8019D630() & 3) - 3;
            P8(0x2901) = (fn_8019D630() & 3) - 3;
            P8(0x2902) = 0;
        } else {
            P8(0x2900) = shakes[n][0];
            P8(0x2901) = shakes[n][1];
            P8(0x2902)--;
        }
    }
    n = PS8(0x28FE);
    if (n >= 0) {
        if (n > 99) {
            P8(0x28FC) = (fn_8019D630() & 3) - 3;
            P8(0x28FD) = (fn_8019D630() & 3) - 3;
            P8(0x28FE) = 0;
        } else {
            P8(0x28FC) = shakes[n][0];
            P8(0x28FD) = shakes[n][1];
            P8(0x28FE)--;
        }
    }
    if (PF(0x1124) > 0.0f) {
        t = PF(0x1124) - dt;
        P16(0x1128) += (s32)(dt * 10.0f);
        PF(0x1124) = t;
        if (t <= 0.0f) {
            G32(0xF4) &= 0x7FFFFFFF;
            PF(0x1124) = 0.0f;
            fn_80129D10(0, 0x7C);
            object = fn_800C503C(0x1E4, 1, PS32(0x84), 7);
            if (object != 0) {
                *(u32 *)((u8 *)object + 0xD0) |= 0x2000;
                OF(0x98) = 0.1f;
                *((u8 *)object + 0x10B) = 4;
                OF(0xC4) = 0.9f;
                OF(0x88) = 263.671875f;
                *(s16 *)((u8 *)object + 0xD4) = -1;
                OF(0x9C) += 0.3f;
            }
        } else if (t <= 60.0f ? PS16(0x1128) > 299
                   : t <= 120.0f ? PS16(0x1128) > 299
                   : t <= 180.0f ? PS16(0x1128) > 199
                   : t <= 240.0f ? PS16(0x1128) > 199
                   : t <= 300.0f ? PS16(0x1128) > 199
                   : PS16(0x1128) > 99) {
            P16(0x1128) = 0;
            object = fn_800C503C(0x1E4, 1, PS32(0x84), 7);
            if (object != 0) {
                *(u32 *)((u8 *)object + 0xD0) |= 0x2000;
                OF(0x98) = fn_8019D704() * 0.08f + 0.1f;
                *((u8 *)object + 0x10B) = 4;
                OF(0xC4) = 0.9f;
                OF(0x88) = 43.9453125f;
                *(s16 *)((u8 *)object + 0xD4) = -1;
                OF(0x9C) += 0.08f;
                fn_80129D10(0, 0x7B);
            }
        }
    }
    if (p->w94.b.state != 3) {
        fn_800FA948(p);
        fn_800F9C20(p, 0);
        fn_800F97A4(p);
    }
    PF(0x100) = GAME_WORDS->value52478;
    if (PS32(0x110C) > 0) {
        PS32(0x110C) -= (u32)(dt * 10.0f);
        if (PS32(0x110C) <= 0 || p->value10E4 == 0) {
            PS32(0x110C) = 0;
            fn_80129D10(0, 0x48);
            fn_801208B0(PS32(0x7FC));
            PS32(0x7FC) = 0;
            fn_800FBD98(p);
        }
    }
    if (PS16(0x289C) > 0x95F) {
        P16(0x289C) = 0;
        P16(0x289E) = 0;
        goto release;
    }
    t = 10.0f;
    P16(0x289E) -= (s32)(dt * t);
    if (PS16(0x289E) <= 0) {
        P16(0x289C) = 0;
        P16(0x289E) = 0;
    }
    if (PS16(0x28A4) > 0) {
        PF(0x28A0) = 1.0f - P8(0x28A6) * 0.4f;
        if (PF(0x28A0) < 0.0f) {
            PF(0x28A0) = 0.0f;
        }
        if (lbl_8026E958[0] & 0x0F0F000F) {
            P8(0x28A7)++;
        }
        if (P8(0x28A7) <= 11 && P8(0x28A6) != 0) {
            if (--PS16(0x28A4) <= 0) {
                P16(0x28A4) = 0;
                P8(0x28A6) = 0;
                P8(0x28A7) = 0;
                PF(0x28A0) = 1.0f;
            release:
                fn_80129D10(0, 0x6E);
                fn_800F9DD4(100);
                fn_800FE8C0(p, 2, 2);
                if ((p->w90.word & 0xFFFF0000) == 0x02020000 && *(s16 *)((u8 *)lbl_803381B0 + 0xE4) <= 0) {
                    fn_800FE8C0(p, 3, 0);
                }
                return;
            }
        } else {
            P16(0x28A4) = 0;
            P8(0x28A6) = 0;
            PF(0x28A0) = 1.0f;
            P8(0x28A7) = 0;
        }
    } else {
        PF(0x28A0) = 1.0f;
    }
    if (p->w90.b.kind != 0) {
        fn_800FB054(p);
    }
}

void fn_800FC564(s32 amount)
{
    Player *player = (Player *)&lbl_802C6280;
    s32 spill = 0;

    if (AT(u8, lbl_803381B0, 0xF1) == 0) {
        amount /= 2;
    }
    if (amount < 0) {
        amount = 0;
    }
    player->vfxReserve -= amount;
    if (player->vfxReserve < 0) {
        spill = player->vfxReserve;
        player->vfxReserve = 0;
    }
    GAME_WORDS->vfxGauge += spill;
    if (GAME_WORDS->vfxGauge & 0x8000) {
        GAME_WORDS->vfxGauge = 0;
    }
}

void fn_800FC5E0(s32 flag)
{
    GameVec3 position;
    u8 *player = (u8 *)&lbl_802C6280;
    GameWorldObject **icons = (GameWorldObject **)(player + 0xFB8);
    s32 i;

    position.x = 0.0f;
    position.y = -20.0f;
    position.z = 0.0f;
    for (i = 0; i < 3; i++) {
        if (icons[i] != 0) {
            icons[i]->position = position;
            position.x += 256.0f;
        }
    }
    position.x = 0.0f;
    position.y = 468.0f;
    for (i = 0; i < 3; i++) {
        if (icons[3 + i] != 0) {
            icons[3 + i]->position = position;
            position.x += 256.0f;
        }
    }
    player[0x28AE] = flag ? 1 : 2;
}

#define GAME lbl_803381B0
#define GW GAME_WORDS
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define KIND(e) ((e)->w90.word & 0xFFFF0000)
#define SOUND(n) fn_80129D10(0, n)

/* Refill the VFX meter by two, overflow into the gauge, and clamp the gauge. */
#define REFILL()                                                         \
    if (GW->vfxGauge < GW->vfxGaugeLength) {                             \
        if (GW->flagsF4 & 0x1000) {                                    \
            GW->vfxGauge += 2;                                           \
        }                                                                \
        GW->vfxGauge += 2;                                               \
        if (GW->vfxGauge > GW->vfxGaugeLength) {                         \
            e->vfxReserve += GW->vfxGauge - GW->vfxGaugeLength;          \
            GW->vfxGauge = GW->vfxGaugeLength;                           \
        }                                                                \
        if (GW->vfxGauge + e->vfxReserve > 0x5DB) {                      \
            e->vfxReserve = 0x5DC - GW->vfxGauge;                        \
        }                                                                \
        if (e->vfxReserve < 0) {                                         \
            e->vfxReserve = 0;                                           \
        }                                                                \
    }

/* The VFX powers: slow, mach speed and zoom in, their start and stop conditions, the
   power meter's drain and refill, and the sound and screen cues around them. */
void UpdateVfxPowers(Player *e) {
    u8 prev = GW->mode5244E;
    void *o;
    f32 frac;

    if (e->w90.b.kind == 0) {
        return;
    }
    if (GAME->flagsA80 & 0x100) {
        return;
    }
    switch (e->value28AE) {
    case 0:
        break;
    case 1:
        e->value28AC += 4;
        if (e->value28AC > 40) {
            e->value28AE = 0;
            e->value28AC = 40;
        }
        break;
    case 2:
        e->value28AC -= 4;
        if (e->value28AC < 0) {
            e->value28AC = 0;
            e->value28AE = 0;
        }
        break;
    }

    {
        u32 flags = GAME->flagsAA4;
        if (flags & 0x00200000) {
            return;
        }
        GAME->flagsAA4 = flags & ~0x30000000;
        if (!(GAME->flagsA70 & 0x08000000) && GW->flagsF4 >= 0 && (flags & 0x40000000) &&
            !(GAME->flags574 & 0x20000000) && e->counter1110 != 0) {
            fn_800FC564(2);
            e->counter1110 = 0;
        }
    }

    /* Slow. */
    if (GW->value160 == 8 && e->w94.b.state != 2 && e->value10E4 == 0) {
        goto stop_slow;
    }
    if (GW->vfxGauge <= 0 && KIND(e) != 0x01150000 && KIND(e) != 0x011B0000 && KIND(e) != 0x011E0000) {
        goto stop_slow;
    }
    if (KIND(e) == 0x02050000) {
        goto stop_slow;
    }
    if ((GAME->flagsAA4 & 0x08000000) || !(GW->flagsF4 & 2) || e->value10E4 == 0) {
        goto slow_done;
    }
    if ((GAME->flagsA70 & 0x08000000) && !(GAME->flagsA8C & 0x00040000)) {
        goto stop_slow;
    }
    if (lbl_8026E940.triggerLeft > 0x50 || (lbl_8026E940.held & 0x40)) {
        if (e->value28AE != 0) {
            goto slow_done;
        }
        if (!(GAME->flagsA70 & 0x08000000)) {
            GW->value52458 = 0xB4;
        }
        if (!(GAME->flagsAA4 & 0x40000000)) {
            e->value28A8 = -4.0f;
            SOUND(0x86);
            SOUND(0x87);
            SOUND(0x8A);
            SOUND(0x8B);
            GAME->flagsAA4 |= 0x60000000;
            GAME->flagsA98 |= 0x00400000;
            if (GW->value52453 != 0) {
                GW->value52478 = 0.25f;
            } else {
                GW->value52478 = 0.5f;
            }
            fn_800FC5E0(1);
            if (GW->mode5244E <= 1) {
                GW->mode5244E = 1;
            }
            GW->value5244D = 10;
            GW->value5244C = prev;
            fn_800FA434();
        }
        GW->flagDFFC = 2;
        goto slow_done;
    }
    if (e->value28AE != 0) {
        goto slow_done;
    }
stop_slow:
    if (GAME->flagsAA4 & 0x40000000) {
        SOUND(0x88);
        SOUND(0x89);
        SOUND(0xB1);
        SOUND(0xBA);
        SOUND(0xBB);
        GAME->flagsA80 &= ~0x2000;
        if (GW->mode5244E <= 1) {
            GW->mode5244E = 0;
        }
        GW->value5244D = 10;
        GW->value5244C = prev;
        if (!(GAME->flagsA70 & 0x08000000) && !(GAME->flagsAA4 & 0x08000000) && GW->mode5244E == 0) {
            fn_800FC5E0(0);
        }
        GW->value52478 = 1.0f;
        GAME->flagsAA4 |= 0x10000000;
        GAME->flagsA98 &= ~0x00400000;
        e->value28F6 = 1;
        GW->value52458 = 0;
        if (e->value28FF > 1) {
            fn_800FA4D4(e, 0);
        } else {
            fn_800FA434();
        }
    }
    GAME->flagsAA4 &= ~0x40000000;
slow_done:

    if (GW->value5247C > 1000.0f && GW->value52480 > 1000.0f) {
        GW->value52480 -= 1000.0f;
        GW->value5247C -= 1000.0f;
    }
    GW->value52480 = GW->value5247C;
    GW->value52480 = fn_800E9F74(GW->value52480, 3);
    GW->value5247C += GW->value52478;
    GW->value5247C = fn_800E9F74(GW->value5247C, 3);
    frac = GW->value5247C - (f32)(u32)GW->value5247C;
    frac = fn_800E9F74(frac, 3);
    if (frac > 0.0f && GW->value52478 >= 1.0f) {
        GW->value52484 = 1.0f - frac;
        GW->value52484 = fn_800E9F74(GW->value52484, 3);
        GW->value5247C = fn_800E9F74(GW->value52480 + GW->value52484, 3);
    } else {
        GW->value52484 = GW->value5247C - GW->value52480;
        GW->value52484 = fn_800E9F74(GW->value52484, 3);
    }

    {
        u32 flags = GAME->flagsAA4;
        GAME->flagsAA4 = flags & ~0x06000000;
        if (!(GAME->flagsA70 & 0x08000000) && GW->flagsF4 >= 0 && (flags & 0x08000000) &&
            !(GAME->flags574 & 0x20000000) && e->counter1110 != 0) {
            if (GW->value160 == 8 && e->w94.b.state != 2) {
                fn_800FC564(2);
            } else {
                fn_800FC564(5);
            }
            e->counter1110 = 0;
        }
    }

    /* Mach speed. */
    if (GW->value160 == 8 && e->w94.b.state != 2 && e->value10E4 == 0) {
        goto stop_mach;
    }
    if (GW->vfxGauge <= 0) {
        goto stop_mach;
    }
    if (KIND(e) == 0x02050000) {
        goto stop_mach;
    }
    if ((GAME->flagsAA4 & 0x40000000) || !(GW->flagsF4 & 1) || e->value10E4 == 0) {
        goto mach_done;
    }
    if ((GAME->flagsA70 & 0x08000000) && !(GAME->flagsA8C & 0x00080000)) {
        goto stop_mach;
    }
    if (lbl_8026E940.triggerRight > 0x50 || (lbl_8026E940.held & 0x20)) {
        if (e->value28AE != 0) {
            goto mach_done;
        }
        if (!(GAME->flagsAA4 & 0x08000000)) {
            e->value28A8 = 4.0f;
            SOUND(0x8C);
            SOUND(0x8D);
            SOUND(0x8F);
            SOUND(0x90);
            GW->value52478 = 1.0f;
            GAME->flagsAA4 |= 0x0C000000;
            GAME->flagsA98 |= 0x00800000;
            fn_800FC5E0(1);
        }
        GW->flagDFF6 = 2;
        goto mach_done;
    }
    if (e->value28AE != 0) {
        goto mach_done;
    }
stop_mach:
    if (GAME->flagsAA4 & 0x08000000) {
        SOUND(0x8E);
        SOUND(0x8F);
        if (!(GAME->flagsA70 & 0x08000000) && !(GAME->flagsAA4 & 0x40000000) && GW->mode5244E == 0) {
            fn_800FC5E0(0);
        }
        GW->value52478 = 1.0f;
        GAME->flagsAA4 |= 0x02000000;
        GAME->flagsA98 &= ~0x00800000;
    }
    GAME->flagsAA4 &= ~0x08000000;
mach_done:

    {
        u32 flags = GAME->flagsAA4;
        GAME->flagsAA4 = flags & ~0x00C00000;
        if (!(GAME->flagsA70 & 0x08000000) && GW->flagsF4 >= 0 && (flags & 0x01000000) &&
            !(GAME->flags574 & 0x20000000) && e->counter1110 != 0) {
            fn_800FC564(2);
            e->counter1110 = 0;
        }
    }

    /* Zoom. */
    if (GW->value160 == 8 && e->w94.b.state != 2 && e->value10E4 == 0 && GW->mode5244E > 1 && (GAME->flagsAA4 & 0x01000000)) {
        GW->mode5244E = 0;
        goto countdown;
    }
    if (GW->vfxGauge <= 0) {
        GW->vfxGauge = 0;
        if (KIND(e) != 0x01150000 && KIND(e) != 0x011B0000) {
            if (KIND(e) == 0x011E0000 || GW->mode5244E <= 1) {
                goto fade;
            }
            GW->mode5244E = 0;
            goto countdown;
        }
    } else if (KIND(e) == 0x02050000) {
        if (GW->mode5244E <= 1) {
            goto fade;
        }
        GW->mode5244E = 0;
        goto countdown;
    }
    if (e->value10E4 != 0 && (GW->flagsF4 & 4)) {
        if ((GAME->flagsA70 & 0x08000000) && !(GAME->flagsA8C & 0x00020000)) {
            goto fade;
        }
        if (((lbl_8026E940.held & 0x00800000) || (lbl_8026E940.pressed & 0x200)) && GW->mode5244E < GW->valueE8) {
            if (!(e->w94.word & 0xFFFF0000)) {
                o = fn_800F47C8(-1, 7, 1, 0, 0.0f, 0.0f, 0xFF, 0.0f, 0.0f, 0x202, e->group794);
                if (o != NULL) {
                    fn_800EA618((u8 *)o + 0x250, e, 4);
                }
            }
            SOUND(0x82);
            SOUND(0x83);
            e->value2BF = 1;
            e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            e->value2B4 = lbl_802230B8[fn_80192A6C()].value0;
            GW->value524AC = (u8)(fn_8019D630() % 10) + 5;
            GW->flags524B0 |= 2;
            GW->mode5244E = GW->valueE8;
            GW->value52456 = 0;
            GAME->flagsAA4 |= 0x00800000;
        } else if ((lbl_8026E940.held & 0x00400000) || (lbl_8026E940.pressed & 0x200)) {
            if (GW->mode5244E <= 1) {
                goto fade;
            }
            SOUND(0x84);
            SOUND(0x85);
            GAME->flagsAA4 |= 0x00400000;
            e->value2BF = 1;
            e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            e->value2B4 = lbl_802230B8[fn_80192A6C()].value16;
            GW->value524AC = 0;
            if (GAME->flagsAA4 & 0x40000000) {
                GW->mode5244E = 1;
            } else {
                GW->mode5244E = 0;
            }
        } else {
            goto fade;
        }
    } else {
        if (GW->mode5244E <= 1) {
            goto fade;
        }
        SOUND(0x84);
        SOUND(0x85);
        GAME->flagsAA4 |= 0x00400000;
        GW->mode5244E = 0;
    }
countdown:
    GW->value5244D = 10;
    GW->value5244C = prev;
    if (!(GAME->flagsAA4 & 0x48000000)) {
        if (GW->mode5244E == 0) {
            fn_800FC5E0(0);
        } else {
            fn_800FC5E0(1);
        }
    }
fade:
    GAME->flagsA78 &= ~0x20000000;
    if (GW->value5244D != 0) {
        GAME->flagsA78 |= 0x20000000;
        GW->value5244D--;
        if (GW->value5244D == 0) {
            if (GW->mode5244E > 1) {
                goto zoomed;
            }
            GAME->flagsA98 &= ~0x01000000;
        }
    }
    if (GW->mode5244E > 1) {
    zoomed:
        if (!(GAME->flagsAA4 & 0x08000000)) {
            e->value28A8 = -4.0f;
        }
        GAME->flagsA98 |= 0x01000000;
        GW->flagDFF0 = 1;
        GAME->flagsAA4 |= 0x01000000;
    } else {
        GAME->flagsAA4 &= ~0x01000000;
    }

    /* The meter. */
    if (GAME->flagsA70 & 0x08000000) {
        return;
    }
    if (KIND(e) == 0x011E0000) {
        return;
    }
    if (GAME->flagsAA4 & 0x49000000) {
        e->counter1110++;
        GW->value5246A = 0;
        return;
    }
    GW->flagDFF0 = 0;
    GW->flagDFF6 = 0;
    GW->flagDFFC = 0;
    e->counter1110 = 0;
    if (e->value10E4 == 0) {
        if (++GW->value5246A > 1) {
            return;
        }
        REFILL();
        GW->value5246A = 0;
    } else {
        if (GW->vfxGauge <= 0) {
            return;
        }
        if (GW->value160 == 8 && e->w94.b.state != 2) {
            if (GW->flagsF4 < 0) {
                return;
            }
            if (GAME->flags574 & 0x20000000) {
                return;
            }
            fn_800FC564(2);
        } else {
            REFILL();
        }
    }
}

/* Six constants nothing references, between this pool and fn_800FD90C's: most likely the
   pool of a function the original linker stripped. */
const f32 lbl_80202FA8[6] __attribute__((section(".rodata"))) = {0.0f, 20.0f, 2.5f, 2.4f, 1.3f, 0.0f};
