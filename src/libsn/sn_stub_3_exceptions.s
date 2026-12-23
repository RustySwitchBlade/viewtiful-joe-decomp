.include "macros.inc"
.include "sn_stub.inc"

# =================================================================================================
# SN Systems debugger stub, part 3 of 6: 0x801B1130..0x801B1A9C
# The processor state and the exceptions.
#
#   fn_801B1130            puts the floating-point state back from the register image
#   fn_801B12F0            copies the floating-point state into the register image
#   fn_801B14B0            copies the special-purpose and segment registers into the image
#   lbl_801B16C4           the common vector code, which InitMetroTRK copies to the exception
#                          vectors
#   lbl_801B1718           the same for the program exception vector (0x700)
#   lbl_801B17C8           the common entry, where the vector code arrives: saves r0-r30 and
#                          calls the above; runs on into fn_801B189C
#   fn_801B189C            the exception handler: decides what the exception means; ends in
#                          the command loop or in the return to the program
#
# r31 holds the address of the state block (lbl_8030E2A0) everywhere except in the vector code,
# which runs before anything is saved and has r31 as its only scratch register.
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# fn_801B1130: put the floating-point state back from the register image.
#
# Called by fn_801B0ED4 (resume) after fn_801B10EC and before the general registers are
# reloaded.
# In:   r31 = state block
# Uses: r3, r4, r5, r29 (return address during the calls), r30, the MSR (floating point on,
#       FE0 and FE1 off), FPSCR, f0-f31 and, if paired singles are enabled, GQR0-GQR7.
#
# The image holds every register twice: as a double (SN_FPR) and as a pair of singles (SN_PS).
# The pairs are loaded only if HID2 has paired singles enabled; the doubles are loaded on top
# of them in either case.
#
# The OS switches the floating-point registers lazily: __OSFPUContext is the context whose
# values the registers hold, and it need not be the current one. fn_801B12F0 made the registers
# hold the current context's values. When the two contexts differ this routine undoes that: the
# values just loaded are stored into the current context (fn_801B1EAC) and the registers get
# back the values of the context that owns them (fn_801B1D84). fn_801B1D84 loads nothing unless
# the context is marked SN_CTX_STATE_FPSAVED, so the mark is set for the call and the old state
# word is put back afterwards.
.fn fn_801B1130, global
	mfmsr r5
	ori r5, r5, SN_MSR_FE
	xori r5, r5, SN_MSR_FE                  # ori then xori: clear FE0 and FE1
	ori r5, r5, SN_MSR_FP
	mtmsr r5
	isync
	lfd f0, SN_FPSCR(r31)
	mtfsf 255, f0                           # all of FPSCR
	mfspr r5, HID2
	isync
	extrwi. r5, r5, 1, 2                    # HID2 bit 2: paired singles enabled
	beq .L_fpload_doubles
	li r5, 0x0
	mtspr GQR0, r5                          # GQR0 = 0: psq_l loads plain singles
	isync
	psq_l f0, SN_PS+8*0(r31), 0, qr0
	psq_l f1, SN_PS+8*1(r31), 0, qr0
	psq_l f2, SN_PS+8*2(r31), 0, qr0
	psq_l f3, SN_PS+8*3(r31), 0, qr0
	psq_l f4, SN_PS+8*4(r31), 0, qr0
	psq_l f5, SN_PS+8*5(r31), 0, qr0
	psq_l f6, SN_PS+8*6(r31), 0, qr0
	psq_l f7, SN_PS+8*7(r31), 0, qr0
	psq_l f8, SN_PS+8*8(r31), 0, qr0
	psq_l f9, SN_PS+8*9(r31), 0, qr0
	psq_l f10, SN_PS+8*10(r31), 0, qr0
	psq_l f11, SN_PS+8*11(r31), 0, qr0
	psq_l f12, SN_PS+8*12(r31), 0, qr0
	psq_l f13, SN_PS+8*13(r31), 0, qr0
	psq_l f14, SN_PS+8*14(r31), 0, qr0
	psq_l f15, SN_PS+8*15(r31), 0, qr0
	psq_l f16, SN_PS+8*16(r31), 0, qr0
	psq_l f17, SN_PS+8*17(r31), 0, qr0
	psq_l f18, SN_PS+8*18(r31), 0, qr0
	psq_l f19, SN_PS+8*19(r31), 0, qr0
	psq_l f20, SN_PS+8*20(r31), 0, qr0
	psq_l f21, SN_PS+8*21(r31), 0, qr0
	psq_l f22, SN_PS+8*22(r31), 0, qr0
	psq_l f23, SN_PS+8*23(r31), 0, qr0
	psq_l f24, SN_PS+8*24(r31), 0, qr0
	psq_l f25, SN_PS+8*25(r31), 0, qr0
	psq_l f26, SN_PS+8*26(r31), 0, qr0
	psq_l f27, SN_PS+8*27(r31), 0, qr0
	psq_l f28, SN_PS+8*28(r31), 0, qr0
	psq_l f29, SN_PS+8*29(r31), 0, qr0
	psq_l f30, SN_PS+8*30(r31), 0, qr0
	psq_l f31, SN_PS+8*31(r31), 0, qr0
	lwz r5, SN_GQR+8*0(r31)
	mtspr GQR0, r5
	lwz r5, SN_GQR+8*1(r31)
	mtspr GQR1, r5
	lwz r5, SN_GQR+8*2(r31)
	mtspr GQR2, r5
	lwz r5, SN_GQR+8*3(r31)
	mtspr GQR3, r5
	lwz r5, SN_GQR+8*4(r31)
	mtspr GQR4, r5
	lwz r5, SN_GQR+8*5(r31)
	mtspr GQR5, r5
	lwz r5, SN_GQR+8*6(r31)
	mtspr GQR6, r5
	lwz r5, SN_GQR+8*7(r31)
	mtspr GQR7, r5
