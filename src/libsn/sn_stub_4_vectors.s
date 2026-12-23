.include "macros.inc"
.include "sn_stub.inc"

# =================================================================================================
# SN Systems debugger stub, part 4 of 6: 0x801B1A9C..0x801B23A8
# Taking over the exception vectors, the entries that do not come through the vector code, and
# helpers of the exception handler. (Eight zero bytes of padding follow in the original, up to
# part 5 at 0x801B23B0; see the end of this file.)
#
#   InitMetroTRK   puts the stub's code on the exception vectors
#   fn_801B1C30    entry with exception code SN_EXC_ISI (nothing in this game reaches it)
#   fn_801B1C48    entry from the DSI vector (0x300); continues at lbl_801B1C64
#   lbl_801B1C64   second half of the DSI entry; runs on into fn_801B1CBC
#   fn_801B1CBC    common part of these entries: saves the registers, goes on to fn_801B189C
#   fn_801B1D74    returns the word at SN_TEXT_TO_HOST
#   fn_801B1D84    loads the floating-point registers from an OSContext
#   fn_801B1EAC    saves the floating-point registers into an OSContext
#   fn_801B1FD8    how many bytes a quantized load or store touches, as a mask
#   fn_801B2010    after a data-breakpoint hit: did the instruction touch a byte that counts?
#
# r31 holds the address of the state block (lbl_8030E2A0). Routines reached from inside the stub
# expect it to be set; the entries set it themselves. SPRG0-SPRG3 are used as scratch by the
# entries, as described at each one.
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# InitMetroTRK: take over exception vectors for the stub and tell the OS which ones.
#
# The name is the one the SDK expects of a debugger; this is the stub's own routine. Its only
# caller in this game is fn_801B051C, which passes SN_HOOK_VECTORS in r3 and SN_HOOK_OS_MASK in
# r4, each with the optional bits SN_HOOK_DSI, SN_HOOK_ISI and SN_HOOK_ALIGNMENT.
# In:   r3  = the vectors to take over, one bit each: bit N (value 1 << N) stands for the
#             vector at 0x80000100 + N * 0x100
#       r4  = stored as DBInterface.exceptionMask (SN_DB_EXCEPTION_MASK). The OS reads that
#             word in __DBIsExceptionMarked (src/dolphin/db/db.c), where bit N stands for the
#             OS's exception number N
#       r31 = state block. Read only on the fatal-error path, and not set here: the caller has
#             to have set it.
# Out:  nothing.
# Uses: r0, r3-r9 and whatever the OS routines called change.
# C convention: makes a frame.
#
# In order:
#   (1) DBInterface.exceptionMask = r4, DBInterface.bPresent = 1.
#   (2) If r3 has bit 2 (the DSI vector, 0x300): writes `nop` and `b fn_801B1C48` at 0x80000300
#       and drops the bit, so that step 3 leaves that vector alone.
#   (3) For every bit left in r3: copies the common vector code to that vector. That code is
#       lbl_801B16C4 in sn_stub_3_exceptions.s: the SN_VECTOR_CODE_SIZE bytes that end where
#       lbl_801B1718 begins. It is addressed from lbl_801B1718 here (the copy loop wants the
#       word before the code: lbl_801B1718-SN_VECTOR_CODE_SIZE-4 is lbl_801B16C4-4).
#   (4) Always: copies the SN_PROGRAM_CODE_SIZE bytes at lbl_801B1718 to 0x80000700, the
#       program vector.
#   (5) Copies SN_OS_VECTOR_COPY_SIZE bytes from the external interrupt vector, 0x80000500, to
#       lbl_803169A4 + 4, looks in the copy for the instruction `li r3, 4` and makes it
#       `li r3, 6`. The OS builds each of its vectors from one piece of code (OSExceptionVector
#       in src/dolphin/os/OS.c) in which only the number loaded into r3 differs, 4 for the
#       external interrupt and 6 for the program exception, so the result is a private copy of
#       the OS's code for the program exception. The code copied in step 4 branches to that
#       copy when SRR1 marks a floating-point exception and the word at lbl_8024AD24+4 is zero
#       (see lbl_801B1718). Without a `li r3, 4` in the copy the stub reports
#       "Fatal error: Can't patch exc vector" and halts, so the OS's code has to be on the
#       vector at 0x500 already when this runs.
#   (6) Corrects the branch at SN_PROGRAM_CODE_BRANCH in the code copied in step 4, which is
#       relative and was assembled for its place in the stub.
#   (7) Flushes SN_VEC_AREA_SIZE bytes from 0x80000100 out of the data cache and invalidates
#       them in the instruction cache, and invalidates the same number of bytes from address 0.
.fn InitMetroTRK, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)

	lis r5, SN_DB_PRESENT@h
	stw r4, SN_DB_EXCEPTION_MASK@l(r5)
	li r0, 0x1
	stw r0, SN_DB_PRESENT@l(r5)

	# The DSI vector gets two instructions instead of the common vector code.
	rlwinm. r4, r3, 0, 29, 29               # r3 & 4: take over 0x300?
	beq .L_init_vectors
	lis r6, fn_801B1C48@h
	ori r6, r6, fn_801B1C48@l
	lis r4, SN_VEC_DSI@h
	ori r4, r4, SN_VEC_DSI@l
	lis r5, SN_OP_NOP@h
	stw r5, 0x0(r4)                         # 0x80000300: nop
	addi r5, r4, 0x4
	subf r6, r5, r6                         # from 0x80000304 to fn_801B1C48
	lis r5, SN_OP_B@h
	or r6, r6, r5
	stw r6, 0x4(r4)                         # 0x80000304: b fn_801B1C48
	rlwinm r3, r3, 0, 30, 28                # r3 &= ~4

	# Every other vector asked for gets the common vector code.
