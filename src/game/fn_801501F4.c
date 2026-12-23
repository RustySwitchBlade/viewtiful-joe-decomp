#include "game.h"

typedef struct Spawner {
    u8 pad0[0x90];
    u8 kind90;
    u8 pad91[0xD8 - 0x91];
    GameEntity *spawnD8;
} Spawner;

typedef struct GameFlags {
    u8 pad0[0xF1];
    s8 difficultyF1;
    u8 padF2[0x11C - 0xF2];
    u32 flags11C;
} GameFlags;

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8018B180(s32, s32);
void fn_8019CF9C(Spawner *);

void fn_801501F4(Spawner *self) {
    GameEntity *obj;

    obj = fn_8009F3C4(-1, 0x10160007, 0x56, 0, 0xFF, 0.0f, 0.0f, 10060.0f, 2475.0f, 0x202, 0xFF, 0);
    self->spawnD8 = obj;
    if (obj != NULL) {
        self->kind90 = 1;
        if (((GameFlags *)lbl_803381B0)->flags11C & 0x8000) {
            fn_8018B180(1, 1);
            obj->state95 = 4;
            fn_8019CF9C(self);
            return;
        }
        if (((GameFlags *)lbl_803381B0)->difficultyF1 > 1) {
            obj = fn_8009F3C4(-1, 0x10160007, 0x86, 0, 0, 0.0f, 0.0f, 9970.0f, 2000.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                *(f32 *)((u8 *)obj + 0x190) = -1.5707964f;
            }
            obj = fn_8009F3C4(-1, 0x10160007, 0x86, 0, 0, 0.0f, 0.0f, 9650.0f, 2450.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                *(f32 *)((u8 *)obj + 0x190) = 1.5707964f;
            }
        }
    }
}
