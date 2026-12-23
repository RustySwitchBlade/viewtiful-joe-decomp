#include "game.h"

void fn_80003FEC();
void fn_80005DB0(s32);
void fn_800C46C4();
void fn_80189D1C();

void fn_800D9044(void) {
    fn_80189D1C();
    fn_80005DB0(0);
    fn_800C46C4();
    fn_80005DB0(1);
    fn_80003FEC();
}
