#include "game.h"

s32 AXFXReverbHiSettings(s32);
s32 AXFXReverbStdSettings(s32);
s32 AXFXChorusSettings(s32);
s32 AXFXDelaySettings(s32);
s32 AXFXReverbHiSettingsDpl2(s32);

s32 fn_801201AC(s32 arg0, s32 arg1) {
    s32 var_r3;
    s32 var_r3_2;

    switch (arg1) {
    case 1:
        var_r3_2 = AXFXReverbHiSettings(arg0 + 0xC);
        break;
    case 2:
        var_r3_2 = AXFXReverbStdSettings(arg0 + 0x1EC);
        break;
    case 3:
        var_r3_2 = AXFXChorusSettings(arg0 + 0x340);
        break;
    case 4:
        var_r3_2 = AXFXDelaySettings(arg0 + 0x3DC);
        break;
    case 5:
        var_r3_2 = AXFXReverbHiSettingsDpl2(arg0 + 0x43C);
        break;
    default:
        var_r3_2 = 0;
        break;
    }
    var_r3 = 1;
    if (var_r3_2 == 1) {
        var_r3 = 0;
    }
    return var_r3;
}
