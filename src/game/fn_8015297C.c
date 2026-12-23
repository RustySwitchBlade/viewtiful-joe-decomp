#include "game.h"

/* Entity fields game_entity.h does not name. */
typedef struct {
    u8 pad0[0x2C4];
    u32 flags2C4;
    u8 pad2C8[0x804 - 0x2C8];
    s32 value804;
} EntityView;
#define VIEW(e) ((EntityView *)(e))

/* Words of Game that game.h does not name. */
typedef struct {
    GameEntity *actors0;
    u8 pad4[0x120 - 0x4];
    u32 flags120;
    u8 pad124[0xA74 - 0x124];
    u32 flagsA74;
    u8 padA78[0x52432 - 0xA78];
    u8 value52432;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

GameEntity *fn_800F49B4(s32);
GameEntity *fn_8009F844(s32);
void fn_8019C7CC(void *);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_800D75D4(s32);
void fn_8018A744(void *, s32);
void fn_800050EC(s32, s32, s32);
void fn_8010F614(GameEntity *, s32, s32, s32);
void fn_8012A1C0(s32);
void fn_800FE8C0(void *, s32, s32);

/* Third step function of the table lbl_80240C84, after fn_80152B30: clears the bits of flagsA98 and
   flags2C4 that fn_80152B30 set, among others, then sets the controller's state to 3. */
void fn_8015297C(void *e)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj = fn_800F49B4(8);
    GameEntity *boss = fn_8009F844(0xBE);

    if (boss != NULL) {
        boss->flags7A8 |= 0x80000000;
    }
    if (obj != NULL) {
        fn_8019C7CC(obj);
    }
    if (lbl_803381B0->flagsA70 & 4) {
        fn_800FE8D8(player, 1, 0xF, 0, 1);
        fn_800D75D4(0xB);
    } else {
        fn_800FE8D8(player, 1, 0xF, 0, 1);
    }
    fn_8018A744(e, 0);
    fn_800050EC(0, 1, 0);
    lbl_803381B0->flagsA98 &= ~0x80000000;
    GAME_WORDS->flagsA74 &= ~0x20000000;
    VIEW(player)->flags2C4 &= ~0x40000;
    VIEW(GAME_WORDS->actors0)->flags2C4 &= ~0x40000;
    GAME_WORDS->value52432 = 1;
    fn_8010F614(player, 0, 0, 0);
    player->flags7A8 &= ~0x20;
    GAME_WORDS->flags120 |= 0x40000000;
    obj = fn_800F49B4(0x61);
    if (obj != NULL) {
        obj->position184 = player->position184;
        VIEW(obj)->value804 = 1;
    }
    lbl_803381B0->flagsA98 &= ~0x400;
    lbl_803381B0->flagsA78 &= ~0x100000;
    lbl_803381B0->flagsA98 &= ~0x100;
    fn_8012A1C0(0);
    fn_800FE8C0(e, 3, 0);
}
