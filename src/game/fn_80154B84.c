#include "game.h"

typedef struct Scene {
    u8 pad0[0xD2];
    s16 handleD2; /* the low half of handleD0 in fn_80154CAC.c */
    u8 padD4[4];
    GameEntity *doorA;
    GameEntity *doorB;
    GameEntity *gate;
} Scene;

typedef struct Switch {
    u8 pad0[0x8C];
    u32 flags;
} Switch;

void fn_80154CAC(Scene *scene);
Switch *fn_8011C894(s32 id);
void fn_8019C7CC(GameEntity *);
void fn_80005490(s32);
void fn_8018A744(Scene *scene, s32);
void fn_8019CF9C(Scene *scene);

void fn_80154B84(Scene *scene)
{
    u32 *stageFlags = (u32 *)((u8 *)lbl_803381B0 + 0xDF20);
    GameEntity *doorA = scene->doorA;
    GameEntity *doorB = scene->doorB;
    GameEntity *gate = scene->gate;
    Switch *sw;

    fn_80154CAC(scene);
    *(u32 *)((u8 *)lbl_803381B0 + 0x120) |= 0x4000;
    sw = fn_8011C894(0x21B);
    if (sw != NULL) {
        sw->flags &= ~4;
    }
    sw = fn_8011C894(0x21C);
    if (sw != NULL) {
        sw->flags |= 4;
    }
    sw = fn_8011C894(0x194);
    if (sw != NULL) {
        sw->flags |= 4;
    }
    sw = fn_8011C894(0);
    if (sw != NULL) {
        sw->flags &= ~4;
    }
    *stageFlags &= ~1;
    fn_8019C7CC(gate);
    doorA->transform.position.z = 3300.0f;
    doorB->transform.position.z = 2700.0f;
    lbl_803381B0->flagsA98 &= ~0x100;
    fn_80005490(scene->handleD2);
    lbl_803381B0->flagsA98 &= ~0x200;
    fn_8018A744(scene, 0);
    fn_8019CF9C(scene);
}
