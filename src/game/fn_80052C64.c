#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

/* 0.0f and -32000.0f are read as named words, not as literals: the original keeps only the
   address high half in r27 across both calls and loads 0.0f again after them, which is what a
   memory read does (a literal's value would be kept in a saved FPR instead). The section
   attribute keeps them out of small data, as the original's lis/@l addressing shows. */
extern f32 lbl_801FA67C __attribute__((section(".rodata")));
extern f32 lbl_801FA680 __attribute__((section(".rodata")));
typedef struct ShotTail {
    u8 pad0[0x2D4];
    f32 value2D4;
} ShotTail;

void PSMTXMultVec(f32 (*m)[4], GameVec3 *src, GameVec3 *dst);
void PSVECScale(GameVec3 *src, GameVec3 *dst, f32 scale);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);
f32 fn_800E9124(GameVec3 *, GameVec3 *);

void fn_80052C64(GameEntity *entity, f32 (*mtx)[4], GameVec3 *muzzle, GameVec3 *aim)
{
    GameVec3 offset;
    s32 flags;
    s32 kind;
    GameEntity *shot;

    PSMTXMultVec(mtx, muzzle, &offset);
    PSVECScale(&offset, &offset, entity->scale80);
    flags = 0x162013;
    if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
        flags = 0x162017;
    }
    if (entity->state95 == 2) {
        flags = 0x162017;
        kind = 0xB0;
    } else {
        kind = 0xBB;
    }
    shot = fn_8009F4E8(-1, flags, kind, 0, 0xFF, 0x202, lbl_801FA67C,
                       entity->transform.position.x + offset.x, entity->transform.position.y + offset.y,
                       entity->transform.position.z + offset.z, AT(u8, entity, 0x831), AT(u8, entity, 0x794));
    if (shot != NULL) {
        shot->flags7A8 &= ~1;
        PSMTXMultVec(mtx, aim, &offset);
        PSVECScale(&offset, &offset, entity->scale80);
        offset.x += entity->transform.position.x;
        offset.y += entity->transform.position.y;
        offset.z += entity->transform.position.z;
        AT(GameEntity *, shot, 0x7A4) = entity;
        shot->transform.rotation.x = -fn_800E9124(&shot->transform.position, &offset);
        shot->transform.rotation.y = lbl_801FA67C;
        shot->transform.rotation.z = lbl_801FA67C;
        ((ShotTail *)shot)->value2D4 = lbl_801FA680;
    }
}
