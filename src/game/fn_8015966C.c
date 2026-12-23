#include "game.h"
#include "game_entity.h"

/* Only the field this function touches. */
typedef struct GameFlags124 {
    u8 pad0[0x124];
    u32 flags124;
} GameFlags124;

void fn_8012A1C0(s32 index);
s32 fn_8012A200(s32 index);
void fn_800FE8C0(GameEntity *entity, s32, s32);
void fn_8018B500(s32, s32, s32);
void fn_8018A744(GameEntity *entity, s32);
void fn_8012A0E4(s32 index, s32 id);
void fn_8019CF9C(GameEntity *entity);
s32 fn_8018AC50(GameEntity *entity, GameVec3 *pos, GameVec3 *rot);
extern void (*lbl_802438B8[])(GameEntity *entity);

/* Stage-script step: waits for the handle in slot 0 to finish, then places the player and the script's actor and clears the script. */
void fn_8015966C(GameEntity *entity)
{
    GameVec3 pos = { 0.0f, 0.0f, 910.0f };
    GameEntity *actor = *(GameEntity **)((u8 *)entity + 0xD8);
    GameEntity *player = &lbl_802C6280;

    switch (entity->state91) {
    case 0:
        fn_8012A1C0(0);
        entity->state91++;
        break;
    case 1:
        if (fn_8012A200(0) != 0) {
            actor->flags8C |= 4;
            actor->referenceY = 0.0f;
            actor->position184.y = 0.0f;
            actor->position184.z = 1275.0f;
            player->position184 = pos;
            actor->flags17C = (actor->flags17C | 0x00180000) & ~0x00060000;
            ((GameFlags124 *)lbl_803381B0)->flags124 |= 0x04000000;
            fn_800FE8C0(actor, 1, 1);
            fn_8018B500(0x71, 3, 1);
            fn_8018A744(entity, 1);
            fn_8012A0E4(0, 3);
            actor->flags7A8 = (actor->flags7A8 & ~0x20) | 1;
            fn_8019CF9C(entity);
        }
        break;
    }
}

/* Runs the handler for state91 from lbl_802438B8. When fn_8018AC50 returns nonzero (it has then moved the player to pos and rot), sets kind90 to 2 and state91 to 0 instead. */
void fn_801597B8(GameEntity *entity)
{
    GameVec3 pos = { 0.0f, 0.0f, 910.0f };
    GameVec3 rot = { 0.0f, 3.1415927f, 0.0f };

    if (fn_8018AC50(entity, &pos, &rot) != 0) {
        fn_800FE8C0(entity, 2, 0);
    } else {
        if (entity->state91 == 0) {
            lbl_802C6280.referenceY = 0.0f;
        }
        lbl_802438B8[entity->state91](entity);
    }
}
