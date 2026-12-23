#include "game.h"
#include "game_entity.h"

void fn_801A8D30(GameEntity *entity, f32 value);
s32 fn_8019D630(void);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
s16 fn_8002DCF4(GameEntity *entity);
GameEntity *fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void fn_800DD9A0(GameEntity *entity, const void *table);

extern f32 lbl_8021E104[][4];
extern f32 lbl_8021E144[][4];
extern u8 lbl_8021E178[];
extern u8 lbl_8021E220[];

void fn_800AA864(GameEntity *e) {
    GameEntity *effect;
    s16 side;

    e->flags8C |= 4;
    e->flags8C &= ~0x700;
    e->flags17C &= ~0x60000000;
    e->value2E8 = 1000.0f;
    e->valueFAC = 1000;
    fn_801A8D30(e, 1.0f);
    e->object774->flagsD0 |= 0x1000;
    e->transform.rotation.y = 0.0f;
    switch (e->state95) {
    case 0:
    case 1:
        if (fn_8019D630() & 1) {
            e->mode9BA = 1;
        } else {
            e->mode9BA = 0;
        }
        if (e->state95 != 0) {
            e->index9B8 = 1;
        } else {
            e->index9B8 = 0;
        }
        fn_800FE8C0(e, 1, 4);
        break;
    case 3:
        e->transform.rotation.y = 3.1415927f;
    case 2:
        e->index9B8 = 0;
        e->object774->flagsD0 |= 0x1000;
        fn_800FE8C0(e, 1, 1);
        break;
    case 5:
        e->transform.rotation.y = 3.1415927f;
    case 4:
        e->index9B8 = 1;
        e->state95 -= 2;
        e->object774->flagsD0 |= 0x1000;
        fn_800FE8C0(e, 1, 1);
        break;
    case 7:
        e->transform.rotation.y = 3.1415927f;
    case 6:
        e->object774->flagsD0 |= 0x1000;
        fn_800FE8C0(e, 1, 3);
        break;
    }
    if (e->state95 > 1) {
        side = fn_8002DCF4(&lbl_802C6280);
        e->transform.position.x = 0.0f;
        if (e->state95 == 6 || e->state95 == 7) {
            e->transform.position.y = 80.0f;
            e->transform.position.z = lbl_8021E144[e->state95 - 6][side];
        } else {
            e->transform.position.y = lbl_8021E104[side][fn_8019D630() & 3];
            e->transform.position.z = lbl_8021E144[e->state95 - 2][side];
        }
        e->flags9B6 = side;
        e->alpha277 = 1;
        e->flags7A8 |= 0x10;
    }
    effect = fn_800F47C8(-1, 7, 0xE9, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, e->group794);
    if (effect != NULL) {
        fn_800EA618(&effect->unk250, e, 0);
        e->owner1060 = effect;
    }
    fn_800DD9A0(e, lbl_8021E178);
    fn_800DD9A0(e, lbl_8021E220);
}
