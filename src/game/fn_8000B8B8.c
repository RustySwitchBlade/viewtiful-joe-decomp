#include "game.h"

extern u32 lbl_803381B4;
extern const s8 lbl_8020E714[];
s32 DVDGetDriveStatus(void);
void PADControlMotor(s32 chan, u32 command);
void fn_80120964(void);
void fn_800E50A4(s32 frames);
void fn_800E2074(void);
void fn_800F8D7C(void);
void fn_8000BF5C(void);
void fn_8000C1A8(s32 base);
void fn_800E22A8(void);
void fn_800E1B1C(void);
u32 VIGetRetraceCount(void);
void VIWaitForRetrace(void);

s32 fn_8000B8B8(void)
{
    s32 busy = 1;
    s32 first = 1;
    s32 error;
    s32 status;

    do {
        status = DVDGetDriveStatus();
        error = -1;
        switch (status) {
        case 0:
            busy = 0;
            break;
        case 1:
            busy = 0;
            break;
        case -1:
            error = 0;
            break;
        case 5:
            error = 1;
            break;
        case 4:
            error = 2;
            break;
        case 6:
            error = 3;
            break;
        case 7:
            break;
        case 11:
            error = 4;
            break;
        }
        if (error != -1) {
            if (first) {
                PADControlMotor(0, 2);
                first = 0;
                PADControlMotor(1, 2);
                PADControlMotor(2, 2);
                PADControlMotor(3, 2);
                fn_80120964();
                if (lbl_803381B4 & 0x1000) {
                    fn_800E50A4(120);
                } else {
                    fn_800E50A4(60);
                }
            }
            fn_800E2074();
            fn_800F8D7C();
            fn_8000BF5C();
            fn_8000C1A8(lbl_8020E714[error]);
            fn_800E22A8();
            if (error != 0) {
                fn_800E1B1C();
                if (lbl_803381B4 & 0x08000000) {
                    return 0;
                }
            }
            while (VIGetRetraceCount() < lbl_803381B0->lastRetrace + 1) {
                VIWaitForRetrace();
            }
            lbl_803381B0->lastRetrace = VIGetRetraceCount();
        }
    } while (busy);
    return 1;
}
