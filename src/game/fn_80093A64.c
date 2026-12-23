#include "game.h"
#include "game_entity.h"

s32 fn_80005378(s32, s32, f32);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
GameEntity *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32 x);

/* Creates object 0x128 at (0, 160, 80) in the entity's space, then an actor owned by it (0x7E if state95 is 0,
   else 0x8D) whose value7EC and speed7F0 scale with the entity's distance from lbl_802C6280. */
void fn_80093A64(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 pos;
    GameMatrix m;
    GameEntity *object;
    GameEntity *spawned;
    f32 scale;

    fn_80005378(2, 0x14, 5.0f);
    pos.x = 0.0f;
    pos.y = 160.0f;
    pos.z = 80.0f;
    PSMTXMultVec((f32(*)[4])entity, &pos, &pos);
    object = fn_800C513C(0x128, 0, &pos);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xF0, 8, 2, 0.96f, 2.0f, 0.06f, 0.0f);
    }
    pos.x = 0.0f;
    pos.y = 140.0f;
    pos.z = 80.0f;
    fn_800F89C4(m, entity->transform.rotation);
    PSMTXMultVec(m, &pos, &pos);
    PSVECAdd(&pos, &entity->transform.position, &pos);
    spawned = fn_8009F3C4(-1, 0x6B747, entity->state95 == 0 ? 0x7E : 0x8D, 0, 0xFF, entity->transform.rotation.y,
                          pos.x, pos.y, pos.z, 0x202, 0xFF, entity->group794);
    if (spawned != NULL) {
        fn_800FE8D8(spawned, 1, 1, 1, 0);
        spawned->owner1060 = entity;
        spawned->referenceY = -32000.0f;
        scale = sqrtf(fn_800E90A4(&entity->transform.position, &player->transform.position)) / 500.0f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        if (scale < 0.2f) {
            scale = 0.2f;
        }
        spawned->value7EC = scale * 12.0f;
        spawned->speed7F0 = scale * 10.0f;
        spawned->flags7E8 = 0x80000100;
        if (spawned->transform.rotation.y <= 1.5707964f) {
            spawned->flags7E8 = 0x82000100;
        } else {
            spawned->flags7E8 = 0x81000100;
        }
    }
}
