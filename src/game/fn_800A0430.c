#include "game.h"

GameWorldObject* fn_800C513C(int type, int a, GameVec3* position);
void fn_800FE8C0(GameEntity* entity, int a, int b);
f32 fn_8019D704(void);
void fn_800067D0(s8 group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 GameVec3* b, const GameVec3* c, int d);

/* Spawns an object of type 0x16D on every listed entity that passes the state and distance checks, sets its timer to
   240 and counts it; one more on the player if at most one passed; then two at offsets (0, 0, 180) and (0, 0, -180)
   put through fn_800067D0 with the player's position and rotation. pad9A[0] is the byte at 0x9A. */
void fn_800A0430(void) {
    GameEntity* player = &lbl_802C6280;
    GameEntity* entity;
    GameWorldObject* object;
    GameVec3 v;
    int count = 0;

    for (entity = lbl_803381B0->entityListC78; entity != NULL; entity = entity->next784) {
        if ((entity->flags8C & 7) == 7 && entity->kind90 == 1 &&
            (entity->state94 == 0xB || entity->state94 == 0 || entity->state94 == 0xA || entity->state94 == 0xC3 ||
             entity->state94 == 0xC2 || (entity->state94 == 9 && entity->pad9A[0] == 0) || entity->state94 == 8)) {
            f32 dy = entity->transform.position.y - player->transform.position.y;
            f32 dz = entity->transform.position.z - player->transform.position.z;
            if (dy < 0.0f) dy = -dy;
            if (dz < 1000.0f && dy < 1000.0f && dy > -100.0f) {
                object = fn_800C513C(0x16D, 1, &entity->vector19C);
                if (object != NULL) {
                    object->valueB4 = 208.0f;
                    object->flags10C = 0x1040100;
                    object->position90.z = 3.4f;
                    object->vector58.z = fn_8019D704() * 10.0f;
                }
                entity->timer7DC = 240.0f;
                fn_800FE8C0(entity, 1, 7);
                count++;
            }
        }
    }
    if (count <= 1) {
        object = fn_800C513C(0x16D, 1, &player->vector19C);
        if (object != NULL) {
            object->valueB4 = 208.0f;
            object->flags10C = 0x1040100;
            object->position90.z = 3.4f;
        }
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 180.0f;
    fn_800067D0(player->group794, player->flags8C & 0x80000, &player->transform.position, &player->transform.rotation,
                &v, &v, NULL, 0);
    object = fn_800C513C(0x16D, 1, &v);
    if (object != NULL) {
        object->valueB4 = 208.0f;
        object->flags10C = 0x1040100;
        object->position90.z = 3.4f;
        object->vector58.z = fn_8019D704() * 10.0f;
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -180.0f;
    fn_800067D0(player->group794, player->flags8C & 0x80000, &player->transform.position, &player->transform.rotation,
                &v, &v, NULL, 0);
    object = fn_800C513C(0x16D, 1, &v);
    if (object != NULL) {
        object->valueB4 = 208.0f;
        object->flags10C = 0x1040100;
        object->position90.z = 3.4f;
        object->vector58.z = fn_8019D704() * -10.0f;
    }
}