.L_fpload_doubles:
	lfd f0, SN_FPR+8*0(r31)
	lfd f1, SN_FPR+8*1(r31)
	lfd f2, SN_FPR+8*2(r31)
	lfd f3, SN_FPR+8*3(r31)
	lfd f4, SN_FPR+8*4(r31)
	lfd f5, SN_FPR+8*5(r31)
	lfd f6, SN_FPR+8*6(r31)
	lfd f7, SN_FPR+8*7(r31)
	lfd f8, SN_FPR+8*8(r31)
	lfd f9, SN_FPR+8*9(r31)
	lfd f10, SN_FPR+8*10(r31)
	lfd f11, SN_FPR+8*11(r31)
	lfd f12, SN_FPR+8*12(r31)
	lfd f13, SN_FPR+8*13(r31)
	lfd f14, SN_FPR+8*14(r31)
	lfd f15, SN_FPR+8*15(r31)
	lfd f16, SN_FPR+8*16(r31)
	lfd f17, SN_FPR+8*17(r31)
	lfd f18, SN_FPR+8*18(r31)
	lfd f19, SN_FPR+8*19(r31)
	lfd f20, SN_FPR+8*20(r31)
	lfd f21, SN_FPR+8*21(r31)
	lfd f22, SN_FPR+8*22(r31)
	lfd f23, SN_FPR+8*23(r31)
	lfd f24, SN_FPR+8*24(r31)
	lfd f25, SN_FPR+8*25(r31)
	lfd f26, SN_FPR+8*26(r31)
	lfd f27, SN_FPR+8*27(r31)
	lfd f28, SN_FPR+8*28(r31)
	lfd f29, SN_FPR+8*29(r31)
	lfd f30, SN_FPR+8*30(r31)
	lfd f31, SN_FPR+8*31(r31)
	lis r5, SN_OS_CURRENT_CTX@h
	lwz r3, SN_OS_CURRENT_CTX@l(r5)
	lwz r30, SN_OS_FPU_CTX@l(r5)
	cmpw r3, r30
	beq .L_fpload_return                    # the current context owns the registers
	mflr r29
	bl fn_801B1EAC                          # registers -> current context
	cmpwi r30, 0x0
	beq .L_fpload_restore_lr                # no context owns the registers
	mr r3, r30
	lhz r30, SN_CTX_STATE(r3)
	ori r4, r30, SN_CTX_STATE_FPSAVED
	sth r4, SN_CTX_STATE(r3)
	bl fn_801B1D84                          # owning context -> registers (keeps r3)
	sth r30, SN_CTX_STATE(r3)
.L_fpload_restore_lr:
	mtlr r29
.L_fpload_return:
	blr
.endfn fn_801B1130

# -------------------------------------------------------------------------------------------------
# fn_801B12F0: copy the floating-point state into the register image.
#
# Called on the way into the stub, right after fn_801B14B0: by lbl_801B17C8 below and by
# fn_801B1CBC.
# In:   r31 = state block
# Uses: r3, r4, r5, r29 (return address during the calls), r30, the MSR (floating point on,
#       FE0 and FE1 off; it stays that way), f0 (ends as the FPSCR image), GQR0 (left at 0 if
#       paired singles are enabled) and, if another context owned them, all the floating-point
#       registers.
#
# First it makes the registers hold the values of the current context, see fn_801B1130: if
# another context owns them (__OSFPUContext differs from __OSCurrentContext) they are stored
# into that context, unless it is null, and the current context's saved values are loaded. The
# current context is not checked for null.
# Then f0-f31 are stored as doubles and, if HID2 has paired singles enabled, GQR0-GQR7 and
# f0-f31 as pairs of singles. FPSCR comes last.
.fn fn_801B12F0, global
	mfmsr r5
	ori r5, r5, SN_MSR_FE
	xori r5, r5, SN_MSR_FE                  # clear FE0 and FE1
	ori r5, r5, SN_MSR_FP
	mtmsr r5
	isync
	lis r5, SN_OS_CURRENT_CTX@h
	lwz r30, SN_OS_CURRENT_CTX@l(r5)
	lwz r3, SN_OS_FPU_CTX@l(r5)
	cmpw r3, r30
	beq .L_fpsave_doubles                   # the current context owns the registers
	mflr r29
	cmpwi r3, 0x0
	beq .L_fpsave_load_current              # no context owns them: nothing to keep
	bl fn_801B1EAC                          # registers -> owning context
