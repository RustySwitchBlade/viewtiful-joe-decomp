#include "game.h"
void* fn_800C513C(s32, s32, GameVec3*);
void fn_800EA618(void*, void*, s32);
void fn_801A8D30(void* object, f32 value)
{
    GameVec3 zero;
    void* entity;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    entity = fn_800C513C(14, 19, &zero);
    if (entity != 0) {
        fn_800EA618((u8*)entity + 0x258, object, -1);
        *(f32*)((u8*)entity + 0x98) = value;
        *(void**)((u8*)object + 0x774) = entity;
    }
}
