#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

/* A node of the list at the entity's value84, linked through 0x84. */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

ModelNode *fn_8019D610(u32 id, s32);
void fn_8010F614(GameEntity *entity, s32, s32, s32);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void fn_800E348C(GameEntity *entity, s32, s32, s32, s32);

void fn_80192DA8(GameEntity *self, s32 on)
{
    GameEntity *player = &lbl_802C6280;
    ModelNode *node = fn_8019D610(player->value84, 1);
    u32 *flags17C;
    s16 i;

    if (on == 0) {
        AT(u32, self, 0x17C) &= ~0x78000000;
        fn_8010F614(player, 0, 0, 0);
        AT(u32, lbl_803381B0, 0xA74) &= ~0x20000000;
        fn_800EA618((u8 *)self + 0x250, NULL, -2);
        AT(u32, self, 0x178) &= ~0x00080000;
        player->flags7A8 &= ~0x20;
        self->transform.position.x = player->transform.position.x;
        self->transform.position.y = node->positionA0.y;
        self->transform.position.z = player->transform.position.z;
    } else {
        for (i = 0; i < 2; i++) {
            flags17C = (u32 *)((u8 *)player + 0x17C);
            *(u32 *)((u8 *)flags17C + (i << 2)) = 0;
        }
        AT(u32, lbl_803381B0, 0xA74) |= 0x20000000;
        fn_800EA618((u8 *)self + 0x250, player, 1);
        fn_800E348C(player, 0x5B, 0, 0, 0);
        AT(u32, self, 0x178) |= 0x00080000;
        player->flags7A8 |= 0x20;
    }
}
