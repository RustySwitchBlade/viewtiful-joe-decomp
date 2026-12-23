/* Stage-script controller: shows a sprite, waits for a button (accepted after 60 frames) or 300 frames, then fades out. */
#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0xA4 - 0x91];
    f32 timer; /* frames, capped at 300 */
    u8 padA8[0x158 - 0xA8];
    void *sprite;
    u8 pad15C[0x198 - 0x15C];
    s32 fade;
} SplashCtl;

extern u32 lbl_8026E954[]; /* held buttons */
extern u32 lbl_803381B4;

void fn_8018A344(s32, s32);
void *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_800C52FC(void *, s32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_8019CAC0(void *);
void fn_8019CF9C(void *);

void fn_8013C06C(SplashCtl *e) {
    GameVec3 pos = {256.0f, 224.0f, 0.0f};

    switch (e->state) {
    case 0:
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA80 |= 0x03EF8000;
        e->sprite = fn_800C5228(0x4BC, 0, &pos, 0x415);
        if (e->sprite != NULL) {
            fn_800C52FC(e->sprite, 0, 0xFF, 0x10, 0, 1.0f, 1.0f, 0.0f, 0.0f);
        }
        e->timer = 0.0f;
        e->state++;
        break;
    case 1:
        e->timer += 1.0f;
        if (e->timer >= 300.0f) {
            e->timer = 300.0f;
        }
        if ((e->timer >= 60.0f && (lbl_8026E954[0] & 0x1F00)) || e->timer >= 300.0f) {
            e->fade = fn_800E28FC(0x04000000, 0, 0xFF, 0x14, 0);
            e->timer = 0.0f;
            e->state++;
        }
        break;
    case 2:
        if (fn_800E2A20(e->fade)) {
            u32 *flags;

            fn_8019CAC0(e->sprite);
            flags = &lbl_803381B4;
            *flags |= 0x08000000;
            fn_8019CF9C(e);
        }
        break;
    }
}