.L_fpsave_load_current:
	mr r3, r30
	lhz r30, SN_CTX_STATE(r3)
	ori r4, r30, SN_CTX_STATE_FPSAVED
	sth r4, SN_CTX_STATE(r3)
	bl fn_801B1D84                          # current context -> registers (keeps r3)
	sth r30, SN_CTX_STATE(r3)
	mtlr r29
.L_fpsave_doubles:
	stfd f0, SN_FPR+8*0(r31)
	stfd f1, SN_FPR+8*1(r31)
	stfd f2, SN_FPR+8*2(r31)
	stfd f3, SN_FPR+8*3(r31)
	stfd f4, SN_FPR+8*4(r31)
	stfd f5, SN_FPR+8*5(r31)
	stfd f6, SN_FPR+8*6(r31)
	stfd f7, SN_FPR+8*7(r31)
	stfd f8, SN_FPR+8*8(r31)
	stfd f9, SN_FPR+8*9(r31)
	stfd f10, SN_FPR+8*10(r31)
	stfd f11, SN_FPR+8*11(r31)
	stfd f12, SN_FPR+8*12(r31)
	stfd f13, SN_FPR+8*13(r31)
	stfd f14, SN_FPR+8*14(r31)
	stfd f15, SN_FPR+8*15(r31)
	stfd f16, SN_FPR+8*16(r31)
	stfd f17, SN_FPR+8*17(r31)
	stfd f18, SN_FPR+8*18(r31)
	stfd f19, SN_FPR+8*19(r31)
	stfd f20, SN_FPR+8*20(r31)
	stfd f21, SN_FPR+8*21(r31)
	stfd f22, SN_FPR+8*22(r31)
	stfd f23, SN_FPR+8*23(r31)
	stfd f24, SN_FPR+8*24(r31)
	stfd f25, SN_FPR+8*25(r31)
	stfd f26, SN_FPR+8*26(r31)
	stfd f27, SN_FPR+8*27(r31)
	stfd f28, SN_FPR+8*28(r31)
	stfd f29, SN_FPR+8*29(r31)
	stfd f30, SN_FPR+8*30(r31)
	stfd f31, SN_FPR+8*31(r31)
	mfspr r5, HID2
	isync
	extrwi. r5, r5, 1, 2                    # HID2 bit 2: paired singles enabled
	beq .L_fpsave_fpscr
	mfspr r5, GQR0
	stw r5, SN_GQR+8*0(r31)
	mfspr r5, GQR1
	stw r5, SN_GQR+8*1(r31)
	mfspr r5, GQR2
	stw r5, SN_GQR+8*2(r31)
	mfspr r5, GQR3
	stw r5, SN_GQR+8*3(r31)
	mfspr r5, GQR4
	stw r5, SN_GQR+8*4(r31)
	mfspr r5, GQR5
	stw r5, SN_GQR+8*5(r31)
	mfspr r5, GQR6
	stw r5, SN_GQR+8*6(r31)
	mfspr r5, GQR7
	stw r5, SN_GQR+8*7(r31)
	li r5, 0x0
	mtspr GQR0, r5                          # GQR0 = 0: psq_st stores plain singles
	isync
	psq_st f0, SN_PS+8*0(r31), 0, qr0
	psq_st f1, SN_PS+8*1(r31), 0, qr0
	psq_st f2, SN_PS+8*2(r31), 0, qr0
	psq_st f3, SN_PS+8*3(r31), 0, qr0
	psq_st f4, SN_PS+8*4(r31), 0, qr0
	psq_st f5, SN_PS+8*5(r31), 0, qr0
	psq_st f6, SN_PS+8*6(r31), 0, qr0
	psq_st f7, SN_PS+8*7(r31), 0, qr0
	psq_st f8, SN_PS+8*8(r31), 0, qr0
	psq_st f9, SN_PS+8*9(r31), 0, qr0
	psq_st f10, SN_PS+8*10(r31), 0, qr0
	psq_st f11, SN_PS+8*11(r31), 0, qr0
	psq_st f12, SN_PS+8*12(r31), 0, qr0
	psq_st f13, SN_PS+8*13(r31), 0, qr0
	psq_st f14, SN_PS+8*14(r31), 0, qr0
	psq_st f15, SN_PS+8*15(r31), 0, qr0
	psq_st f16, SN_PS+8*16(r31), 0, qr0
	psq_st f17, SN_PS+8*17(r31), 0, qr0
	psq_st f18, SN_PS+8*18(r31), 0, qr0
	psq_st f19, SN_PS+8*19(r31), 0, qr0
	psq_st f20, SN_PS+8*20(r31), 0, qr0
	psq_st f21, SN_PS+8*21(r31), 0, qr0
	psq_st f22, SN_PS+8*22(r31), 0, qr0
	psq_st f23, SN_PS+8*23(r31), 0, qr0
	psq_st f24, SN_PS+8*24(r31), 0, qr0
	psq_st f25, SN_PS+8*25(r31), 0, qr0
	psq_st f26, SN_PS+8*26(r31), 0, qr0
	psq_st f27, SN_PS+8*27(r31), 0, qr0
	psq_st f28, SN_PS+8*28(r31), 0, qr0
	psq_st f29, SN_PS+8*29(r31), 0, qr0
	psq_st f30, SN_PS+8*30(r31), 0, qr0
	psq_st f31, SN_PS+8*31(r31), 0, qr0
