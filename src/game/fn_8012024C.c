#include "game.h"

void AXFXReverbHiShutdown(s32);
void AXFXReverbStdShutdown(s32);
void AXFXChorusShutdown(s32);
void AXFXDelayShutdown(s32);
void AXFXReverbHiShutdownDpl2(s32);

void fn_8012024C(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        AXFXReverbHiShutdown(arg0 + 0xC);
        return;
    case 2:
        AXFXReverbStdShutdown(arg0 + 0x1EC);
        return;
    case 3:
        AXFXChorusShutdown(arg0 + 0x340);
        return;
    case 4:
        AXFXDelayShutdown(arg0 + 0x3DC);
        return;
    case 5:
        AXFXReverbHiShutdownDpl2(arg0 + 0x43C);
        return;
    }
}
