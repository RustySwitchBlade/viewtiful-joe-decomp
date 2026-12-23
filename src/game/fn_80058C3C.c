#include "game.h"
#include "game_entity.h"
extern const f32 lbl_801FAB88[];
extern const f32 lbl_801FAB8C[];
extern const f32 lbl_801FAB90[];
extern const f32 lbl_801FAB94[];
extern const f32 lbl_801FAB98[];
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(void *);
s32 fn_8019D630(void);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);

void fn_80058C3C(GameEntity *entity) {
    register f32 step __asm__("fr31") = lbl_803381B0->value52484;
    GameEntity *target = &lbl_802C6280;
    u16 angle;
    s32 turn;
    s32 random;
    u32 oldFlags;
    u32 oldObjectFlags;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0, 0, 1, 2);
        random = fn_8019D630();
        oldFlags = entity->flags8C;
        oldObjectFlags = entity->flags7A8;
        angle = *(u16 *)((u8 *)entity + 0x98);
        turn = (random & 0xF) + 30;
        *(s16 *)((u8 *)entity + 0x9C) = angle + turn;
        entity->flags8C = oldFlags & ~4;
        entity->flags7A8 = oldObjectFlags | 0x10;
        entity->valueA4 = lbl_801FAB88[0];
        entity->state92 = 1;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3 *)((u8 *)target + 0x60),
                                                    entity->transform.rotation.y, step * lbl_801FAB8C[0]);
        while (entity->transform.rotation.y >= lbl_801FAB90[0]) {
            entity->transform.rotation.y -= lbl_801FAB94[0];
        }
        while (entity->transform.rotation.y <= lbl_801FAB98[0]) {
            entity->transform.rotation.y += lbl_801FAB94[0];
        }
        break;
    }
}
