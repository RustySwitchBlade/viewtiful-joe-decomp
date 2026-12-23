#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_800E9668(GameTransform *transform, const GameVec3 *offset);
int fn_80129E1C(GameEntity *entity, int sound, int b);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_800A26D0(GameEntity *entity);
void fn_800133F8(GameEntity *entity, int a);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* One action, run in parts selected by state93. Part 0 sets rotation.y to 0 or pi from the z order of lbl_802C6280 and e. */
void fn_8007DC48(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object;
    u32 i;

    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        e->flags7A8 |= 0x10;
    } else {
        e->flags7A8 &= ~0x10;
    }
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 0x12, 3, 0x14, 4);
        if (player->transform.position.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->state93++;
    case 1:
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800E36CC(e)) {
            e->state93++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x13, 0, 0x11, 2);
        e->flags8C &= ~0x8000;
        e->value796 = 0;
        e->valueA4 = 0.0f;
        e->valueA8 = 21.0f;
        fn_80129E1C(e, 0xC, 0);
        for (i = 0; i < 4; i++) {
            object = fn_800C503C(0x128, 1, e->value84, 2);
            if (object != NULL) {
                object->value9C = 0.02f;
                object->valueD4 = i * 30;
                object->flagsD0 |= 0x2000;
            }
        }
        e->state93++;
    case 3:
        fn_800E36CC(e);
        fn_800FE808(e, e->valueA8 * dt, e->transform.rotation.y);
        e->valueA4 += dt;
        e->valueA8 -= dt;
        if (e->valueA4 >= 6.0f || e->valueA8 <= 0.0f) {
            e->state93++;
        }
        break;
    case 4:
        fn_800E348C(e, 0xA, 0, 5, 2);
        e->valueA4 = 0.0f;
        e->state93++;
    case 5:
        fn_800E36CC(e);
        fn_800FE808(e, dt * 8.0f, e->transform.rotation.y);
        e->valueA4 += dt;
        if (e->valueA4 >= 30.0f) {
            e->state93++;
        }
        break;
    case 6:
        fn_800E348C(e, 0xB, 0, 0, 6);
        e->flags8C |= 0x8000;
        e->value796 = 0;
        e->state93++;
    case 7:
        e->flags7A8 &= ~0x10;
        if (fn_800E36CC(e)) {
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            if (e->value7C4 <= 0.0f) {
                fn_800133F8(e, 0);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        fn_800FE808(e, dt * 4.0f, e->transform.rotation.y);
        break;
    }
}