.L_fpsave_fpscr:
	mffs f0
	stfd f0, SN_FPSCR(r31)
	blr
.endfn fn_801B12F0

# -------------------------------------------------------------------------------------------------
# fn_801B14B0: copy the special-purpose and segment registers into the register image.
#
# Called on the way into the stub, before fn_801B12F0: by lbl_801B17C8 below and by
# fn_801B1CBC.
# In:   r31 = state block
# Uses: r5.
#
# Not stored here: CR and MSR (the callers store them first), LR, SRR0 and SRR1 (fn_801B189C
# stores the values its caller hands over), FPSCR and GQR0-GQR7 (fn_801B12F0).
# SPRG0 and SPRG1 are scratch registers of the program vector code below, and SPRG0-SPRG3 of
# the DSI entry (fn_801B1C48, lbl_801B1C64), so after those exceptions the slots hold what that
# code left there, not the program's values.
.fn fn_801B14B0, global
	mfxer r5
	stw r5, SN_XER(r31)
	mfctr r5
	stw r5, SN_CTR(r31)
	mfspr r5, HID0
	stw r5, SN_HID0(r31)
	mfspr r5, HID1
	stw r5, SN_HID1(r31)
	mfibatu r5, 0
	stw r5, SN_IBAT+16*0(r31)
	mfibatl r5, 0
	stw r5, SN_IBAT+16*0+8(r31)
	mfibatu r5, 1
	stw r5, SN_IBAT+16*1(r31)
	mfibatl r5, 1
	stw r5, SN_IBAT+16*1+8(r31)
	mfibatu r5, 2
	stw r5, SN_IBAT+16*2(r31)
	mfibatl r5, 2
	stw r5, SN_IBAT+16*2+8(r31)
	mfibatu r5, 3
	stw r5, SN_IBAT+16*3(r31)
	mfibatl r5, 3
	stw r5, SN_IBAT+16*3+8(r31)
	mfdbatu r5, 0
	stw r5, SN_DBAT+16*0(r31)
	mfdbatl r5, 0
	stw r5, SN_DBAT+16*0+8(r31)
	mfdbatu r5, 1
	stw r5, SN_DBAT+16*1(r31)
	mfdbatl r5, 1
	stw r5, SN_DBAT+16*1+8(r31)
	mfdbatu r5, 2
	stw r5, SN_DBAT+16*2(r31)
	mfdbatl r5, 2
	stw r5, SN_DBAT+16*2+8(r31)
	mfdbatu r5, 3
	stw r5, SN_DBAT+16*3(r31)
	mfdbatl r5, 3
	stw r5, SN_DBAT+16*3+8(r31)
	mfsr r5, 0
	stw r5, SN_SR+8*0(r31)
	mfsr r5, 1
	stw r5, SN_SR+8*1(r31)
	mfsr r5, 2
	stw r5, SN_SR+8*2(r31)
	mfsr r5, 3
	stw r5, SN_SR+8*3(r31)
	mfsr r5, 4
	stw r5, SN_SR+8*4(r31)
	mfsr r5, 5
	stw r5, SN_SR+8*5(r31)
	mfsr r5, 6
	stw r5, SN_SR+8*6(r31)
	mfsr r5, 7
	stw r5, SN_SR+8*7(r31)
	mfsr r5, 8
	stw r5, SN_SR+8*8(r31)
	mfsr r5, 9
	stw r5, SN_SR+8*9(r31)
	mfsr r5, 10
	stw r5, SN_SR+8*10(r31)
	mfsr r5, 11
	stw r5, SN_SR+8*11(r31)
	mfsr r5, 12
	stw r5, SN_SR+8*12(r31)
	mfsr r5, 13
	stw r5, SN_SR+8*13(r31)
	mfsr r5, 14
	stw r5, SN_SR+8*14(r31)
	mfsr r5, 15
	stw r5, SN_SR+8*15(r31)
	mfsprg r5, 0
	stw r5, SN_SPRG+8*0(r31)
	mfsprg r5, 1
	stw r5, SN_SPRG+8*1(r31)
	mfsprg r5, 2
	stw r5, SN_SPRG+8*2(r31)
	mfsprg r5, 3
	stw r5, SN_SPRG+8*3(r31)
	mfdar r5
	stw r5, SN_DAR(r31)
	mfdsisr r5
	stw r5, SN_DSISR(r31)
	mfear r5
	stw r5, SN_EAR(r31)
	mfspr r5, DABR
	stw r5, SN_DABR(r31)
	mfspr r5, SN_SPR_TBL
	stw r5, SN_TBL(r31)
	mfspr r5, SN_SPR_TBU
	stw r5, SN_TBU(r31)
	mfspr r5, L2CR
	stw r5, SN_L2CR(r31)
	mfdec r5
	stw r5, SN_DEC(r31)
	mfspr r5, IABR
	stw r5, SN_IABR(r31)
	mfspr r5, PMC1
	stw r5, SN_PMC1(r31)
	mfspr r5, PMC2
	stw r5, SN_PMC2(r31)
	mfspr r5, PMC3
	stw r5, SN_PMC3(r31)
	mfspr r5, PMC4
	stw r5, SN_PMC4(r31)
	mfspr r5, SIA
	stw r5, SN_SIA(r31)
	mfspr r5, MMCR0
	stw r5, SN_MMCR0(r31)
	mfspr r5, MMCR1
	stw r5, SN_MMCR1(r31)
	mfspr r5, THRM1
	stw r5, SN_THRM1(r31)
	mfspr r5, THRM2
	stw r5, SN_THRM2(r31)
	mfspr r5, THRM3
	stw r5, SN_THRM3(r31)
	mfspr r5, ICTC
	stw r5, SN_ICTC(r31)
	mfsdr1 r5
	stw r5, SN_SDR1(r31)
	mfspr r5, PVR
	stw r5, SN_PVR(r31)
	mfspr r5, DMA_L
	stw r5, SN_DMA_L(r31)
	mfspr r5, DMA_U
	stw r5, SN_DMA_U(r31)
	mfspr r5, WPAR
	stw r5, SN_WPAR(r31)
	mfspr r5, HID2
	stw r5, SN_HID2(r31)
	blr
