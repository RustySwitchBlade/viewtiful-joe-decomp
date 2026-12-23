#include "game.h"
#include "game_entity.h"

f32 fn_800E90EC(const GameVec3 *, const GameVec3 *);
f32 sqrtf(f32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800658AC(GameEntity *);
int fn_80129E1C(GameEntity *, int, int);
s32 fn_80192B94(void);
s16 fn_8018D420(s32);
u32 fn_8019D630(void);
void fn_80063AB4(GameEntity *);
extern f32 lbl_8033810C;

/* When state92 is 0, sets up four linked entities and value274 to value276. Every call raises rotation.x by 5 degrees
   up to 0. While lbl_802C6280 is less than 1200 away horizontally, index9B8 steps through setting state91 to 7 (not
   when fn_8018D420 returns more than 0), a wait of 240 (value9E4), state91 to 3, a wait of 60, state91 to 3 again,
   then 5 or fn_80063AB4's choice. */
void fn_8006220C(GameEntity *e) {
    GameEntity *target = &lbl_802C6280;
    f32 distance;

    if (e->state92 == 0) {
        fn_800FE8D8(e->owner1068, 1, 2, 0, 0);
        fn_800FE8D8(e->link106C, 1, 1, 0, 0);
        fn_800FE8D8(e->link1078, 1, 2, 0, 0);
        fn_800FE8D8(e->link1074, 1, 2, 0, 0);
        e->flags8C &= ~0x10;
        e->value274 = 0xFF;
        e->value275 = 0xFF;
        e->value276 = 0xFF;
        fn_800658AC(e);
        fn_80129E1C(e, 0, 0);
        e->state92++;
    }
    distance = sqrtf(fn_800E90EC(&e->transform.position, &target->transform.position));
    e->transform.rotation.x += 0.08726647f;
    if (e->transform.rotation.x > 0.0f) {
        e->transform.rotation.x = 0.0f;
    }
    if (distance >= 1200.0f) {
        return;
    }
    switch (e->index9B8) {
    case 0: {
        s32 kind;

        if (e->state94 == 0x17) {
            kind = fn_80192B94();
        } else {
            kind = 15;
        }
        if (fn_8018D420((s16)kind) <= 0) {
            fn_800FE8C0(e, 1, 7);
        }
        e->value9E4 = 0.0f;
        e->index9B8++;
        break;
    }
    case 1:
        e->value9E4 += lbl_8033810C;
        if (e->value9E4 >= 240.0f) {
            e->value9E4 = 0.0f;
            e->index9B8++;
        }
        break;
    case 2:
        fn_800FE8C0(e, 1, 3);
        e->index9B8++;
        e->value9E4 = 0.0f;
        break;
    case 3:
        e->value9E4 += lbl_8033810C;
        if (e->value9E4 >= 60.0f) {
            e->value9E4 = 0.0f;
            e->index9B8++;
        }
        break;
    case 4:
        fn_800FE8C0(e, 1, 3);
        e->index9B8++;
        e->value9E4 = 0.0f;
        break;
    case 5:
        if (distance > 250.0f || (u8)(fn_8019D630() % 3) == 0) {
            fn_80063AB4(e);
        } else {
            fn_800FE8C0(e, 1, 5);
        }
        e->index9B8 = 0;
        e->value9E4 = 0.0f;
        break;
    }
}