.L_init_vectors:
	lis r5, SN_VEC_FIRST@h                  # r5 = vector, r6 = its bit in r3
	ori r5, r5, SN_VEC_FIRST@l
	li r6, 0x1
.L_init_vector_loop:
	and. r4, r3, r6
	beq .L_init_next_vector
	# The loops here load and store with update, so every pointer starts 4 low.
	lis r7, lbl_801B1718-SN_VECTOR_CODE_SIZE-4@h
	ori r7, r7, lbl_801B1718-SN_VECTOR_CODE_SIZE-4@l
	subi r8, r5, 0x4
	addi r9, r7, SN_VECTOR_CODE_SIZE        # address of the last word to copy
.L_init_copy_vector_code:
	lwzu r4, 0x4(r7)
	stwu r4, 0x4(r8)
	cmplw r7, r9
	blt .L_init_copy_vector_code
.L_init_next_vector:
	addi r5, r5, SN_VEC_SPACING
	slwi. r6, r6, 1                         # after bit 31 (vector 0x2000) r6 is 0
	bne .L_init_vector_loop

	# The program vector gets code of its own, whatever r3 said.
	lis r7, lbl_801B1718-4@h
	ori r7, r7, lbl_801B1718-4@l
	lis r8, SN_VEC_PROGRAM-4@h
	ori r8, r8, SN_VEC_PROGRAM-4@l
	addi r9, r7, SN_PROGRAM_CODE_SIZE
.L_init_copy_program_code:
	lwzu r4, 0x4(r7)
	stwu r4, 0x4(r8)
	cmplw r7, r9
	blt .L_init_copy_program_code

	# Keep a copy of the OS's external interrupt vector at lbl_803169A4 + 4.
	# (lbl_803169A4 itself is the word before the copy, because the store updates
	# its pointer first.)
	lis r7, SN_VEC_EXTERNAL-4@h
	ori r7, r7, SN_VEC_EXTERNAL-4@l
	lis r8, lbl_803169A4@h
	ori r8, r8, lbl_803169A4@l
	addi r9, r7, SN_OS_VECTOR_COPY_SIZE
.L_init_copy_os_vector:
	lwzu r4, 0x4(r7)
	stwu r4, 0x4(r8)
	cmplw r7, r9
	blt .L_init_copy_os_vector

	# Find `li r3, 4` in the copy.
	lis r3, SN_OP_LI_R3+SN_OSEXC_EXTERNAL@h
	ori r3, r3, SN_OP_LI_R3+SN_OSEXC_EXTERNAL@l
	lis r4, lbl_803169A4@h
	ori r4, r4, lbl_803169A4@l
	addi r5, r4, SN_OS_VECTOR_COPY_SIZE
.L_init_find_exception_number:
	lwzu r6, 0x4(r4)
	cmplw r3, r6
	beq .L_init_set_exception_number
	cmplw r4, r5
	blt .L_init_find_exception_number

	# Not there: report it, through OSReport or to the host, and stop.
	lis r3, lbl_8024AE5C@h                  # "Fatal error: Can't patch exc vector\n"
	ori r3, r3, lbl_8024AE5C@l
	lwz r4, SN_TEXT_TO_HOST(r31)
	cmpwi r4, 0x0
	bne .L_init_fatal_to_host
	bl OSReport
	b PPCHalt
.L_init_fatal_to_host:
	bl fn_801B1088
	b PPCHalt

	# Found, at r4: make it `li r3, 6`.
.L_init_set_exception_number:
	subi r4, r4, 0x4
	lis r6, SN_OP_LI_R3+SN_OSEXC_PROGRAM@h
	ori r6, r6, SN_OP_LI_R3+SN_OSEXC_PROGRAM@l
	stwu r6, 0x4(r4)

	# The program vector code holds one relative branch, to the copy made above
	# (at lbl_801B1718 + SN_PROGRAM_CODE_BRANCH it reads `b lbl_803169A4 + 4`).
	# Add the distance the code was moved by, so that the branch still reaches the same address.
	lis r3, SN_VEC_PROGRAM@h
	ori r3, r3, SN_VEC_PROGRAM@l
	lwz r4, SN_PROGRAM_CODE_BRANCH(r3)
	lis r5, lbl_801B1718@h
	ori r5, r5, lbl_801B1718@l
	subf r5, r3, r5                         # lbl_801B1718 - 0x80000700
	add r4, r4, r5
	stw r4, SN_PROGRAM_CODE_BRANCH(r3)

	# Make the processor see the new code.
	lis r3, SN_VEC_FIRST@h
	ori r3, r3, SN_VEC_FIRST@l
	li r4, SN_VEC_AREA_SIZE
	bl DCFlushRange
	lis r3, SN_VEC_FIRST@h
	ori r3, r3, SN_VEC_FIRST@l
	li r4, SN_VEC_AREA_SIZE
	bl ICInvalidateRange
	# The same again from address 0, apparently because that is where the processor
	# runs the vectors (address translation is off then).
	li r3, 0x0
	li r4, SN_VEC_AREA_SIZE
	bl ICInvalidateRange

	addi r1, r1, 0x8
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn InitMetroTRK