.endfn fn_801B14B0

# -------------------------------------------------------------------------------------------------
# lbl_801B16C4: the common vector code (SN_VECTOR_CODE_SIZE bytes, the last 16 of them zero).
#
# Never run where it stands: InitMetroTRK copies it to 0x80000100 + 0x100*n for every bit n
# that is set in its mask argument (bit 2, the DSI vector, is taken out of the mask first and
# gets a branch to fn_801B1C48 instead). InitMetroTRK (sn_stub_4_vectors.s) addresses the code
# by its distance from lbl_801B1718, as lbl_801B1718-SN_VECTOR_CODE_SIZE-4; the check after
# lbl_801B1718 keeps the two in step.
#
# The processor enters a vector with address translation off, so the copy runs at the physical
# address 0x00000n00 and its loads and stores without a base register go to physical low
# memory. All registers still belong to the program. The code uses r31 alone, after putting it
# in low memory, and leaves there what the handler needs (the SN_LOMEM_ words). It ends with
# rfi to lbl_801B17C8, with both address translations on.
#
# The bl to the next instruction is how the code learns where it is running: LR becomes the
# address 0x00000n38, and lbl_801B17C8 shifts that right by 8 to get n, the exception code.
#
# What the four zero words after the code are for is not shown. They are part of what
# InitMetroTRK copies, and of this symbol, which reaches up to lbl_801B1718.
.fn lbl_801B16C4, global
	stw r31, SN_LOMEM_R31(0)
	mfsrr0 r31
	stw r31, SN_LOMEM_SRR0(0)
	mfsrr1 r31
	stw r31, SN_LOMEM_SRR1(0)
	mfmsr r31
	ori r31, r31, SN_MSR_IR_DR
	mtsrr1 r31                              # MSR after the rfi: as now, translation on
	lis r31, lbl_801B17C8@h
	ori r31, r31, lbl_801B17C8@l
	mtsrr0 r31                              # where the rfi goes
	mflr r31
	stw r31, SN_LOMEM_LR(0)
	bl .L_vector_here
.L_vector_here:
	mflr r31                                # address of this instruction in the copy
	stw r31, SN_LOMEM_VECTOR(0)
	rfi
	.4byte 0x00000000
	.4byte 0x00000000
	.4byte 0x00000000
# lbl_801B1714: the last of the four zero words; the word before lbl_801B1718. A label inside
# lbl_801B16C4, kept because the project's symbol list has it. A copy loop that steps its
# pointer before each load starts from here to copy the code below; InitMetroTRK writes that
# address as lbl_801B1718-4.
.sym lbl_801B1714, global
	.4byte 0x00000000
.endfn lbl_801B16C4

# -------------------------------------------------------------------------------------------------
# lbl_801B1718: the program vector code (SN_PROGRAM_CODE_SIZE bytes, the last 16 of them zero).
#
# Never run where it stands: InitMetroTRK copies it to 0x80000700, over whatever its mask loop
# put there.
#
# It does the same as the common vector code, after one test. If SRR1 shows a floating-point
# enabled exception and no other cause (bits 10-15 are 010000) and the word at lbl_8024AD24+4
# is zero, the exception is left to the OS: CR, XER and r31 are put back and the code branches
# to lbl_803169A4+4. That is where InitMetroTRK keeps the OS's own vector code, which it copies
# from 0x80000500 and in which it changes `li r3, 4` to `li r3, 6`, the OS's number for the
# program exception.
#
# The branch is relative, so in the copy it would miss its target. InitMetroTRK adds
# lbl_801B1718 - 0x80000700 to the copied instruction (at SN_PROGRAM_CODE_BRANCH) to correct
# that.
#
# CR and XER are kept in SPRG0 and SPRG1 during the test; what the program had in those two
# registers is lost. lbl_8024AD24+4 is read at its physical address (clrlwi), since data
# translation is off. Its initial value is 0, and a search of the game's code found no other
# instruction that forms this address.
.fn lbl_801B1718, global
	stw r31, SN_LOMEM_R31(0)
	mfsrr0 r31
	stw r31, SN_LOMEM_SRR0(0)
	mfcr r31
	mtsprg 0, r31                           # SPRG0 = the program's CR
	mfxer r31
	mtsprg 1, r31                           # SPRG1 = the program's XER
	mfsrr1 r31
	stw r31, SN_LOMEM_SRR1(0)
	extrwi r31, r31, 6, 10                  # SRR1 bits 10-15: the cause of a program exception
	cmpwi r31, 0x10                         # only bit 11: floating-point enabled exception
	bne .L_program_to_stub
	lis r31, lbl_8024AD24+0x4@h
	ori r31, r31, lbl_8024AD24+0x4@l
	clrlwi r31, r31, 4                      # physical address
	lwz r31, 0x0(r31)
	cmpwi r31, 0x0
	bne .L_program_to_stub
	mfsprg r31, 0
	mtcrf 255, r31
	mfsprg r31, 1
	mtxer r31
	lwz r31, SN_LOMEM_R31(0)
