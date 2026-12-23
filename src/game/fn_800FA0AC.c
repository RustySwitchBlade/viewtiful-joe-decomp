#include "game.h"

typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

typedef struct SpriteData {
    u8 pad0[0x14];
    GameVec3 position14;
} SpriteData;

typedef struct Sprite {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x114 - 0x9C];
    SpriteData data;
} Sprite;

typedef struct Player {
    u8 pad0[0x104C];
    Sprite *sprite104C;
    u8 pad1050[0x105C - 0x1050];
    Sprite *sprite105C;
    Sprite *sprite1060;
    u8 pad1064[0x28FF - 0x1064];
    u8 count28FF;
} Player;

ModelNode *fn_8019D610(u32, s32);
void fn_8019CAC0(void *);
void fn_8019D768(GameVec3, GameVec3 *);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_800FA434(void);
void fn_8010EC3C(Sprite *, s32);
s32 fn_80129D10(s32, s32);

/* fn_800F9DD4's last constant, read there by name: it fills the 8-aligned start of this pool. */
const f32 lbl_80202DE0 __attribute__((section(".rodata"))) = 0.08f;

/* Raises the player's byte at 0x28FF (99 at most) and makes the call for its old value. From 2 on it replaces the
   sprite at 0x104C and shows the byte as one or two digits with the sprites at 0x1060 (tens) and 0x105C (ones). */
void fn_800FA0AC(GameEntity *e) {
    Player *player = (Player *)&lbl_802C6280;
    ModelNode *node = fn_8019D610(e->value84, 0);
    GameVec3 position;
    Sprite *sprite;
    s32 id;
    u32 offset;

    if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
        fn_800FA434();
        return;
    }
    lbl_803381B0->value5245A = 1;
    switch (player->count28FF) {
    case 0:
        fn_80129D10(0, 0x61);
        break;
    case 1:
        fn_80129D10(0, 0x62);
        break;
    case 2:
        fn_80129D10(0, 0x63);
        break;
    case 3:
        fn_80129D10(0, 0x66);
        break;
    default:
        fn_80129D10(0, 0x67);
        break;
    }
    player->count28FF++;
    if (player->count28FF > 99) {
        player->count28FF = 99;
        return;
    }
    if (player->count28FF > 1) {
        position = node->positionA0;
        position.y += 40.0f;
        fn_8019D768(position, &position);
        sprite = player->sprite104C;
        if (sprite != NULL) {
            fn_8019CAC0(sprite);
        }
        sprite = fn_800C5228(0x52, 0x2F, &position, 10);
        if (sprite != NULL) {
            SpriteData *data = &sprite->data;

            fn_8010EC3C(sprite, 0);
            data->position14.x = 315.0f;
            data->position14.y = 110.0f;
            data->position14.z = 0.0f;
        }
        player->sprite104C = sprite;
        offset = 10;
        position.x += offset;
        position.y += 4.0f;
        if (player->count28FF > 9) {
            sprite = player->sprite1060;
            id = player->count28FF / 10 + 0xF2;
            if (sprite != NULL) {
                fn_8019CAC0(sprite);
            }
            sprite = fn_800C5228(id, 0x2F, &position, 9);
            if (sprite != NULL) {
                SpriteData *data = &sprite->data;

                fn_8010EC3C(sprite, 0);
                sprite->value98 = 1.3f;
                data->position14.x = offset + 315;
                data->position14.y = 114.0f;
                data->position14.z = 0.0f;
            }
            player->sprite1060 = sprite;
            offset = 38;
            position.x += 28.0f;
        }
        sprite = player->sprite105C;
        id = player->count28FF % 10 + 0xF2;
        if (sprite != NULL) {
            fn_8019CAC0(sprite);
        }
        sprite = fn_800C5228(id, 0x2F, &position, 9);
        if (sprite != NULL) {
            SpriteData *data = &sprite->data;

            fn_8010EC3C(sprite, 0);
            sprite->value98 = 1.3f;
            data->position14.x = offset + 315;
            data->position14.y = 114.0f;
            data->position14.z = 0.0f;
        }
        player->sprite105C = sprite;
    }
}