# -------------------------------------------------------------------------------------------------
# fn_801B1C30: enter the stub with exception code SN_EXC_ISI.
#
# In:   everything as the interrupted program left it; SRR0 and SRR1 as the exception set them.
# Out:  does not return: continues at fn_801B1CBC with SPRG1 = the program's r31,
#       SPRG2 = SN_EXC_ISI, r31 = state block.
#
# It has the shape of the DSI entry below without the detour through lbl_801B1C64, and 4 is the
# code the common vector code produces on the vector at 0x400 (ISI), so this is apparently an
# entry meant to be branched to from that vector. Nothing in this game branches here or holds
# this address: when InitMetroTRK is asked for the vector at 0x400 it copies the common vector
# code there.
.fn fn_801B1C30, global
	mtsprg 1, r31
	li r31, SN_EXC_ISI
	mtsprg 2, r31
	lis r31, lbl_8030E2A0@h
	ori r31, r31, lbl_8030E2A0@l
	b fn_801B1CBC
.endfn fn_801B1C30

# -------------------------------------------------------------------------------------------------
# fn_801B1C48: entry for the DSI exception (a data access that failed, or one that matched the
# data breakpoint register).
#
# Reached in two ways:
#   - from the vector at 0x80000300, where InitMetroTRK wrote `b fn_801B1C48`. The processor
#     runs a vector with address translation off, at 0x00000300, so the relative branch
#     arrives at this routine's physical address, 0x001B1C48;
#   - from fn_801B3C64 (sn_dsi_handler.s), the handler libsn gives the OS for the same
#     exception, after it has put back the registers the OS's vector code had used.
# In:   everything as the interrupted program left it; SRR0 and SRR1 as the exception set them.
# Out:  does not return here: `rfi` goes to lbl_801B1C64 with the MSR taken from SRR1, that is,
#       the interrupted program's, address translation included. SPRG1 = the program's r31,
#       SPRG0 = SRR0 (the address of the instruction that faulted).
.fn fn_801B1C48, global
	mtsprg 1, r31
	mfsrr0 r31
	mtsprg 0, r31
	lis r31, lbl_801B1C64@h
	ori r31, r31, lbl_801B1C64@l
	mtsrr0 r31
	rfi
.endfn fn_801B1C48

# -------------------------------------------------------------------------------------------------
# lbl_801B1C64: second half of the DSI entry.
#
# In:   SPRG1 = the r31 of the interrupted code, SPRG0 = address of the faulting instruction.
# Out:  when the copy routine was interrupted: CR and r31 as they were, `rfi` to fn_801B03B8.
#       Otherwise: CR as it was, SRR0 = the faulting address again, SPRG2 = SN_EXC_DSI,
#       r31 = state block, and execution runs on into fn_801B1CBC.
#       SPRG3 holds the condition register in between.
#
# If the fault happened while the stub's own copy routine (fn_801B0340) was running, which that
# routine marks in SN_COPY_ACTIVE, the stub is not entered: execution resumes at fn_801B03B8,
# which clears the mark and returns 0 to whoever called the copy routine (the link register
# still holds that return address). Otherwise the fault belongs to the program, and the stub is
# entered with exception code SN_EXC_DSI.
.fn lbl_801B1C64, global
	mfcr r31                                # the compare below changes cr0
	mtsprg 3, r31
	lis r31, lbl_8030E2A0@h
	ori r31, r31, lbl_8030E2A0@l
	lwz r31, SN_COPY_ACTIVE(r31)
	cmplwi r31, 0x0
	beq .L_dsi_in_program

	mfsprg r31, 3
	mtcrf 255, r31
	lis r31, fn_801B03B8@h
	ori r31, r31, fn_801B03B8@l
	mtsrr0 r31
	mfsprg r31, 1
	rfi

.L_dsi_in_program:
	mfsprg r31, 3
	mtcrf 255, r31
	mfsprg r31, 0
	mtsrr0 r31
	li r31, SN_EXC_DSI
	mtsprg 2, r31
	lis r31, lbl_8030E2A0@h
	ori r31, r31, lbl_8030E2A0@l
	# runs on into fn_801B1CBC
.endfn lbl_801B1C64

# -------------------------------------------------------------------------------------------------
# fn_801B1CBC: common part of the entries above: saves the interrupted program's registers in
# the register image and hands over to fn_801B189C, the exception handler.
#
# In:   r31   = state block
#       SPRG1 = the program's r31
#       SPRG2 = exception code
#       SRR0, SRR1 = the program's instruction address and MSR
#       everything else as the program left it
# Out:  does not return. On arrival at fn_801B189C: r4 = the program's r31, r5 = its link
#       register, r6 = SRR0, r7 = SRR1, r8 = exception code, r1 = the stub's own stack (top at
#       lbl_8030E280), r0-r30, CR and the present MSR stored in the register image, and the
#       special-purpose and floating-point registers stored by fn_801B14B0 and fn_801B12F0.
#
# It does for these entries what lbl_801B17C8 (sn_stub_3_exceptions.s) does for the vector
# code.
.fn fn_801B1CBC, global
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
	mflr r28                                # kept in r28 across the two calls
	mfcr r5
	stw r5, SN_CR(r31)
	mfmsr r5
	stw r5, SN_MSR(r31)
	bl fn_801B14B0                          # special-purpose and segment registers
	bl fn_801B12F0                          # floating-point registers
	mfsprg r4, 1
	mr r5, r28
	mfsrr0 r6
	mfsrr1 r7
	mfsprg r8, 2
	b fn_801B189C
.endfn fn_801B1CBC

# -------------------------------------------------------------------------------------------------
# fn_801B1D74: return the word at SN_TEXT_TO_HOST.
#
# In:   nothing: it loads the state block's address itself, so C code can call it.
# Out:  r3 = the word: not 0 when the stub's messages go to the host and not to OSReport.
#
# Nothing in this game calls it or holds its address.
.fn fn_801B1D74, global
	lis r3, lbl_8030E2A0@h
	ori r3, r3, lbl_8030E2A0@l
	lwz r3, SN_TEXT_TO_HOST(r3)
	blr
