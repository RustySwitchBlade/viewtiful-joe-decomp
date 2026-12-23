#include "game.h"

typedef struct ArchiveWork {
    u8 pad0[0x588];
    void *archive;
    void *index;
    void *fontData;
    u8 pad594[0x670 - 0x594];
    u8 texture670[0x20];
    u8 texture690[0x60];
    u8 texture6F0[0x20];
    u8 texture710[0x20];
} ArchiveWork;

typedef struct Loader {
    u8 pad0[0x10];
    void *table;
} Loader;

#define WORK ((ArchiveWork *)lbl_803381B0)

extern u16 lbl_802D9608[];
extern Loader lbl_802DDEB4;
void *fn_800E14C0(void *archive, void *index, s32 id, s32);
void *fn_800E1464(void *archive, s32 id, s32);
void fn_801269BC(s32, void *);
void fn_801A8E04(void *data, void *texture, s32);
void fn_800C468C(s32);
void fn_800C4898(void *, s32);

void fn_800E1528(void)
{
    Loader *loader = &lbl_802DDEB4;

    lbl_802D9608[0] = 0;
    loader->table = fn_800E14C0(WORK->archive, WORK->index, 14, 0);
    fn_801269BC(0, fn_800E1464(WORK->archive, 12, 0));
    fn_801A8E04(fn_800E1464(WORK->archive, 4, 0), WORK->texture670, 0);
    fn_801A8E04(fn_800E1464(WORK->archive, 6, 0), WORK->texture690, 0);
    fn_801A8E04(fn_800E1464(WORK->archive, 8, 0), WORK->texture6F0, 0);
    fn_801A8E04(fn_800E1464(WORK->archive, 10, 0), WORK->texture710, 1);
    fn_800C468C(0);
    fn_800C4898(WORK->fontData = fn_800E1464(WORK->archive, 2, 0), 1);
}
