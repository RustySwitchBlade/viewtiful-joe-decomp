#include "game.h"
#include "game_entity.h"

u32 fn_8019D630(void);
void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);

/* Sets rotation.x to -1, 0 or 1 degree and spawns object 0x248 at a random offset from the local point (-100, 0, 0). */
void fn_80097204(GameEntity *e) {
    GameVec3 position;
    GameWorldObject *object;

    e->transform.rotation.x = (s8)((s8)fn_8019D630() % 2) * GAME_PI / 180.0f;
    position.x = -100.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    PSMTXMultVec(e, &position, &position);
    position.x += (s8)((s8)fn_8019D630() % 60) * e->value78;
    position.y += ((s8)((s8)fn_8019D630() % 60) + 100) * e->value7C;
    position.z += (s8)((s8)fn_8019D630() % 60) * e->scale80;
    object = fn_800C513C(0x248, 0, &position);
    if (object != NULL) {
        f32 scale = ((u8)(fn_8019D630() % 3) + 3.0f) * e->scale80;
        fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, scale, 0.0f, 0.0f);
        object->flags10C = 0x1040100;
        object->vector74.y = (s32)(fn_8019D630() * 2) % 360 * GAME_PI / 180.0f;
        object->vector74.z = (s32)(fn_8019D630() * 2) % 360 * GAME_PI / 180.0f;
        if (fn_8019D630() & 1) {
            object->flagsD0 |= 4;
        }
    }
}