.endfn fn_801B1D74

# -------------------------------------------------------------------------------------------------
# fn_801B1D84: load the floating-point registers from an OSContext, if the context says it
# holds them (SN_CTX_STATE_FPSAVED in its state).
#
# In:   r3 = OSContext
# Out:  f0-f31 and FPSCR from the context; the second halves of the paired singles too when
#       HID2 has paired singles enabled. r3 is kept (both callers use it afterwards).
# Uses: r4 (= r3), r5.
#
# After the first instruction this is, word for word, the SDK's __OSLoadFPUContext
# (src/dolphin/os/OSContext.c), which wants the context in r4.
# Called by fn_801B1130 and fn_801B12F0. Both set SN_CTX_STATE_FPSAVED themselves before the
# call and put the old state back after it.
.fn fn_801B1D84, global
	mr r4, r3
	lhz r5, SN_CTX_STATE(r4)
	clrlwi. r5, r5, 31                      # SN_CTX_STATE_FPSAVED
	beq .L_loadfp_done
	lfd f0, SN_CTX_FPSCR(r4)
	mtfsf 255, f0
	mfspr r5, HID2
	extrwi. r5, r5, 1, 2                    # HID2 bit 2: paired singles enabled
	beq .L_loadfp_doubles
	psq_l f0, SN_CTX_PSF+8*0(r4), 0, qr0
	psq_l f1, SN_CTX_PSF+8*1(r4), 0, qr0
	psq_l f2, SN_CTX_PSF+8*2(r4), 0, qr0
	psq_l f3, SN_CTX_PSF+8*3(r4), 0, qr0
	psq_l f4, SN_CTX_PSF+8*4(r4), 0, qr0
	psq_l f5, SN_CTX_PSF+8*5(r4), 0, qr0
	psq_l f6, SN_CTX_PSF+8*6(r4), 0, qr0
	psq_l f7, SN_CTX_PSF+8*7(r4), 0, qr0
	psq_l f8, SN_CTX_PSF+8*8(r4), 0, qr0
	psq_l f9, SN_CTX_PSF+8*9(r4), 0, qr0
	psq_l f10, SN_CTX_PSF+8*10(r4), 0, qr0
	psq_l f11, SN_CTX_PSF+8*11(r4), 0, qr0
	psq_l f12, SN_CTX_PSF+8*12(r4), 0, qr0
	psq_l f13, SN_CTX_PSF+8*13(r4), 0, qr0
	psq_l f14, SN_CTX_PSF+8*14(r4), 0, qr0
	psq_l f15, SN_CTX_PSF+8*15(r4), 0, qr0
	psq_l f16, SN_CTX_PSF+8*16(r4), 0, qr0
	psq_l f17, SN_CTX_PSF+8*17(r4), 0, qr0
	psq_l f18, SN_CTX_PSF+8*18(r4), 0, qr0
	psq_l f19, SN_CTX_PSF+8*19(r4), 0, qr0
	psq_l f20, SN_CTX_PSF+8*20(r4), 0, qr0
	psq_l f21, SN_CTX_PSF+8*21(r4), 0, qr0
	psq_l f22, SN_CTX_PSF+8*22(r4), 0, qr0
	psq_l f23, SN_CTX_PSF+8*23(r4), 0, qr0
	psq_l f24, SN_CTX_PSF+8*24(r4), 0, qr0
	psq_l f25, SN_CTX_PSF+8*25(r4), 0, qr0
	psq_l f26, SN_CTX_PSF+8*26(r4), 0, qr0
	psq_l f27, SN_CTX_PSF+8*27(r4), 0, qr0
	psq_l f28, SN_CTX_PSF+8*28(r4), 0, qr0
	psq_l f29, SN_CTX_PSF+8*29(r4), 0, qr0
	psq_l f30, SN_CTX_PSF+8*30(r4), 0, qr0
	psq_l f31, SN_CTX_PSF+8*31(r4), 0, qr0
.L_loadfp_doubles:
	lfd f0, SN_CTX_FPR+8*0(r4)
	lfd f1, SN_CTX_FPR+8*1(r4)
	lfd f2, SN_CTX_FPR+8*2(r4)
	lfd f3, SN_CTX_FPR+8*3(r4)
	lfd f4, SN_CTX_FPR+8*4(r4)
	lfd f5, SN_CTX_FPR+8*5(r4)
	lfd f6, SN_CTX_FPR+8*6(r4)
	lfd f7, SN_CTX_FPR+8*7(r4)
	lfd f8, SN_CTX_FPR+8*8(r4)
	lfd f9, SN_CTX_FPR+8*9(r4)
	lfd f10, SN_CTX_FPR+8*10(r4)
	lfd f11, SN_CTX_FPR+8*11(r4)
	lfd f12, SN_CTX_FPR+8*12(r4)
	lfd f13, SN_CTX_FPR+8*13(r4)
	lfd f14, SN_CTX_FPR+8*14(r4)
	lfd f15, SN_CTX_FPR+8*15(r4)
	lfd f16, SN_CTX_FPR+8*16(r4)
	lfd f17, SN_CTX_FPR+8*17(r4)
	lfd f18, SN_CTX_FPR+8*18(r4)
	lfd f19, SN_CTX_FPR+8*19(r4)
	lfd f20, SN_CTX_FPR+8*20(r4)
	lfd f21, SN_CTX_FPR+8*21(r4)
	lfd f22, SN_CTX_FPR+8*22(r4)
	lfd f23, SN_CTX_FPR+8*23(r4)
	lfd f24, SN_CTX_FPR+8*24(r4)
	lfd f25, SN_CTX_FPR+8*25(r4)
	lfd f26, SN_CTX_FPR+8*26(r4)
	lfd f27, SN_CTX_FPR+8*27(r4)
	lfd f28, SN_CTX_FPR+8*28(r4)
	lfd f29, SN_CTX_FPR+8*29(r4)
	lfd f30, SN_CTX_FPR+8*30(r4)
	lfd f31, SN_CTX_FPR+8*31(r4)
