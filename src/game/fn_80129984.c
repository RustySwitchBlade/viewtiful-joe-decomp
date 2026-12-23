#include "game.h"

char *strcpy(char *, const char *);
s32 fn_8000AC3C(const char *path, void *buffer, s32 flags);
s32 fn_8000AC70(const char *path, void *buffer, s32 flags);
void fn_80126A00(s32, void *);
void fn_801269BC(s32, void *);

/* The per-bank record; fn_801269BC fills its first four words. */
typedef struct SoundBank {
    s32 count;
    u8 *data4;
    u8 *data8;
    u8 *dataC;
    void *samples;
    u8 pad14[0x20 - 0x14];
} SoundBank;

extern char lbl_8030BA80[];
extern SoundBank lbl_802DDEB4[];

/* Loads four sound files, named by the digits in Game+0xC8C and Game+0x160: three to the buffer at
   Game+0x580 and the samples to the one at Game+0x584, moving each buffer past what was loaded. */
void fn_80129984(void) {
    s32 size;

    strcpy(lbl_8030BA80, "bgm/stage0?.bkr");
    lbl_8030BA80[10] = lbl_803381B0->modeC8C + '0';
    size = (fn_8000AC3C(lbl_8030BA80, lbl_803381B0->unk580, 0) + 0x1F) & ~0x1F;
    fn_80126A00(0, lbl_803381B0->unk580);
    lbl_803381B0->unk580 = (u8 *)lbl_803381B0->unk580 + size;

    strcpy(lbl_8030BA80, "voice/st0?_xa.bkr");
    lbl_8030BA80[9] = lbl_803381B0->modeC8C + '0';
    lbl_8030BA80[8] = *((u8 *)lbl_803381B0 + 0x160) + '0';
    size = (fn_8000AC3C(lbl_8030BA80, lbl_803381B0->unk580, 0) + 0x1F) & ~0x1F;
    fn_80126A00(1, lbl_803381B0->unk580);
    lbl_803381B0->unk580 = (u8 *)lbl_803381B0->unk580 + size;

    strcpy(lbl_8030BA80, "se/st0?.pcm");
    lbl_8030BA80[6] = lbl_803381B0->modeC8C + '0';
    lbl_802DDEB4[1].samples = (void *)lbl_803381B0->unk584;
    lbl_803381B0->unk584 += fn_8000AC70(lbl_8030BA80, (void *)lbl_803381B0->unk584, 0);

    strcpy(lbl_8030BA80, "se/st0?.blk");
    lbl_8030BA80[6] = lbl_803381B0->modeC8C + '0';
    size = (fn_8000AC3C(lbl_8030BA80, lbl_803381B0->unk580, 0) + 0x1F) & ~0x1F;
    fn_801269BC(1, lbl_803381B0->unk580);
    lbl_803381B0->unk580 = (u8 *)lbl_803381B0->unk580 + size;
}
