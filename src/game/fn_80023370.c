#include "game.h"
#include "game_entity.h"

typedef struct AnimState {
    u8 pad0[0x28];
    f32 frame;
} AnimState;

GameWorldObject* fn_800C513C(int type, int a, void* owner);
u32 fn_8019D630(void);

/* Footstep dust: on frames 5, 11 and 17 while airborne enough, spawns type-0x204 puffs */
void fn_80023370(GameEntity* entity, int both) {
    AnimState* anim = (AnimState*)((u8*)entity + 0xCC);
    GameWorldObject* puff;
    GameVec3 v;
    u32 i;
    f32 drop;
    f32 fi;
    f32 offset;

    if ((u32)anim->frame != 5 && (u32)anim->frame != 0xB && (u32)anim->frame != 0x11) {
        return;
    }
    if (both != 0) {
        drop = entity->referenceY - entity->transform.position.y;
        if (drop > -210.0f) {
            for (i = 0; i <= 1; i++) {
                fi = i;
                v.x = entity->transform.position.x;
                offset = fi * 45.0f;
                v.y = entity->referenceY;
                v.z = entity->transform.position.z - drop - offset;
                puff = fn_800C513C(0x204, 1, &v);
                if (puff != NULL) {
                    puff->flagsD0 |= 0x2000;
                    puff->flags248 |= 0x40000;
                    puff->group24C = entity->group794;
                    puff->vector58.x = -2.0f;
                    puff->vector58.z = 6.0f;
                    puff->position90.z = fi * 0.2f + 1.5f;
                    puff->value24D = fn_8019D630() & 3;
                }
                v.x = entity->transform.position.x;
                v.y = entity->referenceY;
                v.z = entity->transform.position.z + drop + offset;
                puff = fn_800C513C(0x204, 1, &v);
                if (puff != NULL) {
                    puff->flagsD0 |= 0x2004;
                    puff->flags248 |= 0x40000;
                    puff->group24C = entity->group794;
                    puff->vector58.x = -2.0f;
                    puff->vector58.z = -6.0f;
                    puff->position90.z = fi * 0.2f + 1.5f;
                    puff->value24D = fn_8019D630() & 3;
                }
            }
        }
    } else {
        drop = entity->referenceY - entity->transform.position.y;
        if (drop > -210.0f) {
            if (entity->transform.rotation.y < 1.5707964f) {
                for (i = 0; i <= 1; i++) {
                    v.x = entity->transform.position.x;
                    v.y = entity->referenceY;
                    fi = i;
                    v.z = entity->transform.position.z - drop - fi * 45.0f;
                    puff = fn_800C513C(0x204, 1, &v);
                    if (puff != NULL) {
                        puff->flagsD0 |= 0x2000;
                        puff->flags248 |= 0x40000;
                        puff->group24C = entity->group794;
                        puff->vector58.x = -2.0f;
                        puff->vector58.z = 6.0f;
                        puff->position90.z = fi * 0.2f + 1.5f;
                        puff->value24D = fn_8019D630() & 3;
                    }
                }
            } else {
                for (i = 0; i <= 1; i++) {
                    v.x = entity->transform.position.x;
                    v.y = entity->referenceY;
                    fi = i;
                    v.z = fi * 45.0f + (entity->transform.position.z + drop);
                    puff = fn_800C513C(0x204, 1, &v);
                    if (puff != NULL) {
                        puff->flagsD0 |= 0x2004;
                        puff->flags248 |= 0x40000;
                        puff->group24C = entity->group794;
                        puff->vector58.x = -2.0f;
                        puff->vector58.z = -6.0f;
                        puff->position90.z = fi * 0.2f + 1.5f;
                        puff->value24D = fn_8019D630() & 3;
                    }
                }
            }
        }
    }
}