.L_loadfp_done:
	blr
.endfn fn_801B1D84

# -------------------------------------------------------------------------------------------------
# fn_801B1EAC: save the floating-point registers into an OSContext and mark the context as
# holding them.
#
# In:   r3 = OSContext
# Out:  f0-f31 and FPSCR stored, the second halves of the paired singles too when HID2 has
#       paired singles enabled; SN_CTX_STATE_FPSAVED set in the state. The registers themselves
#       are unchanged (f0 carries FPSCR for a moment and is loaded back).
# Uses: r3, r5 (= the context).
#
# After the first instruction this is, word for word, the SDK's __OSSaveFPUContext
# (src/dolphin/os/OSContext.c), which wants the context in r5.
# Called by fn_801B1130 and fn_801B12F0.
.fn fn_801B1EAC, global
	mr r5, r3
	lhz r3, SN_CTX_STATE(r5)
	ori r3, r3, SN_CTX_STATE_FPSAVED
	sth r3, SN_CTX_STATE(r5)
	stfd f0, SN_CTX_FPR+8*0(r5)
	stfd f1, SN_CTX_FPR+8*1(r5)
	stfd f2, SN_CTX_FPR+8*2(r5)
	stfd f3, SN_CTX_FPR+8*3(r5)
	stfd f4, SN_CTX_FPR+8*4(r5)
	stfd f5, SN_CTX_FPR+8*5(r5)
	stfd f6, SN_CTX_FPR+8*6(r5)
	stfd f7, SN_CTX_FPR+8*7(r5)
	stfd f8, SN_CTX_FPR+8*8(r5)
	stfd f9, SN_CTX_FPR+8*9(r5)
	stfd f10, SN_CTX_FPR+8*10(r5)
	stfd f11, SN_CTX_FPR+8*11(r5)
	stfd f12, SN_CTX_FPR+8*12(r5)
	stfd f13, SN_CTX_FPR+8*13(r5)
	stfd f14, SN_CTX_FPR+8*14(r5)
	stfd f15, SN_CTX_FPR+8*15(r5)
	stfd f16, SN_CTX_FPR+8*16(r5)
	stfd f17, SN_CTX_FPR+8*17(r5)
	stfd f18, SN_CTX_FPR+8*18(r5)
	stfd f19, SN_CTX_FPR+8*19(r5)
	stfd f20, SN_CTX_FPR+8*20(r5)
	stfd f21, SN_CTX_FPR+8*21(r5)
	stfd f22, SN_CTX_FPR+8*22(r5)
	stfd f23, SN_CTX_FPR+8*23(r5)
	stfd f24, SN_CTX_FPR+8*24(r5)
	stfd f25, SN_CTX_FPR+8*25(r5)
	stfd f26, SN_CTX_FPR+8*26(r5)
	stfd f27, SN_CTX_FPR+8*27(r5)
	stfd f28, SN_CTX_FPR+8*28(r5)
	stfd f29, SN_CTX_FPR+8*29(r5)
	stfd f30, SN_CTX_FPR+8*30(r5)
	stfd f31, SN_CTX_FPR+8*31(r5)
	mffs f0
	stfd f0, SN_CTX_FPSCR(r5)
	lfd f0, SN_CTX_FPR+8*0(r5)
	mfspr r3, HID2
	extrwi. r3, r3, 1, 2                    # HID2 bit 2: paired singles enabled
	beq .L_savefp_done
	psq_st f0, SN_CTX_PSF+8*0(r5), 0, qr0
	psq_st f1, SN_CTX_PSF+8*1(r5), 0, qr0
	psq_st f2, SN_CTX_PSF+8*2(r5), 0, qr0
	psq_st f3, SN_CTX_PSF+8*3(r5), 0, qr0
	psq_st f4, SN_CTX_PSF+8*4(r5), 0, qr0
	psq_st f5, SN_CTX_PSF+8*5(r5), 0, qr0
	psq_st f6, SN_CTX_PSF+8*6(r5), 0, qr0
	psq_st f7, SN_CTX_PSF+8*7(r5), 0, qr0
	psq_st f8, SN_CTX_PSF+8*8(r5), 0, qr0
	psq_st f9, SN_CTX_PSF+8*9(r5), 0, qr0
	psq_st f10, SN_CTX_PSF+8*10(r5), 0, qr0
	psq_st f11, SN_CTX_PSF+8*11(r5), 0, qr0
	psq_st f12, SN_CTX_PSF+8*12(r5), 0, qr0
	psq_st f13, SN_CTX_PSF+8*13(r5), 0, qr0
	psq_st f14, SN_CTX_PSF+8*14(r5), 0, qr0
	psq_st f15, SN_CTX_PSF+8*15(r5), 0, qr0
	psq_st f16, SN_CTX_PSF+8*16(r5), 0, qr0
	psq_st f17, SN_CTX_PSF+8*17(r5), 0, qr0
	psq_st f18, SN_CTX_PSF+8*18(r5), 0, qr0
	psq_st f19, SN_CTX_PSF+8*19(r5), 0, qr0
	psq_st f20, SN_CTX_PSF+8*20(r5), 0, qr0
	psq_st f21, SN_CTX_PSF+8*21(r5), 0, qr0
	psq_st f22, SN_CTX_PSF+8*22(r5), 0, qr0
	psq_st f23, SN_CTX_PSF+8*23(r5), 0, qr0
	psq_st f24, SN_CTX_PSF+8*24(r5), 0, qr0
	psq_st f25, SN_CTX_PSF+8*25(r5), 0, qr0
	psq_st f26, SN_CTX_PSF+8*26(r5), 0, qr0
	psq_st f27, SN_CTX_PSF+8*27(r5), 0, qr0
	psq_st f28, SN_CTX_PSF+8*28(r5), 0, qr0
	psq_st f29, SN_CTX_PSF+8*29(r5), 0, qr0
	psq_st f30, SN_CTX_PSF+8*30(r5), 0, qr0
	psq_st f31, SN_CTX_PSF+8*31(r5), 0, qr0
