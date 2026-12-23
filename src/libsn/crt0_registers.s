.include "macros.inc"

# The register set-up __start calls first, last of the three pieces of the startup code in .init
# (0x800032F4..0x80003480). See src/libsn/crt0_start.s.

.section .init, "ax"
.balign 4

# fn_800032F4: clears the eight graphics quantization registers, which the psq_l and psq_st instructions use:
# plain floats, no scaling.
.fn fn_800032F4, global
	li r3, 0
	mtspr GQR0, r3
	mtspr GQR1, r3
	mtspr GQR2, r3
	mtspr GQR3, r3
	mtspr GQR4, r3
	mtspr GQR5, r3
	mtspr GQR6, r3
	mtspr GQR7, r3
	blr
.endfn fn_800032F4

# Zeros for the loads below. The double is not aligned to 8 bytes in the original either.
.fn gap_00_8000331C_init, global
.hidden gap_00_8000331C_init
.sym lbl_8000331C, global
	.4byte 0
.sym lbl_80003320, global
	.4byte 0
	.4byte 0
.endfn gap_00_8000331C_init

# fn_80003328: turns the FPU on and clears f0 to f31 and the FPU's status register.
# When paired singles are on (bit 2 of HID2) both halves of each register are cleared first.
.fn fn_80003328, global
	mfmsr r3
	ori r3, r3, 0x2000
	mtmsr r3
	mfspr r3, HID2
	extrwi. r3, r3, 1, 2
	beq .L_doubles
	lis r3, lbl_80003320@h
	ori r3, r3, lbl_80003320@l
	psq_l f0, 0(r3), 0, qr0
	ps_mr f1, f0
	ps_mr f2, f0
	ps_mr f3, f0
	ps_mr f4, f0
	ps_mr f5, f0
	ps_mr f6, f0
	ps_mr f7, f0
	ps_mr f8, f0
	ps_mr f9, f0
	ps_mr f10, f0
	ps_mr f11, f0
	ps_mr f12, f0
	ps_mr f13, f0
	ps_mr f14, f0
	ps_mr f15, f0
	ps_mr f16, f0
	ps_mr f17, f0
	ps_mr f18, f0
	ps_mr f19, f0
	ps_mr f20, f0
	ps_mr f21, f0
	ps_mr f22, f0
	ps_mr f23, f0
	ps_mr f24, f0
	ps_mr f25, f0
	ps_mr f26, f0
	ps_mr f27, f0
	ps_mr f28, f0
	ps_mr f29, f0
	ps_mr f30, f0
	ps_mr f31, f0
.L_doubles:
	lis r3, lbl_8000331C@h
	ori r3, r3, lbl_8000331C@l
	lfd f0, 0(r3)
	fmr f1, f0
	fmr f2, f0
	fmr f3, f0
	fmr f4, f0
	fmr f5, f0
	fmr f6, f0
	fmr f7, f0
	fmr f8, f0
	fmr f9, f0
	fmr f10, f0
	fmr f11, f0
	fmr f12, f0
	fmr f13, f0
	fmr f14, f0
	fmr f15, f0
	fmr f16, f0
	fmr f17, f0
	fmr f18, f0
	fmr f19, f0
	fmr f20, f0
	fmr f21, f0
	fmr f22, f0
	fmr f23, f0
	fmr f24, f0
	fmr f25, f0
	fmr f26, f0
	fmr f27, f0
	fmr f28, f0
	fmr f29, f0
	fmr f30, f0
	fmr f31, f0
	mtfsf 255, f0
	blr
.endfn fn_80003328

# fn_80003458: does nothing. __start calls it between the pad check and the C++ constructors.
.fn fn_80003458, global
	blr
.endfn fn_80003458

# fn_8000345C: the hardware set-up: FPU on, then the SDK's paired-single, FPU and cache set-up.
# Uses: r31 for the return address, so it has no stack frame of its own; __OSPSInit and __OSCacheInit do use the stack.
.fn fn_8000345C, global
	mfmsr r0
	ori r0, r0, 0x2000
	mtmsr r0
	mflr r31
	bl __OSPSInit
	bl __OSFPRInit
	bl __OSCacheInit
	mtlr r31
	blr
.endfn fn_8000345C
