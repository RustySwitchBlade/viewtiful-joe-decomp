#include "game.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    GameTransform transform;
    u8 pad78[0x90 - 0x78];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0x9C - 0x94];
    s16 value9C;
    u8 pad9E[0x104 - 0x9E];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    u8 pad190[0x2C4 - 0x190];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x774 - 0x2D8];
    GameWorldObject *object774;
    u8 pad778[0x10E4 - 0x778];
    u8 value10E4;
} Actor;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    u8 pad4[0x104 - 0x4];
    u32 flags104;
    u8 pad108[0xA88 - 0x108];
    u32 flagsA88;
    u8 padA8C[0x52488 - 0xA8C];
    void *sprite52488;
} GameWords;

/* The block at Game+0xDF20; only its flag word is used here. */
typedef struct Overlay {
    u32 flags;
} Overlay;

Actor *fn_8009F844(s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_800A1780(Actor *, const GameVec3 *, f32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_80189B14(void);
void fn_8019494C(Actor *);
void fn_80194A78(Actor *);
void fn_80194C1C(Actor *);
void fn_80195060(Actor *);
void fn_800F9D48(Actor *);
void fn_8019CAC0(void *);
void fn_8009FC30(s32 id, u32 mask, s32 set);
void fn_800A1B68(Actor *);
Actor *fn_800F49B4(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800FD838(Actor *);
s32 fn_80129D10(s32, s32);
void fn_80189AD4(void);
void fn_8009FC80(void);
void fn_8018A744(void *, s32);
void fn_8019CF9C(Actor *);

/* A five-state controller, keyed on its own state91. States 0 and 1 test that the entity fn_8009F844(0)
   returns is more than 60 and less than 150 from the player in z; states 2 and 3 set bit 0x40000 of
   value22C on the active world objects (all types but 0x64) and state 4 clears it. */
void fn_80194320(Actor *e) {
    Actor *player = PLAYER;
    f32 dist = 0.0f; /* matching aid: the initialiser puts the address of 0.0f in the entry block */
    Overlay *overlay = (Overlay *)((u8 *)GAME + 0xDF20);
    u32 *active = (u32 *)((u8 *)GAME + 0x4C2E0);
    void *sprite = GW->sprite52488;
    Actor *o;
    Actor *found;
    GameVec3 offset;
    s32 i;

    switch (e->state91) {
    case 0:
        if (player->position184.y == player->referenceY) {
            o = fn_8009F844(0);
            if (o != NULL) {
                GAME->flagsA80 &= ~0x800000;
                dist = o->transform.position.z - player->transform.position.z;
                dist = ABS(dist);
                if (dist < 150.0f && dist > 60.0f) {
                    o->kind90 = 1;
                    o->state91 = 2;
                    o->state92 = 1;
                    o->state93 = 2;
                    e->state91++;
                    fn_800E348C(o, 0xD, 0, 0x10, 0xF);
                    offset.x = 0.0f;
                    if (o->state93 & 1) {
                        offset.y = 80.0f;
                    } else {
                        offset.y = 30.0f;
                    }
                    if (o->transform.rotation.y > 1.57079637f) {
                        offset.z = -95.0f;
                    } else {
                        offset.z = 95.0f;
                    }
                    fn_800A1780(o, &offset, 1.1f);
                }
            }
        }
        break;
    case 1:
        o = fn_8009F844(0);
        if (o != NULL) {
            o->state93 = 2;
            dist = o->transform.position.z - player->transform.position.z;
            dist = ABS(dist);
            if (o->kind90 == 1 && o->state91 == 2 && o->state92 != 0 && dist < 150.0f && dist > 60.0f) {
                o->flags2C4 |= 0x40000;
                o->value104 = 0.5f;
                player->value104 = 1.0f;
                fn_800FE8C0(player, 6, 0);
                if (player->value10E4 == 0) {
                    fn_800E348C(player, 0x37, 0, 1, 10);
                } else {
                    fn_800E348C(player, 0, 0, 1, 10);
                }
                GAME->flagsA70 |= 0x08000000;
                e->state91++;
            } else {
                e->state91--;
            }
        }
        break;
    case 2:
        if (player->value10E4 == 0) {
            fn_80189B14();
        }
        fn_8019494C(e);
        fn_80194A78(e);
        fn_80194C1C(e);
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                GameWorldObject *object = &GAME->worldObjects[i];
                if (object->type222 != 0x64) {
                    object->value22C |= 0x40000;
                }
            }
        }
        break;
    case 3:
        fn_80195060(e);
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                GameWorldObject *object = &GAME->worldObjects[i];
                if (object->type222 != 0x64) {
                    object->value22C |= 0x40000;
                }
            }
        }
        break;
    case 4:
        GAME->flagsA98 |= 0x8000;
        GAME->flagsA70 &= ~0x10;
        GAME->flagsA98 &= ~0x240700;
        fn_800FE8C0(player, 1, 0);
        fn_800F9D48(player);
        if (sprite != NULL) {
            fn_8019CAC0(sprite);
        }
        fn_8009FC30(0x1D, 6, 1);
        overlay->flags &= ~2;
        o = fn_8009F844(0);
        if (o != NULL) {
            o->value104 = 1.0f;
            o->flags2C4 &= ~0x40000;
            o->object774->flagsD0 &= ~0x1000;
            if (o->kind90 != 6 && !(o->kind90 == 1 && o->state91 == 7)) {
                fn_800FE8C0(o, 1, 0);
                fn_800A1B68(o);
            }
        }
        player->flags2C4 &= ~0x40000;
        GW->entity0->flags2C4 &= ~0x40000;
        found = fn_800F49B4(0xEA);
        if (found != NULL) {
            found->flags2C4 &= ~0x40000;
        }
        found = fn_800F49B4(0xEB);
        if (found != NULL) {
            found->flags2C4 &= ~0x40000;
        }
        player->object774->flagsD0 &= ~0x1000;
        e->value9C = fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
        GW->flagsA88 |= 0x200000;
        fn_800FD838(player);
        fn_80129D10(0, 0x84);
        GAME->flagsA80 &= ~0x20000000;
        GAME->flagsA8C &= ~0x08000000;
        GW->flags104 |= 0x40000000;
        e->state91++;
        if (player->value10E4 == 0) {
            fn_80189AD4();
        }
        fn_8009FC80();
        GAME->flagsA80 &= ~0x02C00000;
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                GameWorldObject *object = &GAME->worldObjects[i];
                if (object->type222 != 0x64) {
                    object->value22C &= ~0x40000;
                }
            }
        }
        fn_8018A744(e, 0);
        GAME->flagsA8C &= ~0x08000000;
        fn_8019CF9C(e);
        break;
    }
}