.L_program_os_branch:
	b lbl_803169A4+0x4                      # the OS's vector code; InitMetroTRK corrects the copy
.L_program_to_stub:
	mfsprg r31, 0
	mtcrf 255, r31
	mfsprg r31, 1
	mtxer r31
	mfmsr r31
	ori r31, r31, SN_MSR_IR_DR
	mtsrr1 r31                              # MSR after the rfi: as now, translation on
	lis r31, lbl_801B17C8@h
	ori r31, r31, lbl_801B17C8@l
	mtsrr0 r31                              # where the rfi goes
	mflr r31
	stw r31, SN_LOMEM_LR(0)
	bl .L_program_here
.L_program_here:
	mflr r31                                # 0x00000794 in the copy
	stw r31, SN_LOMEM_VECTOR(0)
	rfi
	.4byte 0x00000000
	.4byte 0x00000000
	.4byte 0x00000000
	.4byte 0x00000000
.endfn lbl_801B1718

# InitMetroTRK (sn_stub_4_vectors.s) finds the two pieces of vector code by their distance from
# lbl_801B1718 and by the sizes in sn_stub.inc. This stops the build if they no longer agree.
.if lbl_801B1718 - lbl_801B16C4 != SN_VECTOR_CODE_SIZE
	.error "the common vector code is not SN_VECTOR_CODE_SIZE bytes long"
.endif
.if . - lbl_801B1718 != SN_PROGRAM_CODE_SIZE
	.error "the program vector code is not SN_PROGRAM_CODE_SIZE bytes long"
.endif
.if .L_program_os_branch - lbl_801B1718 != SN_PROGRAM_CODE_BRANCH
	.error "the branch to the OS's vector code is not at SN_PROGRAM_CODE_BRANCH"
.endif

# -------------------------------------------------------------------------------------------------
# lbl_801B17C8: the common exception entry: the first code that runs with address translation
# on after an exception.
#
# Reached only through the rfi of the two pieces of vector code above, which load this address
# into SRR0 (lis + ori). Not a routine with an end of its own: it runs on into fn_801B189C.
# In:   r0-r30, CR, CTR, XER and the floating-point registers are still the program's; the
#       program's r31, LR, SRR0 and SRR1 and the vector's address are in the SN_LOMEM_ words.
# Out:  runs on into fn_801B189C with r31 = state block, r1 = the stub's stack and
#       r4 = the program's r31, r5 = its LR, r6 = SRR0, r7 = SRR1, r8 = exception code.
#
# The stub's stack starts at lbl_8030E280, 0x20 bytes below the state block, and grows down.
# The SN_LOMEM_ words were written at physical addresses, so they are read back with data
# translation switched off for the five loads.
.fn lbl_801B17C8, global
	lis r31, lbl_8030E2A0@h
	ori r31, r31, lbl_8030E2A0@l
	stw r0, SN_GPR+8*0(r31)
	stw r1, SN_GPR+8*1(r31)
	stw r2, SN_GPR+8*2(r31)
	stw r3, SN_GPR+8*3(r31)
	stw r4, SN_GPR+8*4(r31)
	stw r5, SN_GPR+8*5(r31)
	stw r6, SN_GPR+8*6(r31)
	stw r7, SN_GPR+8*7(r31)
	stw r8, SN_GPR+8*8(r31)
	stw r9, SN_GPR+8*9(r31)
	stw r10, SN_GPR+8*10(r31)
	stw r11, SN_GPR+8*11(r31)
	stw r12, SN_GPR+8*12(r31)
	stw r13, SN_GPR+8*13(r31)
	stw r14, SN_GPR+8*14(r31)
	stw r15, SN_GPR+8*15(r31)
	stw r16, SN_GPR+8*16(r31)
	stw r17, SN_GPR+8*17(r31)
	stw r18, SN_GPR+8*18(r31)
	stw r19, SN_GPR+8*19(r31)
	stw r20, SN_GPR+8*20(r31)
	stw r21, SN_GPR+8*21(r31)
	stw r22, SN_GPR+8*22(r31)
	stw r23, SN_GPR+8*23(r31)
	stw r24, SN_GPR+8*24(r31)
	stw r25, SN_GPR+8*25(r31)
	stw r26, SN_GPR+8*26(r31)
	stw r27, SN_GPR+8*27(r31)
	stw r28, SN_GPR+8*28(r31)
	stw r29, SN_GPR+8*29(r31)
	stw r30, SN_GPR+8*30(r31)
	lis r1, lbl_8030E280@h
	ori r1, r1, lbl_8030E280@l
	mfcr r5
	stw r5, SN_CR(r31)
	mfmsr r5
	stw r5, SN_MSR(r31)
	bl fn_801B14B0
	bl fn_801B12F0
	mfmsr r9
	xori r0, r9, SN_MSR_DR                  # data translation off (the vector code turned it on)
	mtmsr r0
	sync
	lwz r4, SN_LOMEM_R31(0)
	lwz r5, SN_LOMEM_LR(0)
	lwz r6, SN_LOMEM_SRR0(0)
	lwz r7, SN_LOMEM_SRR1(0)
	lwz r8, SN_LOMEM_VECTOR(0)
	srwi r8, r8, 8                          # 0x00000n38 -> n
	mtmsr r9                                # and on again
	sync
	# runs on into fn_801B189C
