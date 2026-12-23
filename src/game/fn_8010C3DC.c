#include "game.h"

/* The part of the player at 0xCC. */
typedef struct PlayerPart {
    u8 pad0[0xC];
    u16 flagsC;
} PlayerPart;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 state93;
    u8 pad94[0xA4 - 0x94];
    f32 valueA4;
    u8 padA8[0xCC - 0xA8];
    PlayerPart partCC;
    u8 padDA[0x7E7 - 0xDA];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x830 - 0x7F4];
    u8 value830;
    u8 pad831[0xFB0 - 0x831];
    GameEntity *entityFB0;
    u8 padFB4[0x10D2 - 0xFB4];
    s16 value10D2;
    s16 value10D4;
    u8 pad10D6[0x10D8 - 0x10D6];
    f32 value10D8;
    u8 pad10DC[0x10E0 - 0x10DC];
    s16 value10E0;
    u8 pad10E2[0x10FC - 0x10E2];
    s16 value10FC;
    s16 value10FE;
    u8 pad1100[0x28A0 - 0x1100];
    f32 value28A0;
    s16 value28A4;
    u8 value28A6;
    u8 value28A7;
    u8 pad28A8[0x28F6 - 0x28A8];
    s16 value28F6;
} Player;

extern u32 lbl_8026E958[];

s32 fn_800E348C(Player *, s32, s32, s32, s32);
s32 fn_800E36CC(Player *);
void fn_800FE634(Player *, s32);
void fn_800FE8C0(Player *, s32, s32);
void fn_800FE8D8(Player *, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8019BF80(s32);
u32 fn_8019D630(void);

/* Handler for the player's state92 steps 0 to 3. Step 0 sets the fields up and gives value10E0 the count 10;
   step 1 lowers the count while a 0x0F0F000F bit of lbl_8026E958 is set, and goes on to step 2 when the count
   runs out, when fn_800E36CC returns non-zero with value28A6 clear, or when entityFB0 is missing, has not both
   low bits of flags8C, or is 180 (z) or 140 (y) away; while it is nearer than that, the player takes over its y position.
   The distance test and the y position are skipped for three state94 values of entityFB0 while its state97 is 3.
   Step 3 sets a new state once fn_800E36CC returns non-zero. */
void fn_8010C3DC(Player *player)
{
    PlayerPart *part = &player->partCC;
    GameEntity *entity = player->entityFB0;
    f32 dz;
    f32 dy;

    switch (player->state92) {
    case 0:
        fn_80129D10(0, 0x19);
        fn_800E348C(player, 0x48, 0, 1, 2);
        fn_800FE634(player, 0);
        player->value28F6 = 1;
        player->state7E7 = 0;
        player->flags7E8 = 0;
        player->value7EC = 0.0f;
        player->value7F0 = 0.0f;
        player->value10FC = 0;
        player->value10FE = 0;
        player->value10D2 = 0;
        player->value10D4 = 0;
        player->value10D8 = 0.0f;
        player->value830 = 0;
        lbl_803381B0->flagsA78 &= ~0x40000000;
        lbl_803381B0->flagsA80 &= ~0x10000000;
        player->value10E0 = 10;
        player->flags8C |= 0x2000000;
        player->valueA4 = 180.0f;
        fn_8019BF80(2);
        player->state92++;
        /* fall through */
    case 1:
        if (lbl_8026E958[0] & 0x0F0F000F) {
            player->state93 = 7;
            player->value10E0--;
        }
        if (player->state93 != 0) {
            player->state93--;
            part->flagsC |= 4;
        } else {
            part->flagsC &= ~4;
        }
        if (player->value10E0 <= 0) {
            player->state92 = 2;
        }
        if (fn_800E36CC(player) && (player->value10E0 <= 0 || player->value28A6 == 0)) {
            player->state92 = 2;
        }
        if (entity == NULL || (entity->flags8C & 3) != 3) {
            player->state92 = 2;
            break;
        }
        if ((entity->state94 == 0x10 && entity->state97 == 3) ||
            (entity->state94 == 0x15 && entity->state97 == 3) ||
            (entity->state94 == 0xA4 && entity->state97 == 3)) {
            break;
        }
        dz = entity->transform.position.z - player->position60.z;
        if (dz < 0.0f) {
            dz = -dz;
        }
        dy = entity->transform.position.y - player->position60.y;
        if (dy < 0.0f) {
            dy = -dy;
        }
        if (dz >= 180.0f || dy >= 140.0f) {
            player->state92 = 2;
        } else {
            player->position60.y = entity->transform.position.y;
        }
        break;
    case 2:
        fn_800E348C(player, 0x47, 0, 0, 2);
        player->flags8C &= ~0x2000000;
        if (fn_8019D630() & 1) {
            fn_80129D10(0, 0x2F);
        }
        player->value28A4 = 0;
        player->value28A6 = 0;
        player->value28A0 = 1.0f;
        player->value28A7 = 0;
        fn_8019BF80(6);
        player->state92++;
        /* fall through */
    case 3:
        if (fn_800E36CC(player)) {
            player->value830 = 0;
            if (player->state7E7 != 0) {
                fn_800FE8D8(player, 1, 15, 0, 1);
            } else {
                fn_800FE8C0(player, 1, 0);
            }
        }
        break;
    }
}
