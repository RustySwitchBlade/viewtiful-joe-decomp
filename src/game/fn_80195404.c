#include "game.h"

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 valueA4;
    f32 valueA8;
} Ctl;

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x104];
    f32 value104;
    u8 pad108[0x194 - 0x108];
    f32 angle194;
    u8 pad198[0x2EC - 0x198];
    f32 angle2EC;
    u8 pad2F0[0x10E4 - 0x2F0];
    u8 value10E4;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A sprite, one of the world objects. */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x222 - 0x9C];
    u16 type222;
    u8 pad224[0x22C - 0x224];
    u32 flags22C;
} Sprite;

/* The object at Game+0x20; only this word is used here. */
typedef struct {
    u8 pad0[0x16E4];
    s32 value16E4;
} Work20;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x20];
    Work20 *work20;
    u8 pad24[0xEC - 0x24];
    u8 valueEC;
    u8 valueED;
    u8 padEE[0x104 - 0xEE];
    u32 flags104;
    u8 pad108[0xDF20 - 0x108];
    Marker markerDF20;
    u8 padDF30[0x4C2E0 - 0xDF30];
    u32 active4C2E0[10]; /* one bit per world object; the animation table follows at 0x4C308 */
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

Actor *fn_8009F844(s32);
void fn_801AF594(s32);
void fn_801AF590(void);
void fn_80189B14(void);
void fn_80189AD4(void);
void fn_801956FC(Ctl *);
void fn_80195844(Ctl *);
void fn_80195848(Ctl *);
void fn_80195A98(Ctl *);

#define IS_KEPT(s) ((s)->type222 == 0x122 || (s)->type222 == 0x11F || (s)->type222 == 0x63)

/* A controller's four steps, keyed on its state91. 0: copies the bytes at Game+0xEC and +0xED to the
   controller. 1: calls the step's helpers and sets bit 0x40000 of flags22C on the active world objects.
   2: clears that bit and writes the two bytes back. 3: clears the controller's flags8C. The loops leave
   IS_KEPT types with value98 of 10 or more alone. Every step zeroes two of the player's angles.
   o's NULL start value is a matching aid: it is never read. */
void fn_80195404(Ctl *e) {
    Actor *p = PLAYER;
    Marker *marker = &GW->markerDF20;
    u32 *active = GW->active4C2E0;
    Actor *o = NULL;
    Sprite *s;
    s32 i;

    switch (e->state91) {
    case 0:
        o = fn_8009F844(0);
        if (o != NULL) {
            o->value104 = 0.5f;
        }
        p->value104 = 1.0f;
        GAME->flagsA80 &= ~0x00800000;
        e->valueA4 = (u32)GW->valueEC;
        e->valueA8 = (u32)GW->valueED;
        fn_801AF594(1);
        fn_801AF590();
        e->state91++;
        break;
    case 1:
        if (p->value10E4 == 0) {
            fn_80189B14();
        }
        fn_801956FC(e);
        fn_80195844(e);
        fn_80195848(e);
        fn_80195A98(e);
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                s = (Sprite *)&GAME->worldObjects[i];
                if (IS_KEPT(s) && s->value98 >= 10.0f) {
                    continue;
                }
                s->flags22C |= 0x40000;
            }
        }
        break;
    case 2:
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                s = (Sprite *)&GAME->worldObjects[i];
                if (IS_KEPT(s) && s->value98 >= 10.0f) {
                    continue;
                }
                s->flags22C &= ~0x40000;
            }
        }
        e->state91++;
        marker->flags &= ~1;
        if (p->value10E4 == 0) {
            fn_80189AD4();
        }
        GW->work20->value16E4 = 3;
        GW->valueEC = e->valueA4;
        GW->valueED = e->valueA8;
        GW->flags104 |= 0x20000000;
        break;
    case 3:
        e->flags8C = 0;
        break;
    }
    p->angle194 = 0.0f;
    p->angle2EC = 0.0f;
}
