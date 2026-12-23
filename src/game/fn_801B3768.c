#include "types.h"

/* The 0x20 bytes at lbl_80316B20 (size from symbols.txt); only the fields used here are known. */
typedef struct {
    u8 unk0[2];
    u16 value2;
    u8 unk4[4];
    s32 value8;
    u8 unkC[0x14];
} Packet;

extern Packet lbl_80316B20;
extern volatile u32 lbl_8024AFD0;
extern void (*lbl_8024AFD4)(s32);
extern volatile s32 lbl_80316B14;
extern s32 lbl_80316B18;
s32 fn_801B289C(void);
void fn_801B2924(Packet *packet, s32 size);
void fn_801B2AE0(Packet *packet, s32 size);

/* When lbl_80316B14 is set, does what fn_801B36C0 does up to the callback. In every case it
   then clears the callback lbl_8024AFD4, writes 8 to 0xCC006828 and 0x1000 to 0xCC003000, and
   clears lbl_8024AFD0. */
void fn_801B3768(void)
{
    Packet *packet = &lbl_80316B20;
    s32 size;

    if (lbl_80316B14 != 0) {
        do {
            size = fn_801B289C();
        } while (size == 0);
        fn_801B2924(packet, size);
        packet->value2 = 0;
        lbl_80316B18 = packet->value8;
        fn_801B2AE0(packet, 8);
        lbl_8024AFD0 = 0;
        if (lbl_8024AFD4 != NULL) {
            lbl_8024AFD4(lbl_80316B18);
            lbl_8024AFD4 = NULL;
        }
    }
    lbl_8024AFD4 = NULL;
    *(volatile u32 *)0xCC006828 = 8;
    *(volatile u32 *)0xCC003000 = 0x1000;
    lbl_8024AFD0 = 0;
}