.L_savefp_done:
	blr
.endfn fn_801B1EAC

# -------------------------------------------------------------------------------------------------
# fn_801B1FD8: how many bytes a quantized load or store (psq_l, psq_st and their kin) touches,
# as a byte mask.
#
# In:   r10 = type field of a quantization register (GQR). The code takes 0 as floats, any odd
#             value as 16-bit integers and any other even value as 8-bit integers (the
#             processor's types 4 and 6 are 8 bits wide, 5 and 7 are 16).
#       r4  = the instruction. Bit 16 set means one value is transferred, clear means two
#             (that bit is the W field of psq_l, psq_lu, psq_st, psq_stu).
# Out:  r12 = the mask, one bit per byte: 0x80 = the first byte, 0x40 the second, so eight
#             bytes are 0xff:
#               type 0:            two values 0xff, one value 0xf0
#               type odd:          two values 0xf0, one value 0xc0
#               type even, not 0:  two values 0xc0, one value 0x80
#       r10 = bit 16 of the instruction (0 or 1).
# Uses: r0.
#
# Called four times, all by fn_801B2010 below, in two pairs. Before the first call of a pair
# r10 is loaded with bits 13-15 of the GQR (the type for loads). Before the second, the low
# three bits of the GQR (the type for stores) are put in r11, not r10, so that call gets the
# r10 the first one left behind.
.fn fn_801B1FD8, global
	li r12, 0xff                            # floats
	li r0, 0xf0
	cmpwi r10, 0x0
	beq .L_psqwidth_count
	li r12, 0xf0                            # 16-bit integers
	li r0, 0xc0
	andi. r10, r10, 0x1
	bne .L_psqwidth_count
	li r12, 0xc0                            # 8-bit integers
	li r0, 0x80
.L_psqwidth_count:
	extrwi. r10, r4, 1, 16
	beq .L_psqwidth_done
	mr r12, r0                              # one value only
.L_psqwidth_done:
	blr
.endfn fn_801B1FD8

# -------------------------------------------------------------------------------------------------
# fn_801B2010: after a data-breakpoint hit, did the instruction touch a byte that counts?
#
# Called by fn_801B189C for exception code SN_EXC_DSI when the saved DSISR has bit 9 set.
# In:   r31 = state block, the program's registers already in the register image
# Out:  r3 = 1  every byte touched in the watched block is set in SN_WATCH_IGNORE. The caller
#               then lets the instruction run once with DABR off (single step) and the program
#               carries on.
#       r3 = 0  a byte that is not set there was touched, or SN_WATCH_IGNORE is 0, or the
#               instruction is not one of those decoded below. The caller then stops the
#               program with exception code SN_EXC_DATA_BREAK.
# Uses: r0, r3-r12, r30 (return address).
#
# Decodes the instruction at SN_SRR0, works out which bytes of the 8-byte block watched by DABR
# it accessed, and tests them against the byte at SN_WATCH_IGNORE.
# Byte masks here have one bit per byte: 0x80 is the byte at the lowest address, so an access
# of 1, 2, 4 and 8 bytes is 0x80, 0xc0, 0xf0 and 0xff.
.fn fn_801B2010, global
	mflr r30
	lbz r3, SN_WATCH_IGNORE(r31)
	cmpwi r3, 0x0
	beq .L_watch_return_0                   # nothing may be ignored
	xori r3, r3, 0xff                       # r3 = the bytes that count
	lwz r4, SN_SRR0(r31)
	lwz r4, 0x0(r4)                         # r4 = the instruction
	srwi r5, r4, 26                         # r5 = primary opcode
	extrwi r6, r4, 10, 21                   # r6 = extended opcode (bits 21-30)
	lwz r11, SN_DAR(r31)                    # r11 = address the breakpoint matched on
	lwz r8, SN_DABR(r31)
	clrrwi r8, r8, 3                        # DABR without its flag bits: the watched block
	subf r7, r8, r11                        # r7 = DAR's place in the block, in bytes
	extrwi. r9, r4, 5, 11                   # rA field
	bne .L_watch_load_ra
	li r9, 0x0                              # a zero rA field is taken as the value 0
	b .L_watch_have_ra
.L_watch_load_ra:
	slwi r9, r9, 3
	lwzx r9, r9, r31                        # r9 = the program's rA (rN is at SN_GPR + 8*N)
