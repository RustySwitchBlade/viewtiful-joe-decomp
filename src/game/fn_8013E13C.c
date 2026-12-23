/* Frame-keyed calls for the cutscene that fn_8013C228 runs; it calls this at the end of its update. */
#include "game.h"

typedef struct {
    u8 pad0[0xA4];
    f32 valueA4; /* frame counter, advanced by fn_8013C228 */
    u8 padA8[0xD8 - 0xA8];
    GameEntity *objs[5]; /* 0xD8 */
} StageCtl;

/* A word of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x524F8];
    s32 value524F8; /* counted up by fn_801920F4 */
} GameCounter;
#define COUNTER (((GameCounter *)lbl_803381B0)->value524F8)

extern GameEntity lbl_802C6280;

s32 fn_8011825C(s32);
void fn_8000365C(s32);
void fn_800D8464(GameEntity *, s32);
s32 fn_80005378(s32, s32, f32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);

void fn_8013E13C(StageCtl *e) {
    GameEntity *a = e->objs[0];
    GameEntity *b = e->objs[1];
    GameEntity *c = e->objs[2];
    GameEntity *player = &lbl_802C6280;
    GameRecord2C *record = lbl_803381B0->records18;

    if (COUNTER == 1118) {
        fn_800D8464(player, fn_8011825C(0xA));
    }
    if (COUNTER == 1178) {
        fn_8000365C(fn_8011825C(0x48));
        lbl_803381B0->flagsA98 |= 0x40;
    }
    if (COUNTER == 2147) {
        fn_800D8464(player, fn_8011825C(0x12));
    }
    if (COUNTER == 1393) {
        fn_800D8464(c, fn_8011825C(0xE));
    }
    if (COUNTER == 2349) {
        fn_800D8464(player, fn_8011825C(0x1A));
    }
    if (COUNTER == 2674) {
        fn_800D8464(c, fn_8011825C(0x16));
    }
    if (COUNTER == 3072) {
        fn_800D8464(player, fn_8011825C(0x20));
    }
    if (COUNTER == 3394) {
        fn_800D8464(b, fn_8011825C(0xC));
    }
    if (COUNTER == 4689) {
        fn_800D8464(player, fn_8011825C(0x26));
    }
    if (COUNTER == 4772) {
        fn_800D8464(c, fn_8011825C(0x1C));
    }
    if (COUNTER == 2380) {
        fn_800D8464(c, fn_8011825C(0x30));
    }
    if (COUNTER == 5444) {
        fn_800D8464(player, fn_8011825C(0x2A));
    }
    if (COUNTER == 5656) {
        fn_800D8464(a, fn_8011825C(0x10));
    }
    if (COUNTER == 5827) {
        fn_800D8464(c, fn_8011825C(0x22));
    }
    if (COUNTER == 6042) {
        fn_800D8464(player, fn_8011825C(0x2E));
    }
    if (COUNTER == 6302) {
        fn_800D8464(c, fn_8011825C(0x28));
        fn_800D8464(player, fn_8011825C(0x44));
    }
    if (COUNTER == 6702) {
        fn_800D8464(b, fn_8011825C(0x14));
    }
    if (COUNTER == 7156) {
        fn_800D8464(player, fn_8011825C(0x32));
    }
    if (COUNTER == 7464) {
        fn_800D8464(c, fn_8011825C(0x2C));
    }
    if (COUNTER == 7946) {
        fn_800D8464(player, fn_8011825C(0x34));
    }
    if (COUNTER == 8653) {
        fn_800D8464(player, fn_8011825C(0x38));
    }
    if (e->valueA4 == 8875.0f) {
        fn_800D8464(player, fn_8011825C(0x3A));
    }
    if (e->valueA4 == 9005.0f) {
        fn_800D8464(player, fn_8011825C(0x3C));
    }
    if (COUNTER == 3092) {
        fn_8000365C(fn_8011825C(0x4C));
        lbl_803381B0->flagsA98 &= ~0x80000;
        record->value18 = -2.86f;
    }
    if (COUNTER == 7603) {
        fn_80005378(3, 0x14, 10.0f);
    }
    if (COUNTER == 7746) {
        fn_80005378(3, 0x14, 10.0f);
    }
    if (COUNTER == 7894) {
        fn_80005378(3, 0x14, 10.0f);
    }
    if (COUNTER == 8021) {
        fn_80005378(3, 0x14, 10.0f);
    }
    if (e->valueA4 == 9555.0f) {
        fn_800E28FC(0x4000000, 0, -1, 0x3C, 0);
    }
}
