#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct HitBox {
    s32 id;
    GameVec3 position;
    u8 pad10[0xC];
    GameVec3 size;
    u8 pad28[0x10];
} HitBox;

extern HitBox lbl_8021C88C;
f32 fn_800E90EC(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32 x);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
void fn_800DD9A0(GameEntity *entity, HitBox *box);

void fn_80099700(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    HitBox box;

    if (sqrtf(fn_800E90EC((GameVec3 *)((u8 *)player + 0x19C), (GameVec3 *)((u8 *)entity + 0x19C))) > 500.0f) {
        return;
    }
    if (sqrtf(AT(f32, player, 0x1A0) - AT(f32, entity, 0x1A0)) > 500.0f) {
        return;
    }
    if ((lbl_803381B0->flagsAA4 & 0x40000000) && (AT(u32, entity, 0xA14) & 0x48000000) == 0x48000000) {
        fn_800FE970(player, entity, 0, (GameVec3 *)((u8 *)entity + 0x7AC), AT(f32, entity, 0x7B8), 0x04000000, 10);
    }
    if ((AT(u32, entity, 0xA14) & 0x28000000) == 0x28000000) {
        box = lbl_8021C88C;
        box.position = AT(GameVec3, entity, 0x7AC);
        box.size = AT(GameVec3, entity, 0x7B8);
        fn_800DD9A0(entity, &box);
    }
}
