#include "game.h"

/* The entity the controller moves: the word at 0x780 is a flag word's address (fn_8015C890 stores it). */
typedef struct {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x780 - 0x190];
    u32 *flags780;
} StageEntity;

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timer;
    u8 padA8[0xD8 - 0xA8];
    StageEntity *entity;
} StageCtl;

/* A word of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x144];
    s32 flags144;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_8009FEC0(s32, s32, s32);
int fn_80129E1C(StageEntity *, int, int);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* Once the top bit of Game+0x144 and flag 0x400 in flagsA70 are set, raises the entity by 10 a call until it is 450
   above its valueA4, waits 30 calls, then clears flag 2 in the entity's flag word and calls fn_8019CF9C. */
void fn_8015C9E0(StageCtl *e)
{
    StageEntity *entity = e->entity;

    switch (e->state91) {
    case 0:
        if (GAME_WORDS->flags144 < 0 && (lbl_803381B0->flagsA70 & 0x400)) {
            e->state91++;
            e->timer = 0.0f;
        }
        break;
    case 1:
        fn_8018A344(3, 3);
        fn_8009FEC0(0xD3, 4, 6);
        fn_8009FEC0(0x94, 4, 6);
        fn_8009FEC0(0xB8, 3, 6);
        lbl_803381B0->flagsA80 |= 0xC0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(170.0f, 930.0f, 4817.0f, 0.04f, 5.48f, 610.0f);
        fn_80129E1C(entity, 0, 5);
        e->timer = 0.0f;
        e->state91++;
        break;
    case 2:
        entity->position184.y += 10.0f;
        if (entity->position184.y >= entity->valueA4 + 450.0f) {
            entity->position184.y = entity->valueA4 + 450.0f;
            fn_80005378(2, 20, 20.0f);
            fn_80129E1C(entity, 2, 5);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 3:
        e->timer += 1.0f;
        if (e->timer >= 30.0f) {
            *entity->flags780 &= ~2;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}
