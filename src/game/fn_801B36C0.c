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
extern s32 lbl_80316B18;
s32 fn_801B289C(void);
void fn_801B2924(Packet *packet, s32 size);
void fn_801B2AE0(Packet *packet, s32 size);

/* Waits until fn_801B289C returns a size, has fn_801B2924 fill lbl_80316B20 with it, keeps
   the word at +8 in lbl_80316B18, clears the half at +2 and passes the first 8 bytes to
   fn_801B2AE0. Then it clears lbl_8024AFD0, calls and clears the callback lbl_8024AFD4 if
   one is set, and writes 0x1000 to 0xCC003000. */
void fn_801B36C0(void)
{
    Packet *packet = &lbl_80316B20;
    s32 size;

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
    *(volatile u32 *)0xCC003000 = 0x1000;
}
