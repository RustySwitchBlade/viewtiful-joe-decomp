#include "game.h"

typedef struct FxSlot {
    u16 flags;
    s16 bus;
    s16 type;
    s16 pad6;
    s32 size;
    u8 effects[0x6A8 - 0xC];
} FxSlot;

extern FxSlot lbl_802D9664[];
extern s32 lbl_802D95C0[];
extern char lbl_80205220[];
extern char lbl_80205244[];
extern char lbl_80205248[];
extern char *lbl_8023B804[];
extern char *lbl_80337830[2];
void OSReport();
void fn_8011FED4(FxSlot *);
void fn_8011FF98(FxSlot *);
s32 fn_8012005C(FxSlot *, s32);
s32 fn_801201AC(FxSlot *, s32);
void fn_8012024C(FxSlot *, s32);

s32 fn_8011FD58(s32 index, s32 type)
{
    FxSlot *slot = &lbl_802D9664[index];
    s32 *work = lbl_802D95C0;
    s32 result;

    if (type == 0) {
        fn_8011FED4(slot);
        return 0;
    }
    if (type == 6) {
        fn_8011FF98(slot);
        return 0;
    }
    work[23] = 0;
    if (slot->flags & 1) {
        if (type == slot->type) {
            result = fn_801201AC(slot, type);
        } else {
            result = fn_8012005C(slot, type);
            fn_8012024C(slot, slot->type);
        }
    } else {
        result = fn_8012005C(slot, type);
    }
    if (result == 1) {
        OSReport(lbl_80205220, type);
        slot->flags = 0;
        slot->size = work[23];
        slot->type = 7;
        return 1;
    }
    slot->flags = 1;
    slot->type = type;
    slot->size = type == 3 ? 0x1680 : work[23];
    OSReport(lbl_80205244, lbl_80337830[slot->bus]);
    OSReport(lbl_80205244, lbl_8023B804[slot->type]);
    OSReport(lbl_80205248, slot->size, slot->size);
    return 0;
}
