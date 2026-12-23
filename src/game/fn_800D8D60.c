#include "game.h"

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[0x18];
    u32 pressed;
} PadState;

extern GameEntity lbl_802C6280;
extern PadState lbl_8026E940;

s32 fn_801126EC(void);
void fn_80005DB0(s32);
void fn_801A86EC(GameVec3 *);
void fn_8018B200(void);
void fn_80189D1C(s32);
void fn_800D74F0(void);
void fn_800E2AB4(void);
void fn_8018DD8C(void);
void fn_800D8590(void);
void fn_8018B024(void);
void UpdateVfxPowers(GameEntity *);
void fn_800FBEAC(GameEntity *);
void fn_800D907C(s32);
void fn_800E6F30(s32, s32);
void fn_8010D424(s32);
void fn_800FDAE8(GameEntity *);
void fn_800A3898(void);
void fn_8009F984(s8);
void fn_8009FB28(s8);
void fn_800A3350(void);
void fn_800F4AF0(void);
void fn_800C46C4(void);
void fn_80007738(void);
void fn_800D90E8(s32);
void fn_800DA3EC(void);
void fn_800036E8(void);
void fn_80003FEC(void);
void fn_800DAB60(void);
void fn_8011C268(void);
void fn_800D9234(void);
void fn_800E0178(void);
void fn_800E7014(void);
void fn_80192D40(void);
void fn_8012A668(void);
void fn_801A910C(void);
void fn_800A3BF0(void);
void fn_800DA38C(void);
void fn_800E23A0(s32);
void fn_800DD43C(void);

/* Runs one step of the game's update functions; bits of flagsA80 turn some of them off. Unless mode is 1 or
   flags574 has 0x20000, it does nothing when fn_801126EC returns nonzero. */
void fn_800D8D60(s32 mode)
{
    GameEntity *player = &lbl_802C6280;

    if (!(lbl_803381B0->flags574 & 0x20000) && mode != 1 && fn_801126EC()) {
        return;
    }
    fn_80005DB0(2);
    fn_801A86EC(&player->transform.position);
    fn_8018B200();
    if (!(lbl_803381B0->flagsA80 & 0x4000000)) {
        fn_80189D1C(mode);
        fn_800D74F0();
        fn_800E2AB4();
        fn_8018DD8C();
        fn_800D8590();
    }
    fn_8018B024();
    fn_80005DB0(0);
    if (mode == 0) {
        UpdateVfxPowers(&lbl_802C6280);
        fn_800FBEAC(&lbl_802C6280);
    }
    fn_800D907C(mode);
    if (lbl_803381B0->flagsA80 & 0x2000000) {
        if (!(lbl_803381B0->flagsA80 & 0x80)) {
            lbl_803381B0->flagsA80 |= 0x80;
            fn_800E6F30(0, 0);
        }
    } else {
        lbl_803381B0->flagsA80 &= ~0x80;
    }
    if (!(lbl_803381B0->flagsA80 & 0x2000000)) {
        fn_8010D424(0);
        if (lbl_803381B0->flagsAA4 & 0x8000000) {
            u32 pressed = lbl_8026E940.pressed;

            lbl_8026E940.pressed = 0;
            if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
                fn_8010D424(1);
                fn_8010D424(1);
            }
            lbl_8026E940.pressed = pressed;
        }
    }
    fn_800FDAE8(&lbl_802C6280);
    if (lbl_803381B0->flagsA80 & 0x800000) {
        if (!(lbl_803381B0->flagsA80 & 4)) {
            lbl_803381B0->flagsA80 |= 4;
            fn_800E6F30(0, 1);
        }
    } else {
        lbl_803381B0->flagsA80 &= ~4;
    }
    if (!(lbl_803381B0->flagsA80 & 0x800000)) {
        fn_800A3898();
        fn_8009F984(mode);
        fn_800E6F30(0, 1);
    } else {
        fn_8009FB28(mode);
    }
    fn_800A3350();
    if (!(lbl_803381B0->flagsA80 & 0x400000)) {
        fn_800F4AF0();
    }
    if (!(lbl_803381B0->flagsA80 & 0x100000)) {
        fn_800C46C4();
    }
    fn_80007738();
    fn_80005DB0(1);
    fn_800D90E8(mode);
    if (!(lbl_803381B0->flagsA80 & 0x40000000)) {
        fn_800DA3EC();
    }
    fn_800036E8();
    if (!(lbl_803381B0->flagsA80 & 0x20000000)) {
        fn_80003FEC();
    }
    fn_800DAB60();
    if (!(lbl_803381B0->flagsA80 & 0x200000)) {
        fn_8011C268();
    }
    fn_800D9234();
    if (!(lbl_803381B0->flagsA80 & 0x2000000)) {
        fn_800E6F30(0, 0);
        if ((lbl_803381B0->flagsAA4 & 0x8000000) && !(lbl_803381B0->flagsA70 & 0x8000000)) {
            fn_800E6F30(1, 0);
            fn_800E6F30(1, 0);
        }
    }
    if (!(lbl_803381B0->flagsA80 & 0x800000)) {
        fn_800E6F30(0, 1);
    }
    fn_800E0178();
    fn_800E7014();
    fn_80192D40();
    fn_8012A668();
    fn_801A910C();
    fn_800A3BF0();
    fn_800DA38C();
    fn_800E23A0(1);
    fn_800DD43C();
}
