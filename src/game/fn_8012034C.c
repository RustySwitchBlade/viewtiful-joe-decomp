#include "game.h"

typedef struct SoundEntry {
    u8 pad0[0xE];
    u16 redirect;
    u8 pad10[6];
    u16 flags;
} SoundEntry;

typedef struct SoundBank {
    u32 count;
    SoundEntry *entries;
    u8 pad8[0x18];
} SoundBank;

typedef struct SoundWork {
    u8 pad0[8];
    u32 serial;
} SoundWork;

extern SoundBank lbl_802DDEB4[];
extern SoundWork lbl_802D95C0;
extern char lbl_80205274[];
extern char lbl_802052AC[];
extern char lbl_80205290[];
void OSReport();
void fn_80120484(SoundWork *work, SoundEntry *entry, s32 arg);
s32 fn_801204B4(SoundWork *work, SoundEntry *entry, u32 bank, u32 id);

u32 fn_8012034C(u32 bank, u32 id, s32 arg)
{
    SoundWork *work = &lbl_802D95C0;
    SoundEntry *entry;
    u16 link;

    if (id >= lbl_802DDEB4[bank].count) {
        OSReport(lbl_80205274);
        OSReport(lbl_80205290, bank, id);
        return 0;
    }
    if (++work->serial == 0) {
        work->serial = 1;
    }
loop:
    entry = lbl_802DDEB4[bank].entries;
    entry += id;
    if (entry->flags & 0x8000) {
        OSReport(lbl_802052AC);
        OSReport(lbl_80205290, bank, id);
        return 0;
    }
    link = entry->redirect;
    if (link != 0) {
        bank = link >> 12;
        id = link & 0xFFF;
        goto loop;
    }
    fn_80120484(work, entry, arg);
    if (fn_801204B4(work, entry, bank, id) == 1) {
        return 0;
    }
    if (entry->flags & 0x2000) {
        id = (u16)(id + 1);
        goto loop;
    }
    return work->serial;
}
