#include "types.h"

/* The register save area this handler receives: 32 general registers, and the address of
   the interrupted instruction at 0x198. */
typedef struct Context {
    u32 gpr[32];
    u8 pad80[0x118];
    u32 srr0;
} Context;

extern s32 lbl_8024AFE0;
extern s32 lbl_80316B40;
extern u8 lbl_80316B60[0x20];
extern s32 lbl_80316B80;
extern s32 lbl_80316B88;
extern s32 lbl_80316B8C;

void fn_801B3AB4(void);
void fn_801B3AD4(void);
void fn_801B3AF8(s32 value);
void fn_801B3B80(void);
void fn_801B3BC4(s32 size);
s32 fn_801B3C44(s32 value);
s32 fn_801B33F8(u32 arg0, u32 arg1, u32 arg2, void (*arg3)(s32), u32 arg4, u32 arg5);
void OSReport(const char *format, ...);
void OSLoadContext(Context *context);

/* fn_801B3C64 branches here with the saved context in r4, DSISR in r5 and DAR in r6.
   Decodes the interrupted instruction as a store of one register to displacement(register).
   When DAR is not 0xCC00601C the store is carried out between fn_801B3AB4 and fn_801B3AD4.
   Otherwise the ten words at 0xCC006000 are read and the upper half of the third selects
   what happens instead (for three values the store is carried out after all when
   lbl_80316B40 is not zero). Then the context is resumed after the instruction. */
void fn_801B3D18(s32 exception, Context *context, u32 dsisr, u32 dar) {
    u32 regs[10];
    u32 instr = *(u32 *)context->srr0;
    u32 ea = instr & 0xFFFF;
    s32 offset;
    s32 i;

    if (instr & 0x8000) ea |= 0xFFFF0000;
    ea += context->gpr[(instr >> 16) & 0x1F];
    if (dar == 0xCC00601C) {
        for (i = 0; i < 10; i++) regs[i] = *(volatile u32 *)(0xC0000000 | (0x0C006000 + i * 4));
        offset = lbl_80316B8C + (regs[3] << 2);
        switch ((u16)(regs[2] >> 16)) {
        case 0x1200:
            fn_801B3AF8(regs[5]);
            break;
        case 0xA800:
            if (regs[6] == 0) {
                fn_801B3AF8((s32)lbl_80316B60);
            } else {
                lbl_80316B80 = fn_801B3C44(offset);
                if (lbl_80316B80 == 0) {
                    lbl_80316B88 = regs[6];
                    if (fn_801B33F8(lbl_8024AFE0, regs[5], regs[6], fn_801B3BC4, offset, 1) == -1) {
                        lbl_80316B80 = 0x31100;
                    }
                }
            }
            if (lbl_80316B80 != 0) fn_801B3B80();
            break;
        case 0xE000:
            *(volatile u32 *)0xCC006020 = lbl_80316B80;
            lbl_80316B80 &= 0xFF000000;
            fn_801B3AF8((s32)lbl_80316B60);
            break;
        case 0xE100:
        case 0xE200:
        case 0xE401:
            if (lbl_80316B40 != 0) {
                fn_801B3AB4();
                *(u32 *)ea = context->gpr[(instr >> 21) & 0x1F];
                fn_801B3AD4();
                break;
            }
            /* falls through when lbl_80316B40 is zero */
        case 0xAB00:
        case 0xE300:
            fn_801B3AF8((s32)lbl_80316B60);
            break;
        default:
            OSReport("Unknown DVD cmd (%08X)\n", regs[2]);
            /* The original has the word 0x00000001 here: not a PowerPC instruction, so C cannot
               express it. The debugger stub at 0x801B194C reads the word at the address it
               saved, and when it is 1 moves that address on by 4 and prints
               "snPause() : Stopped.". */
            __asm__(".long 1");
            lbl_80316B80 = 0x52000;
            fn_801B3B80();
            break;
        }
        context->srr0 += 4;
    } else {
        fn_801B3AB4();
        *(u32 *)ea = context->gpr[(instr >> 21) & 0x1F];
        fn_801B3AD4();
        context->srr0 += 4;
    }
    OSLoadContext(context);
}