.endfn lbl_801B17C8

# -------------------------------------------------------------------------------------------------
# fn_801B189C: the exception handler, shared by all exceptions the stub takes.
#
# Not called. lbl_801B17C8 runs on into it, and fn_801B1CBC (the entry used by fn_801B1C30 and
# fn_801B1C48) branches to it.
# In:   r31 = state block, r1 = the stub's stack; r0-r30, CR, MSR, the special-purpose and the
#       floating-point registers are already in the register image
#       r4 = the program's r31        r5 = the program's LR
#       r6 = SRR0                     r7 = SRR1
#       r8 = exception code (vector address / 0x100)
# Out:  does not return. It ends in fn_801B0ED4 (resume), in fn_801B0780 (the command loop,
#       which itself ends in fn_801B0ED4) or in one of the services fn_801B0FAC, fn_801B105C
#       and fn_801B23B0.
#
# In order:
#  - r2 and r13 get the values __start gives them, so that compiled code can be called from
#    here on. They are written as numbers because the project's symbol list has no symbol at
#    either address.
#  - The register image is completed: r31, LR, SRR0, SRR1 without its trace bits, exception
#    code.
#  - SN_MI_PROT_TYPE is saved and set to SN_MI_PROT_ALLOW_ALL and DABR is cleared, apparently
#    so that the stub's own memory accesses cannot raise anything. fn_801B0ED4 and fn_801B10EC
#    put both back.
#  - Trace exception: if it ends a step over a data breakpoint (SN_DABR_STEP), DABR is put back
#    in the image and the program continues at once. Otherwise, if it ends the step over an
#    `mfmsr` that fn_801B03C8 arranged (SN_MFMSR_ADDR), the trace bits are removed from the
#    value that instruction read. The command loop is then entered with SN_RESUME as it is: 1
#    if fn_801B03C8 arranged the step, else 0 (fn_801B0ED4 clears it on every return to the
#    program).
#  - Any other exception: libsn's fn_801B3840 is called first and its result dropped. It is
#    compiled code and does nothing when lbl_8024AFD0 is zero; otherwise it carries libsn's
#    block transfer on EXI channel 2 through to its end (fn_801B353C, fn_801B3768).
#  - Program exception: the word at SRR0 is examined. Small numbers are not instructions
#    (opcode 0); the program executes them to ask the stub for a service, see the SN_SVC_ list
#    in sn_stub.inc.
#  - DSI exception caused by a DABR match (DSISR bit 9): fn_801B2010 decides whether the access
#    counts. If it does not, the instruction is stepped with DABR off.
#  - Everything else stops the program: SN_RESUME = 0.
#  - On the way to the command loop lbl_8024AD10 is set to 1 (the stub is in control:
#    fn_801B03C8 does nothing while it is set, fn_801B0ED4 clears it), and if the program is
#    stopping the stop packet is sent (the 8 bytes at lbl_8024ADF0: 07 00 00 00 00 00 00 00),
#    apparently to tell the host so.
.fn fn_801B189C, global
	lis r2, 0x8034                          # r2 = 0x8034F660
	ori r2, r2, 0xf660
	lis r13, 0x8033                         # r13 = 0x8033F660
	ori r13, r13, 0xf660
	stw r4, SN_GPR+8*31(r31)
	stw r5, SN_LR(r31)
	stw r6, SN_SRR0(r31)
	ori r7, r7, SN_MSR_SE_BE
	xori r7, r7, SN_MSR_SE_BE               # ori then xori: clear SE and BE
	stw r7, SN_SRR1(r31)
	stw r8, SN_EXCEPTION(r31)
	lis r4, SN_MI_PROT_TYPE@h
	lhz r5, SN_MI_PROT_TYPE@l(r4)
	stw r5, SN_SAVED_MI_PROT(r31)
	li r5, SN_MI_PROT_ALLOW_ALL
	sth r5, SN_MI_PROT_TYPE@l(r4)
	li r4, 0x0
	mtspr DABR, r4
	cmpwi r8, SN_EXC_TRACE
	bne .L_exc_not_trace

	# Trace exception.
	lwz r4, SN_DABR_STEP(r31)
	cmpwi r4, 0x0
	beq .L_exc_trace_mfmsr
	li r4, 0x0                              # the step over a data breakpoint is done
	stw r4, SN_DABR_STEP(r31)
	lwz r4, SN_DABR_HELD(r31)
	stw r4, SN_DABR(r31)                    # fn_801B10EC loads DABR from the image
	b fn_801B0ED4
