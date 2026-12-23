#include "game.h"
#include "game_entity.h"

int fn_8019D630(void);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
void fn_800C52FC(GameWorldObject* object, u32 a, int b, int c, int d, f32 e, f32 f, f32 g, f32 h);

/* Emits a particle at a random offset every 1/value52478 frames */
GameWorldObject* fn_8003B5FC(GameVec3* position, int size, int rangeX, int rangeY, int rangeZ, int type) {
    Game* game = lbl_803381B0;
    u32 interval = 1.0f / game->value52478;
    GameWorldObject* object;

    if (game->frameCount % interval == 0) {
        position->x += (f32)((s8)fn_8019D630() % rangeX);
        position->y += (f32)((s8)fn_8019D630() % rangeY);
        position->z += (f32)((s8)fn_8019D630() % rangeZ);
        object = fn_800C513C(type + 0x8000, 0, position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, (f32)(fn_8019D630() % size + 1), 0.0f, 0.0f);
            object->flags10C = 0x02000007;
            object->vector74.y = (f32)(fn_8019D630() * 2 % 360) * 3.1415927f / 180.0f;
            object->vector74.z = (f32)(fn_8019D630() * 2 % 360) * 3.1415927f / 180.0f;
            if (fn_8019D630() & 1) {
                object->flagsD0 |= 4;
            }
            return object;
        }
    }
    return NULL;
}
