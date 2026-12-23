#include "types.h"

typedef struct FxSlot {
    u16 flags;
    s16 bus;
    s16 type;
} FxSlot;

typedef void (*AuxCallback)(void *data, void *context);

extern char lbl_80205244[];
extern char lbl_80205258[];
extern char *lbl_8023B804[];
extern char *lbl_80337830[2];
void OSReport(const char *, ...);
void AXRegisterAuxACallback(AuxCallback callback, void *context);
void AXRegisterAuxBCallback(AuxCallback callback, void *context);
void fn_8012024C(FxSlot *slot, s32 type);
void fn_801202D4(void *data, void *context);

/* If the slot has an effect (flags & 1), puts fn_801202D4 on its bus, shuts the effect down and marks
 * the slot as type 6. Prints the slot's bus and type either way. */
void fn_8011FF98(FxSlot *slot) {
    if (slot->flags & 1) {
        if (slot->bus == 0) {
            AXRegisterAuxACallback(fn_801202D4, NULL);
        } else {
            AXRegisterAuxBCallback(fn_801202D4, NULL);
        }
        fn_8012024C(slot, slot->type);
        slot->flags = 2;
        slot->type = 6;
    }
    OSReport(lbl_80205244, lbl_80337830[slot->bus]);
    OSReport(lbl_80205258, lbl_8023B804[slot->type]);
}
