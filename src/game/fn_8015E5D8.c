#include "game.h"
#include "game_entity.h"

typedef struct {
    u8 pad0[0xA0];
    GameVec3 position; /* 0xA0 */
} ModelNode;

u32 fn_8019D630(void);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);

/* Once per frame-counter period, spawns object 0x248 at a random offset from the position in the node at value84. */
void fn_8015E5D8(GameEntity *e) {
    GameVec3 position;
    GameWorldObject *object;

    if (lbl_803381B0->frameCount % (u32)(3.0f / lbl_803381B0->value52478) == 0) {
        position = ((ModelNode *)e->value84)->position;
        position.x += (s8)((s8)fn_8019D630() % 60);
        position.y += (s8)((s8)fn_8019D630() % 60);
        position.z += (s8)((s8)fn_8019D630() % 60);
        object = fn_800C513C(0x248, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, (u8)(fn_8019D630() % 6) + 3.0f, 0.0f, 0.0f);
            object->flags10C = 0x1040100;
            object->vector74.y = (s32)(fn_8019D630() * 2) % 360 * GAME_PI / 180.0f;
            if (fn_8019D630() & 1) {
                object->flagsD0 |= 4;
            }
        }
    }
}
