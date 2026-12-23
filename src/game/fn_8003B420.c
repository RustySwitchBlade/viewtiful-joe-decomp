#include "game_entity.h"

int fn_8019D630(void);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
void fn_800C52FC(GameWorldObject* object, u32 a, int b, int c, int d, f32 e, f32 f, f32 g, f32 h);

/* Spawns a spinning debris object within +/-400 of origin in x and z */
GameWorldObject* fn_8003B420(const GameVec3* origin, int type) {
    GameVec3 position;
    GameWorldObject* object;

    position.x = origin->x + (f32)((s8)fn_8019D630() * 2 % 400);
    position.y = origin->y;
    position.z = origin->z + (f32)((s8)fn_8019D630() * 2 % 400);
    object = fn_800C513C(type + 0x8000, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, 5.0f, 0.0f, 0.0f);
        object->flags10C = 0x02000007;
        object->flagsD0 |= 0x80;
        object->vector74.x = 1.5707964f;
        object->vector74.y = (f32)(fn_8019D630() * 2 % 360) * 3.1415927f / 180.0f;
        if (fn_8019D630() & 1) {
            object->flagsD0 |= 4;
        }
        return object;
    }
    return NULL;
}
