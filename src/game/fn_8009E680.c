#include "game.h"

typedef struct Joint {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} Joint;

typedef struct Body {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0xA0 - 0x95];
    s16 countA0;
    u8 padA2[0x184 - 0xA2];
    GameVec3 position184;
    u8 pad190[0x194 - 0x190];
    f32 angle194;
    u8 pad198[0x1AC - 0x198];
    f32 angle1AC;
    u8 pad1B0[0x1B4 - 0x1B0];
    GameVec3 position1B4;
    u8 pad1C0[0x214 - 0x1C0];
    f32 angle214;
    u8 pad218[0x25C - 0x218];
    GameVec3 position25C;
    u8 pad268[0x2D4 - 0x268];
    f32 referenceY;
    u8 pad2D8[0x9D4 - 0x2D8];
    f32 value9D4;
    f32 value9D8;
    u8 pad9DC[0x9EC - 0x9DC];
    f32 value9EC;
    f32 value9F0;
    f32 value9F4;
    f32 value9F8;
    u8 pad9FC[0x1060 - 0x9FC];
    struct Body *owner1060;
} Body;

Joint *fn_8019D610(u32, s32);
void fn_8008BE94(GameVec3 *, f32, f32);
f64 fn_801B5398(f64);

/* Places the entity near joint 0 of its owner, with a height that swings by 10, or, when that joint is not found, at
   the owner's x and z and the entity's own referenceY. */
void fn_8009E680(Body *e) {
    Joint *joint;
    f64 y;

    if (e->owner1060 != NULL) {
        joint = fn_8019D610(e->owner1060->value84, 0);
        if (joint != NULL) {
            e->flags8C &= ~0x40000;
            e->transform.position = joint->positionA0;
            e->transform.position.x -= 5.0f;
            e->transform.position.y += e->value9D8;
            /* The original has the same call in both arms. */
            if (e->owner1060->state94 == 11) {
                fn_8008BE94(&e->transform.position, e->value9D4, e->owner1060->angle1AC);
            } else {
                fn_8008BE94(&e->transform.position, e->value9D4, e->owner1060->angle1AC);
            }
            e->countA0 += 3;
            if (e->countA0 > 360) {
                e->countA0 = 0;
            }
            y = e->transform.position.y;
            e->transform.position.y = y + fn_801B5398(e->countA0 * 3.14159274f / 180.0f) * 10.0;
            e->position25C = e->transform.position;
            e->position184 = e->position25C;
            e->position1B4 = e->position184;
            e->angle194 = e->transform.rotation.y = e->owner1060->angle214;
            e->value9EC = e->owner1060->position184.x;
            e->value9F0 = e->owner1060->position184.y;
            e->value9F4 = e->owner1060->position184.z;
            e->value9F8 = e->owner1060->referenceY;
        } else {
            e->flags8C |= 0xC0000;
            e->position184 = e->owner1060->position184;
            e->transform.position = e->position184;
            e->position25C = e->transform.position;
            e->position184 = e->position25C;
            e->position1B4 = e->position184;
            e->angle194 = e->transform.rotation.y = e->owner1060->angle214;
            e->transform.position.y = e->referenceY;
        }
    }
}
