#include "game.h"
#include "game_entity.h"

typedef struct LinkedEntity {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x250 - 0x90];
    u8 link250[0x304 - 0x250];
    u32 *flags304;
    u8 pad308[0x7A8 - 0x308];
    u32 flags7A8;
} LinkedEntity;

typedef struct SpawnerEntity {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0xDC - 0x92];
    void *entityDC;
    LinkedEntity *entityE0;
    LinkedEntity *entityE4;
} SpawnerEntity;

void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
LinkedEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800EA618(void *link, void *entity, s32 mode);
void fn_800FE8C0(LinkedEntity *, s32, s32);
void fn_8014B8EC(void *);
s32 fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);

/* State 0 spawns the three entities, links the pair to the first one and
 * places them; state 1 updates the pair until flag 0x04000000 of flagsAA8 is set. */
void fn_8014B26C(SpawnerEntity *e)
{
    switch (e->state91) {
    case 0:
        if (e->entityDC == NULL) {
            e->entityDC = fn_800F47C8(-1, 0x40007, 0x2F, 0, 0, 0.0f, -40.0f, 690.0f, 3240.0f, 0x202, 0);
        }
        if (e->entityE0 == NULL) {
            e->entityE0 = fn_8009F3C4(-1, 0x2B747, 0x3B, 0, 0xFF, 0.0f, 0.0f, 353.0f, 0.0f, 0x202, 0xFF, 0);
        }
        if (e->entityE4 == NULL) {
            e->entityE4 = fn_8009F3C4(-1, 0x2B747, 0x3B, 0, 0xFF, 0.0f, 0.0f, 353.0f, 0.0f, 0x202, 0xFF, 0);
        }
        if (e->entityDC != NULL && e->entityE0 != NULL && e->entityE4 != NULL) {
            LinkedEntity *left = e->entityE0;
            LinkedEntity *right = e->entityE4;

            fn_800EA618(left->link250, e->entityDC, 0);
            fn_800EA618(right->link250, e->entityDC, 0);
            left->flags7A8 |= 0x30;
            right->flags7A8 |= 0x30;
            *left->flags304 &= ~0x04000000;
            *right->flags304 &= ~0x04000000;
            left->transform.position.z = 770.0f;
            right->transform.position.z = -740.0f;
            left->flags8C |= 0x2000;
            right->flags8C |= 0x2000;
            fn_800FE8C0(left, 6, 0);
            fn_800FE8C0(right, 6, 0);
            e->state91++;
        }
        break;
    case 1:
        fn_8014B8EC(e->entityE0);
        fn_8014B8EC(e->entityE4);
        if (lbl_803381B0->flagsAA8 & 0x04000000) {
            fn_80129D10(1, 0x21);
            fn_8018A344(1, 3);
            fn_8009FEC0(0x3B, 3, 6);
            fn_8009FEC0(0x92, 3, 6);
            fn_8009FEC0(0x88, 3, 6);
            fn_8009FEC0(0x30, 3, 6);
            fn_8009FEC0(0x31, 3, 6);
            fn_8009FEC0(0x9C, 3, 6);
            fn_8009FEC0(0x9D, 3, 6);
            fn_8009FEC0(0x7D, 3, 6);
            fn_8009FEC0(0x1C, 4, 6);
            e->kind90 = 1;
            e->state91 = 0;
        }
        break;
    }
}
