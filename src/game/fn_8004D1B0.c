#include "game.h"
#include "game_entity.h"

f32 fn_8019D6A4(void);
s32 fn_8004D6D4(GameEntity *, u32, s32, s32, s32);
int fn_800E36CC(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800369B4(GameEntity *entity, f32 interval, f32 value, GameVec3 offset);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Moves the entity to its reference height and to a random z 150 to 250 from the player, on either side,
   while turning it towards the player. target7B8 holds the destination in state 1 and the step in state 2. */
void fn_8004D1B0(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    f32 side = fn_8019D6A4();
    GameVec3 offset;
    f32 y;
    f32 z;

    switch (e->state92) {
    case 0:
        e->timerAC = 30.0f;
        y = e->referenceY;
        if (side < 0.5f)
            z = player->transform.position.z - 150.0f - fn_8019D6A4() * 100.0f;
        else
            z = player->transform.position.z + 150.0f + fn_8019D6A4() * 100.0f;
        e->target7B8.z = z;
        e->target7B8.y = y;
        e->state92++;
        break;
    case 1:
        e->target7B8.z = (e->target7B8.z - e->transform.position.z) / e->timerAC;
        e->target7B8.y = (e->target7B8.y - e->transform.position.y) / e->timerAC;
        fn_8004D6D4(e, 0x80000001, 0, 1, 6);
        e->flags7A8 |= 0x30;
        e->flags8C &= ~0x8000;
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 2:
        e->transform.position.z += e->target7B8.z * dt;
        e->transform.position.y += e->target7B8.y * dt;
        fn_800E36CC(e);
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                               e->transform.rotation.y, dt * 0.20943952f);
        while (e->transform.rotation.y >= GAME_PI)
            e->transform.rotation.y -= GAME_TAU;
        while (e->transform.rotation.y <= -GAME_PI)
            e->transform.rotation.y += GAME_TAU;
        offset.x = 0.0f;
        offset.y = -1.0f;
        offset.z = -3.0f;
        fn_800369B4(e, 5.0f, 10.0f, offset);
        e->timerAC -= dt;
        if (e->timerAC < 0.0f)
            e->state92++;
        break;
    case 3:
        e->flags8C |= 0x8000;
        e->flags7A8 &= ~0x30;
        fn_800FE8C0(e, 1, 0);
        break;
    }
}