.L_exc_trace_mfmsr:
	lwz r4, SN_MFMSR_ADDR(r31)
	cmpwi r4, 0x0
	beq .L_exc_command_loop
	lwz r4, SN_MFMSR_SLOT(r31)              # offset of the slot of the register mfmsr wrote
	add r5, r31, r4
	lwz r7, 0x0(r5)
	ori r7, r7, SN_MSR_SE_BE
	xori r7, r7, SN_MSR_SE_BE               # the program must not see the stub's trace bits
	stw r7, 0x0(r5)
	li r4, 0x0
	stw r4, SN_MFMSR_ADDR(r31)
	b .L_exc_command_loop

.L_exc_not_trace:
	bl fn_801B3840
	lwz r8, SN_EXCEPTION(r31)
	cmpwi r8, SN_EXC_PROGRAM
	bne .L_exc_not_program

	# Program exception: is the word at SRR0 a service word?
	lwz r4, SN_SRR0(r31)
	lwz r3, 0x0(r4)
	cmpwi r3, 0x5f                          # signed compares: a word of 0x50 or more is
	bgt .L_exc_stop                         # not a service word (both tests lead to the
	cmpwi r3, 0x50                          # same place)
	bge .L_exc_stop
	cmpwi r3, SN_SVC_PAUSE
	bne .L_exc_not_pause
	li r5, SN_EXC_PAUSE
	stw r5, SN_EXCEPTION(r31)
	addi r4, r4, 0x4                        # continue after the word
	stw r4, SN_SRR0(r31)
	lis r3, lbl_8024AE45@h                  # "snPause() : Stopped.\n"
	ori r3, r3, lbl_8024AE45@l
	lwz r4, SN_TEXT_TO_HOST(r31)
	cmpwi r4, 0x0
	bne .L_exc_pause_to_host
	bl OSReport
	b .L_exc_pause_said
.L_exc_pause_to_host:
	bl fn_801B1088
.L_exc_pause_said:
	b .L_exc_stop
.L_exc_not_pause:
	cmpwi r3, SN_SVC_FLUSH_TEXT
	beq fn_801B105C
	cmpwi r3, SN_SVC_TEXT
	beq fn_801B0FAC
	cmpwi r3, SN_SVC_POLL
	bne .L_exc_not_poll
	addi r4, r4, 0x4                        # continue after the word
	stw r4, SN_SRR0(r31)
	lwz r0, SN_COMM_PEEK(r31)
	mtlr r0
	blrl
	cmpwi r3, 0x0
	beq fn_801B0ED4                         # nothing has arrived: back to the program
	li r4, 0x1                              # something has: handle it, then go back
	stw r4, SN_RESUME(r31)
	b .L_exc_command_loop
.L_exc_not_poll:
	cmpwi r3, SN_SVC_FILE
	blt .L_exc_stop
	cmpwi r3, SN_SVC_FILE+SN_FS_HOST_CALLS-1
	ble .L_exc_file_service
	lwz r4, SN_MODE(r31)
	cmpwi r4, SN_MODE_OWN                   # this mode has five more calls
	bne .L_exc_stop
	cmpwi r3, SN_SVC_FILE+SN_FS_CALLS-1
	bgt .L_exc_stop
.L_exc_file_service:
	andi. r3, r3, 0xf                       # call number 0-11
	b fn_801B23B0

.L_exc_not_program:
	cmpwi r8, SN_EXC_DSI
	bne .L_exc_stop
	lwz r5, SN_DSISR(r31)
	extrwi. r5, r5, 1, 9                    # DSISR bit 9: the access matched DABR
	beq .L_exc_stop
	bl fn_801B2010                          # nonzero: this access does not count
	cmpwi r3, 0x0
	beq .L_exc_data_break
	lwz r3, SN_SRR1(r31)                    # run the instruction once more, alone and with
	ori r3, r3, SN_MSR_SE                   # DABR off; the trace exception that follows
	stw r3, SN_SRR1(r31)                    # puts DABR back (see above)
	lwz r3, SN_DABR(r31)
	stw r3, SN_DABR_HELD(r31)
	li r3, 0x0
	stw r3, SN_DABR(r31)
	li r3, 0x1
	stw r3, SN_DABR_STEP(r31)
	b fn_801B0ED4
.L_exc_data_break:
	li r5, SN_EXC_DATA_BREAK
	stw r5, SN_EXCEPTION(r31)

.L_exc_stop:
	li r4, 0x0
	stw r4, SN_RESUME(r31)
.L_exc_command_loop:
	lis r5, lbl_8024AD10@h
	ori r5, r5, lbl_8024AD10@l
	li r4, 0x1
	stw r4, 0x0(r5)                         # the stub is in control now
	lwz r4, SN_RESUME(r31)
	cmpwi r4, 0x0
	bne fn_801B0780                         # not stopping: nothing to announce
	lis r3, lbl_8024ADF0@h
	ori r3, r3, lbl_8024ADF0@l
	li r4, SN_PKT_HDR_SIZE                  # the stop packet: a header alone
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl
	b fn_801B0780
.endfn fn_801B189C
