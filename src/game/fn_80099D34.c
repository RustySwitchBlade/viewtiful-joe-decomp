#include "game.h"
#include "game_entity.h"

/* The field this file uses that GameEntity does not name. */
typedef struct Entity304 {
    u8 pad0[0x304];
    u32 *flags304;
} Entity304;

void *memset(void *, int, u32);
s32 fn_80005378(s32, s32, f32);
s32 fn_8019D630(void);
s32 fn_80129D10(s32, s32);
void fn_800A3F44(GameEntity *, s32);
void fn_800E9730(void *, GameVec3 *, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
extern void (*lbl_8021C934[])(GameEntity *);
extern f32 lbl_80338160;

/* Moves position.y up to angle7B0, then sets rotation.x to -1, 0 or 1 degree at random until valueA4 passes 30. */
void fn_80099D34(GameEntity *e)
{
    GameVec3 delta = { 0.0f, 0.0f, 0.0f };

    switch (e->state92) {
    case 0:
        fn_80129D10(1, 13);
        e->flagsA14 &= ~0x40000000;
        e->state92++;
    case 1:
        if (((Entity304 *)e)->flags304 != NULL) {
            *((Entity304 *)e)->flags304 |= 0x4000000;
        }
        delta.y = lbl_80338160;
        e->transform.position.y += delta.y;
        fn_800E9730(((Entity304 *)e)->flags304, &delta, 1, 0);
        if (e->transform.position.y >= e->angle7B0) {
            e->transform.position.y = e->angle7B0;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        e->valueA4 += lbl_80338160;
        e->transform.rotation.x = (f32)((s8)fn_8019D630() % 2) * 3.1415927f / 180.0f;
        if (e->valueA4 > 30.0f) {
            e->transform.rotation.x = 0.0f;
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}

void fn_80099ECC(GameEntity *e)
{
    lbl_8021C934[e->state91](e);
}

void fn_80099F04(GameEntity *e)
{
    e->state830 = 0;
    fn_800A3F44(e, 1);
    if ((e->flags7A8 & 0x400) || (e->flagsA14 & 0x20000000)) {
        fn_80005378(2, 10, 10.0f);
        fn_800FE8C0(e, 1, 1);
    } else {
        fn_800FE8C0(e, 1, 0);
    }
}
