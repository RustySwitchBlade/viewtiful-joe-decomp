#include "game_entity.h"

GameWorldObject* fn_800C513C(int type, int a, void* owner);
void fn_800C52FC(GameWorldObject* object, u32 flags, int a, int b, int c, f32 x, f32 y, f32 z, f32 w);
int fn_8019D630(void);

void fn_8003C870(void* owner, const GameVec3* position, const GameVec3* vector, int flag) {
    GameWorldObject* object = fn_800C513C(0x248, 0, owner);

    if (object == NULL) {
        return;
    }
    fn_800C52FC(object, 0x8000, 0xF0, 0x10, 0, 0.96f, 5.0f, 0.0f, 0.0f);
    object->flags10C = 0x02000007;
    object->flagsD0 |= 0x80;
    object->position90.x = position->x;
    object->position90.y = position->y;
    object->position90.z = position->z;
    object->vector74 = *vector;
    if (flag) {
        object->flagsD0 |= 2;
    }
    if (fn_8019D630() & 1) {
        object->flagsD0 |= 4;
    }
}
