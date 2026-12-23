#include "game.h"
#include "game_entity.h"

GameEntity *fn_800A1CC4(GameEntity *, int);
void fn_800B58B0(void);
void fn_800FE8C0(GameEntity *, s32, s32);

typedef struct {
    u8 pad0[0xF1];
    s8 difficultyF1;
} GameDifficulty;
#define DIFFICULTY (((GameDifficulty *)lbl_803381B0)->difficultyF1)

/* Steps through a fixed list of fn_800FE8C0 calls: flags9B6 is the step, and any step past
 * 21 makes the last call and restarts the list. Returns 0 only if index9B8 is not 0..2. */
s32 fn_800ADD54(GameEntity *self) {
    self->countFB4 = 0;
    switch (self->index9B8) {
    case 0:
    case 1:
    case 2:
        switch (self->flags9B6) {
        case 0:
            fn_800FE8C0(self, 1, 3);
            self->flags9B6++;
            return 1;
        case 1:
            if (fn_800A1CC4(NULL, 0xA2) != NULL) {
                fn_800B58B0();
            }
            fn_800FE8C0(self, 1, 8);
            self->flags9B6++;
            return 1;
        case 2:
            if (fn_800A1CC4(NULL, 0xA2) != NULL) {
                fn_800FE8C0(self, 1, 0x11);
            }
            self->flags9B6++;
            return 1;
        case 3:
            fn_800FE8C0(self, 1, 0xD);
            self->flags9B6++;
            return 1;
        case 4:
            self->index9C0 = DIFFICULTY == 0 ? 3 : DIFFICULTY == 1 ? 5 : 7;
            fn_800FE8C0(self, 1, 0x1C);
            self->flags9B6++;
            return 1;
        case 5:
            fn_800FE8C0(self, 1, 0x16);
            self->flags9B6++;
            return 1;
        case 6:
            fn_800FE8C0(self, 1, 0x18);
            self->flags9B6++;
            return 1;
        case 7:
            fn_800FE8C0(self, 1, 0xD);
            self->flags9B6++;
            return 1;
        case 8:
            fn_800FE8C0(self, 1, 0x28);
            self->flags9B6++;
            return 1;
        case 9:
            fn_800FE8C0(self, 1, 0xD);
            self->flags9B6++;
            return 1;
        case 10:
            fn_800FE8C0(self, 1, 0x17);
            self->flags9B6++;
            return 1;
        case 11:
            if (self->index9B8 == 0) {
                self->mode9BA = DIFFICULTY > 1 ? 7 : 5;
            } else if (self->index9B8 == 1) {
                self->mode9BA = DIFFICULTY > 1 ? 8 : 6;
            } else {
                self->mode9BA = DIFFICULTY > 1 ? 10 : 7;
            }
            fn_800FE8C0(self, 1, 4);
            self->flags9B6++;
            return 1;
        case 12:
            if (fn_800A1CC4(NULL, 0xA2) != NULL) {
                fn_800B58B0();
            }
            fn_800FE8C0(self, 1, 0x14);
            self->flags9B6++;
            return 1;
        case 13:
            fn_800FE8C0(self, 1, 0x27);
            self->flags9B6++;
            return 1;
        case 14:
            if (fn_800A1CC4(NULL, 0xA2) != NULL) {
                fn_800B58B0();
            }
            fn_800FE8C0(self, 1, 8);
            self->flags9B6++;
            return 1;
        case 15:
            if (fn_800A1CC4(NULL, 0xA2) != NULL) {
                fn_800FE8C0(self, 1, 0x11);
            }
            self->flags9B6++;
            return 1;
        case 16:
            fn_800FE8C0(self, 1, 0x17);
            self->flags9B6++;
            return 1;
        case 17:
            self->index9C0 = DIFFICULTY == 0 ? 3 : DIFFICULTY == 1 ? 5 : 7;
            fn_800FE8C0(self, 1, 0x1C);
            self->flags9B6++;
            return 1;
        case 18:
            fn_800FE8C0(self, 1, 0x24);
            self->flags9B6++;
            return 1;
        case 19:
            fn_800FE8C0(self, 1, 0x16);
            self->flags9B6++;
            return 1;
        case 20:
            fn_800FE8C0(self, 1, 0xD);
            self->flags9B6++;
            return 1;
        case 21:
            if (fn_800A1CC4(NULL, 0xA2) != NULL) {
                fn_800B58B0();
            }
            fn_800FE8C0(self, 1, 0x13);
            self->flags9B6++;
            return 1;
        case 22:
        default:
            if (self->index9B8 == 0) {
                self->mode9BA = DIFFICULTY > 1 ? 7 : 5;
            } else if (self->index9B8 == 1) {
                self->mode9BA = DIFFICULTY > 1 ? 8 : 6;
            } else {
                self->mode9BA = DIFFICULTY > 1 ? 10 : 7;
            }
            fn_800FE8C0(self, 1, 4);
            self->flags9B6 = 0;
            return 1;
        }
    }
    return 0;
}
