#include "types.h"

typedef struct {
    u8 value0;
    u8 unused1;
    u16 value2;
    u32 unused4;
    u8 value8;
    u32 valueC;
    u32 value10;
    u32 value14;
} Packet;

extern volatile u32 lbl_80316B14;
void fn_801B2F44(u32 size);
void fn_801B3080(void *data, u32 size);

/* Clears a 24-byte record, fills it from three of the arguments and
   lbl_80316B14, then passes its size to fn_801B2F44 and the record itself to
   fn_801B3080. The second argument is not used; fn_801B33F8 passes one. */
void fn_801B3284(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    Packet packet;
    u8 *bytes = (u8 *)&packet;
    /* A variable, not a literal: the original shifts 0x10 at run time
       (li 16; slwi 8), and a literal operand is folded to 0x1000. */
    u16 value = 0x10;
    u32 i;

    for (i = 0; i < sizeof(packet); i++) {
        *bytes++ = 0;
    }
    packet.value0 = 9;
    packet.value2 = value << 8;
    if (lbl_80316B14 != 0) {
        packet.value8 = 9;
    } else {
        packet.value8 = 11;
    }
    packet.valueC = arg0;
    packet.value10 = arg3;
    packet.value14 = arg2;
    fn_801B2F44(sizeof(packet));
    fn_801B3080(&packet, sizeof(packet));
}
