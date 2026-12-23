#include "game.h"

GameEntity *fn_8019D610(u32 id, int a);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);

/* While state95 is 0 or 1, spawns two objects of type 0x23B (0x8000 is a flag to fn_800C503C) with opposite x offsets
   each time timerAC reaches 4. */
void fn_80045480(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *node;
    GameWorldObject *object;

    if (e->state95 > 1) {
        return;
    }
    e->timerAC += step;
    if ((u32)e->timerAC > 3) {
        node = fn_8019D610(e->value84, 1);
        object = fn_800C503C(0x823B, 0x19, e->value84, 1);
        if (object != 0) {
            object->flagsD0 |= 0x2000;
            object->vector74.x = e->transform.rotation.x - node->transform.rotation.x - 1.5707964f;
            object->vector74.y = e->transform.rotation.y - node->transform.rotation.y;
            object->vector74.z = e->transform.rotation.z - node->transform.rotation.z;
            object->position.x = -6.8f;
            object->position.y = -14.0f;
            object->position.z = -17.2f;
            object->vector58.z = -10.0f;
            object->valueD4 = -1;
            object->value9C = 0.2f;
        }
        object = fn_800C503C(0x823B, 0x19, e->value84, 1);
        if (object != 0) {
            object->flagsD0 |= 0x2000;
            object->vector74.x = e->transform.rotation.x - node->transform.rotation.x - 1.5707964f;
            object->vector74.y = e->transform.rotation.y - node->transform.rotation.y;
            object->vector74.z = e->transform.rotation.z - node->transform.rotation.z;
            object->position.x = 6.8f;
            object->position.y = -14.0f;
            object->position.z = -17.2f;
            object->vector58.z = -10.0f;
            object->valueD4 = -1;
            object->value9C = 0.2f;
        }
        e->timerAC = 0.0f;
    }
}
