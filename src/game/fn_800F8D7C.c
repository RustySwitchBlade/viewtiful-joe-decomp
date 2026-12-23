#include "game.h"

typedef struct {
    u16 button;
    s8 stickX, stickY;
    s8 substickX, substickY;
    u8 triggerLeft, triggerRight;
    u8 analogA, analogB;
    s8 err;
} PADStatus;

u32 PADRead(PADStatus *status);
void PADClamp(PADStatus *status);
int PADReset(u32 mask);
void fn_800F9330(void);

/* One controller's input for the current frame. */
typedef struct {
    s8 stickX, stickY;
    s8 substickX, substickY;
    u8 triggerLeft, triggerRight;
    u8 analogA, analogB;
    s8 err;
    u8 pad9[0x10 - 0x9];
    u32 previous;
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
    s8 heldFrames[24]; /* one per button bit, from 0x800000 down */
} PadInput;

typedef struct {
    PadInput input;
    u8 pad3C[0xB8 - 0x3C];
} PadState;

extern PADStatus lbl_802C6074[4];
extern PadInput lbl_8026EC20[4];
extern PadState lbl_8026E940[4];
extern u32 lbl_80338218;
extern u32 lbl_8033821C;

/* Reads the four controllers, adds direction bits for the sticks, works out the pressed, released and
 * repeating buttons and copies the result to lbl_8026E940. */
void fn_800F8D7C(void) {
    s32 i, j;

    PADRead(lbl_802C6074);
    PADClamp(lbl_802C6074);

    for (i = 0; i < 4; i++) {
        u32 mask = 0x80000000 >> i;

        switch (lbl_802C6074[i].err) {
        case 0:
            lbl_8033821C |= mask;
            break;
        case -1:
            lbl_80338218 |= mask;
            break;
        }
    }

    if (lbl_80338218 != 0 && PADReset(lbl_80338218) != 0) {
        lbl_80338218 = 0;
    }

    for (i = 0; i < 4; i++) {
        PadInput *input = &lbl_8026EC20[i];
        PADStatus *status = &lbl_802C6074[i];
        u32 mask;

        input->err = status->err;
        if (status->err != -2) {
            input->previous = input->held;
            input->held = status->button;
            input->stickX = status->stickX;
            input->stickY = status->stickY;
            input->substickX = status->substickX;
            input->substickY = status->substickY;
            input->triggerLeft = status->triggerLeft;
            input->triggerRight = status->triggerRight;
            input->analogA = status->analogA;
            input->analogB = status->analogB;
        }

        if (input->err != 0) {
            input->pressed = 0;
            input->released = 0;
            input->repeat = 0;
            continue;
        }

        if ((input->held & 5) == 5) {
            input->held |= 0x4000000;
        }
        if ((input->held & 6) == 6) {
            input->held |= 0x8000000;
        }
        if ((input->held & 9) == 9) {
            input->held |= 0x1000000;
        }
        if ((input->held & 0xA) == 0xA) {
            input->held |= 0x2000000;
        }
        if (input->triggerLeft != 0) {
            input->held |= 0x4000;
        }
        if (input->triggerRight != 0) {
            input->held |= 0x2000;
        }

        if (input->stickY < -30) {
            if (input->stickY < -50) {
                input->held |= 0x40000;
            } else if (input->stickX <= -30) {
                if (input->stickX < -50) {
                    input->held |= 0x10000;
                } else {
                    input->held |= 0x4000000;
                }
            } else if (input->stickX >= 30) {
                if (input->stickX > 50) {
                    input->held |= 0x20000;
                } else {
                    input->held |= 0x8000000;
                }
            } else {
                input->held |= 0x40000;
            }
        } else if (input->stickY > 30) {
            if (input->stickY > 50) {
                input->held |= 0x80000;
            } else if (input->stickX <= -30) {
                if (input->stickX < -50) {
                    input->held |= 0x80000;
                } else {
                    input->held |= 0x1000000;
                }
            } else if (input->stickX >= 30) {
                if (input->stickX > 50) {
                    input->held |= 0x40000;
                } else {
                    input->held |= 0x2000000;
                }
            } else {
                input->held |= 0x80000;
            }
        }

        if (input->stickX < -30) {
            if (input->stickX < -50) {
                input->held |= 0x10000;
            } else if (input->stickY <= -30) {
                if (input->stickY < -50) {
                    input->held |= 0x40000;
                } else {
                    input->held |= 0x4000000;
                }
            } else if (input->stickY >= 30) {
                if (input->stickY > 50) {
                    input->held |= 0x80000;
                } else {
                    input->held |= 0x1000000;
                }
            } else {
                input->held |= 0x10000;
            }
        } else if (input->stickX > 30) {
            if (input->stickX > 50) {
                input->held |= 0x20000;
            } else if (input->stickY <= -30) {
                if (input->stickY < -50) {
                    input->held |= 0x40000;
                } else {
                    input->held |= 0x8000000;
                }
            } else if (input->stickY >= 30) {
                if (input->stickY > 50) {
                    input->held |= 0x80000;
                } else {
                    input->held |= 0x2000000;
                }
            } else {
                input->held |= 0x20000;
            }
        }

        if (input->substickX < -30) {
            input->held |= 0x100000;
        } else if (input->substickX > 30) {
            input->held |= 0x200000;
        }
        if (input->substickY < -30) {
            input->held |= 0x400000;
        } else if (input->substickY > 30) {
            input->held |= 0x800000;
        }

        input->pressed = (input->previous ^ input->held) & input->held;
        input->released = (input->previous ^ input->held) & input->previous;
        input->repeat = 0;

        mask = 0x800000;
        for (j = 0; j < 24; j++) {
            if (input->held & mask) {
                input->heldFrames[j]++;
                if (input->heldFrames[j] > 10) {
                    input->heldFrames[j] -= 3;
                    input->repeat |= mask;
                } else {
                    input->repeat |= input->pressed & mask;
                }
            } else {
                input->heldFrames[j] = 0;
            }
            mask >>= 1;
        }
    }

    for (i = 0; i < 4; i++) {
        PadState *pad = &lbl_8026E940[i];

        pad->input = lbl_8026EC20[i];
        if (lbl_803381B0->flagsA80 & 0x1000) {
            pad->input.held = 0;
            pad->input.stickX = 0;
            pad->input.stickY = 0;
            pad->input.substickX = 0;
            pad->input.substickY = 0;
            pad->input.triggerLeft = 0;
            pad->input.triggerRight = 0;
            pad->input.analogA = 0;
            pad->input.analogB = 0;
        }
    }

    if (lbl_803381B4 & 0x4000000) {
        fn_800F9330();
    }
}