.L_watch_have_ra:
	extrwi r10, r4, 5, 16                   # rB field
	slwi r10, r10, 3
	lwzx r10, r10, r31                      # r10 = the program's rB
	cmpwi r5, 0x4
	beq .L_watch_opcode_4
	cmpwi r5, 0x1f
	beq .L_watch_opcode_31

	# Displacement forms: effective address = (rA|0) + 16-bit displacement.
	extsh r8, r4
	add r8, r8, r9                          # r8 = effective address
	cmpwi r5, 0x22                          # lbz
	beq .L_watch_1_byte
	cmpwi r5, 0x23                          # lbzu
	beq .L_watch_1_byte
	cmpwi r5, 0x26                          # stb
	beq .L_watch_1_byte
	cmpwi r5, 0x27                          # stbu
	beq .L_watch_1_byte
	cmpwi r5, 0x2a                          # lha
	beq .L_watch_2_bytes
	cmpwi r5, 0x2b                          # lhau
	beq .L_watch_2_bytes
	cmpwi r5, 0x28                          # lhz
	beq .L_watch_2_bytes
	cmpwi r5, 0x29                          # lhzu
	beq .L_watch_2_bytes
	cmpwi r5, 0x2c                          # sth
	beq .L_watch_2_bytes
	cmpwi r5, 0x2d                          # sthu
	beq .L_watch_2_bytes
	cmpwi r5, 0x20                          # lwz
	beq .L_watch_4_bytes
	cmpwi r5, 0x21                          # lwzu
	beq .L_watch_4_bytes
	cmpwi r5, 0x24                          # stw
	beq .L_watch_4_bytes
	cmpwi r5, 0x25                          # stwu
	beq .L_watch_4_bytes
	cmpwi r5, 0x30                          # lfs
	beq .L_watch_4_bytes
	cmpwi r5, 0x31                          # lfsu
	beq .L_watch_4_bytes
	cmpwi r5, 0x34                          # stfs
	beq .L_watch_4_bytes
	cmpwi r5, 0x35                          # stfsu
	beq .L_watch_4_bytes
	cmpwi r5, 0x32                          # lfd
	beq .L_watch_8_bytes
	cmpwi r5, 0x33                          # lfdu
	beq .L_watch_8_bytes
	cmpwi r5, 0x36                          # stfd
	beq .L_watch_8_bytes
	cmpwi r5, 0x37                          # stfdu
	beq .L_watch_8_bytes
	cmpwi r5, 0x2e                          # lmw
	beq .L_watch_multiple
	cmpwi r5, 0x2f                          # stmw
	beq .L_watch_multiple

	# Whatever is left is decoded as a paired-single load or store: 12-bit displacement,
	# W in bit 16, GQR number in bits 17-19.
	slwi r8, r4, 20
	srawi r8, r8, 20                        # sign-extended 12-bit displacement
	add r8, r8, r9                          # r8 = effective address
	extrwi r9, r4, 3, 17                    # GQR number
	slwi r9, r9, 3
	addi r9, r9, SN_GQR
	lwzx r9, r9, r31                        # r9 = the program's GQR
	extrwi r10, r9, 3, 13                   # r10 = its load type (GQR bits 13-15)
	bl fn_801B1FD8                          # r12 = byte mask for type r10, one or two values by W
	cmpwi r5, 0x38                          # psq_l
	beq .L_watch_test
	cmpwi r5, 0x39                          # psq_lu
	beq .L_watch_test
	# The store type (GQR bits 29-31) goes to r11, but fn_801B1FD8 reads the type from r10,
	# which its first call left holding the W bit; and r11 was the DAR that .L_watch_test
	# subtracts from.
	clrlwi r11, r9, 29
	bl fn_801B1FD8
	cmpwi r5, 0x3c                          # psq_st
	beq .L_watch_test
	cmpwi r5, 0x3d                          # psq_stu
	beq .L_watch_test
	b .L_watch_return_0                     # not a load or store known here

	# Primary opcode 4, the indexed paired-single forms: effective address = (rA|0) + rB.
	# r6 also holds the instruction's bits 21-24, where these forms keep W and the GQR number,
	# so the compares below only succeed when both are 0. The GQR number and (in fn_801B1FD8) W
	# are read from bits 17-19 and 16 as for the displacement forms; here those bits are part
	# of rB.
.L_watch_opcode_4:
	add r8, r9, r10                         # r8 = effective address
	extrwi r9, r4, 3, 17
	slwi r9, r9, 3
	addi r9, r9, SN_GQR
	lwzx r9, r9, r31                        # r9 = a GQR of the program
	extrwi r10, r9, 3, 13                   # its load type
	bl fn_801B1FD8                          # r12 = byte mask
	cmpwi r6, 0x6                           # psq_lx
	beq .L_watch_test
	cmpwi r6, 0x26                          # psq_lux
	beq .L_watch_test
	clrlwi r11, r9, 29                      # store type to r11: see the first such pair
	bl fn_801B1FD8
	cmpwi r6, 0x7                           # psq_stx
	beq .L_watch_test
	cmpwi r6, 0x27                          # psq_stux
	beq .L_watch_test
	b .L_watch_return_0

	# Primary opcode 31, the indexed forms: effective address = (rA|0) + rB.
