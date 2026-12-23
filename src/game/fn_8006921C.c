#include "game.h"

void fn_80067FB8(s32);
void fn_80068E90(s32, s32);
void fn_800A3F44(s32, s32);
void fn_800FA450(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_8019D960(s32);

void fn_8006921C(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    fn_800A3F44(arg0, 1);
    fn_800FE8C0(arg0, 1, 3);
    fn_80068E90(arg0, 2);
    fn_800FA450(((u8 *)player), 1);
    if ((*(s32 *)((u8 *)arg0 + 0xA14)) & 0x10000) {
        fn_80067FB8(arg0);
        fn_80068E90(arg0, 0xA);
        (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) & 0xFFFEFFFF);
        fn_800FE8C0(arg0, 1, 0xB);
        return;
    }
    fn_8019D960(arg0);
}