.L_watch_opcode_31:
	add r8, r9, r10                         # r8 = effective address
	cmpwi r6, 0x77                          # lbzux
	beq .L_watch_1_byte
	cmpwi r6, 0x57                          # lbzx
	beq .L_watch_1_byte
	cmpwi r6, 0xf7                          # stbux
	beq .L_watch_1_byte
	cmpwi r6, 0xd7                          # stbx
	beq .L_watch_1_byte
	cmpwi r6, 0x177                         # lhaux
	beq .L_watch_2_bytes
	cmpwi r6, 0x157                         # lhax
	beq .L_watch_2_bytes
	cmpwi r6, 0x137                         # lhzux
	beq .L_watch_2_bytes
	cmpwi r6, 0x117                         # lhzx
	beq .L_watch_2_bytes
	cmpwi r6, 0x1b7                         # sthux
	beq .L_watch_2_bytes
	cmpwi r6, 0x197                         # sthx
	beq .L_watch_2_bytes
	cmpwi r6, 0x316                         # lhbrx
	beq .L_watch_2_bytes
	cmpwi r6, 0x396                         # sthbrx
	beq .L_watch_2_bytes
	cmpwi r6, 0x37                          # lwzux
	beq .L_watch_4_bytes
	cmpwi r6, 0x17                          # lwzx
	beq .L_watch_4_bytes
	cmpwi r6, 0xb7                          # stwux
	beq .L_watch_4_bytes
	cmpwi r6, 0x97                          # stwx
	beq .L_watch_4_bytes
	cmpwi r6, 0x216                         # lwbrx
	beq .L_watch_4_bytes
	cmpwi r6, 0x296                         # stwbrx
	beq .L_watch_4_bytes
	cmpwi r6, 0x237                         # lfsux
	beq .L_watch_4_bytes
	cmpwi r6, 0x217                         # lfsx
	beq .L_watch_4_bytes
	cmpwi r6, 0x2b7                         # stfsux
	beq .L_watch_4_bytes
	cmpwi r6, 0x297                         # stfsx
	beq .L_watch_4_bytes
	cmpwi r6, 0x3d7                         # stfiwx
	beq .L_watch_4_bytes
	cmpwi r6, 0x14                          # lwarx
	beq .L_watch_4_bytes
	cmpwi r6, 0x96                          # stwcx.
	beq .L_watch_4_bytes
	cmpwi r6, 0x277                         # lfdux
	beq .L_watch_8_bytes
	cmpwi r6, 0x257                         # lfdx
	beq .L_watch_8_bytes
	cmpwi r6, 0x2f7                         # stfdux
	beq .L_watch_8_bytes
	cmpwi r6, 0x2d7                         # stfdx
	beq .L_watch_8_bytes
	cmpwi r6, 0x215                         # lswx
	beq .L_watch_string_xer
	cmpwi r6, 0x295                         # stswx
	beq .L_watch_string_xer
	mr r8, r9                               # lswi, stswi have no index: address = (rA|0)
	cmpwi r6, 0x255                         # lswi
	beq .L_watch_string_nb
	cmpwi r6, 0x2d5                         # stswi
	beq .L_watch_string_nb
	b .L_watch_return_0

	# String moves. r4 becomes the byte count, r8 is the address of the first byte.
.L_watch_string_nb:
	extrwi. r4, r4, 5, 16                   # lswi, stswi: count is the NB field
	bne .L_watch_string
	li r4, 0x20                             # NB = 0 means 32 bytes
	b .L_watch_string
.L_watch_string_xer:
	lwz r4, SN_XER(r31)                     # lswx, stswx: count comes from XER
	clrlwi r5, r4, 25                       # its low 7 bits to r5, which the next instruction
	                                        # overwrites: the count used is r4, the whole XER
.L_watch_string:
	subf. r5, r8, r11                       # r5 = bytes of the move that lie before DAR
	beq .L_watch_string_mask
	subf r4, r5, r4                         # leave them out of the count
	mr r8, r11                              # and count from DAR
.L_watch_string_mask:
	li r12, 0xff
	cmpwi r4, 0x8
	bge .L_watch_test                       # 8 bytes or more
	li r5, 0x8
	subf r4, r4, r5
	slw r12, r12, r4
	andi. r12, r12, 0xff                    # r12 = one bit for each of the r4 bytes
	b .L_watch_test

	# lmw, stmw: r8 is the address of the first word.
.L_watch_multiple:
	subf. r5, r8, r11                       # r5 = bytes of the move that lie before DAR
	beq .L_watch_8_bytes
	mr r8, r11                              # count from DAR
	extrwi r6, r4, 5, 6                     # first register moved
	li r4, 0x20
	subf r4, r6, r4                         # number of registers: up to r31
	slwi r4, r4, 2                          # bytes in all
	subf r4, r5, r4                         # bytes from DAR on
	cmpwi r4, 0x4
	beq .L_watch_4_bytes                    # only the last word is left
	b .L_watch_8_bytes

.L_watch_1_byte:
	li r12, 0x80
	b .L_watch_test
.L_watch_2_bytes:
	li r12, 0xc0
	b .L_watch_test
.L_watch_4_bytes:
	li r12, 0xf0
	b .L_watch_test
.L_watch_8_bytes:
	li r12, 0xff

	# r12 = byte mask of the access, counted from address r8; r11 = DAR; r7 = DAR's place in
	# the watched block; r3 = the bytes of the block that count.
.L_watch_test:
	subf r8, r8, r11                        # r8 = DAR - address of the access
	slw r4, r12, r8                         # line the mask up: 0x80 is now the byte at DAR
	                                        # (earlier bytes sit above 0x80)
	srw r4, r4, r7                          # 0x80 is now the first byte of the watched block:
	                                        # r4 = bytes of the block that were touched
	and. r3, r3, r4
	bne .L_watch_return_0                   # one of them counts
	li r3, 0x1
	mtlr r30
	blr
.L_watch_return_0:
	li r3, 0x0
	mtlr r30
	blr
.endfn fn_801B2010

# -------------------------------------------------------------------------------------------------
# This file ends here, at 0x801B23A8. In the original, eight zero bytes follow
# (0x801B23A8..0x801B23B0) that no code or data refers to; apparently alignment padding. They
# bring the next routine, fn_801B23B0 (sn_stub_5_file_server.s), to a 16-byte boundary, and
# they are not in this file because the build keeps such padding as a unit of its own.
# fn_801B23B0 uses a block of data of its own, so the original source apparently began a new
# file there. Eight zero bytes also precede the stub's first routine, fn_801B0340, which is on
# a 16-byte boundary too. The only other zero words in the stub are inside the vector code.
