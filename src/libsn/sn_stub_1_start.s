.include "macros.inc"
.include "sn_stub.inc"

# =================================================================================================
# SN Systems debugger stub, part 1 of 6: 0x801B0340..0x801B0898
# Start-up and the command loop.
#
#   fn_801B0340               copies memory; a bad address ends the copy
#   fn_801B03B8               where such a copy continues after the fault
#   fn_801B03C8               callback of the comms driver: the host sent something
#   EnableMetroTRKInterrupts  switches the comms driver's interrupt on (called by OSInit)
#   fn_801B051C               starts the stub (called by __start)
#   fn_801B076C               sets the word at 0x6d4 of the state block
#   fn_801B0780               the command loop
#   fn_801B086C               error exit of the command handlers: "Comms Error"
#   fn_801B0894               the handler of commands that do nothing
#
# Conventions of parts 1 to 5 (the driver, part 6, uses r31 as an ordinary saved register):
#   r31   holds the address of the state block, lbl_8030E2A0, in the routines that use the
#         state block. Routines inside the stub expect it to be set and never save it. Of the
#         routines called from outside the stub, fn_801B03C8, EnableMetroTRKInterrupts and
#         fn_801B051C (C convention, stack frame) save the caller's r31 and load the address
#         themselves; InitMetroTRK makes a frame but expects its caller to have set r31;
#         fn_801B076C and fn_801B1D74 make no frame and load the address into r3.
#   r30   holds the return address of an inner routine (mflr r30 ... mtlr r30; blr), so such
#         routines need no stack. While the stub is in control every register of the program
#         is in the register image, so inner routines use any register without saving it.
#   Most addresses and 32-bit constants are built with lis + ori, even where the upper half
#   is 0 (the two instructions before .L_loop_read).
# The names shared by all parts are in sn_stub.inc; docs/sn_debugger_stub.md describes the stub as a whole.
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# fn_801B0340: copy memory; a bad address ends the copy instead of stopping the stub.
#
# In:   r3 = destination, r4 = source, r5 = number of bytes, r31 = state block
# Out:  r3 = 1 when everything was copied, 0 when an exception cut it short (see fn_801B03B8)
# Uses: r4, r5 (both end at the last source unit), r6. No stack, and LR is not touched, so the
#       abort path can return to the caller with a plain blr.
#
# Words are copied when destination, source and length are all multiples of 4, bytes otherwise.
# Both loops test at the bottom: a length of 0 still copies one word or byte.
# SN_COPY_ACTIVE is 1 for the duration. The stub's DSI entry fn_801B1C48 (reached from the
# vector at 0x300, or from libsn's fn_801B3C64) continues at lbl_801B1C64, which tests the flag
# and, when it is set, returns from the exception to fn_801B03B8.
# Called by fn_801B051C and by the routines that move memory for the host or build a packet:
# fn_801B08D8, fn_801B0918, fn_801B0968, fn_801B0A04, fn_801B0D88 and fn_801B1088.
.fn fn_801B0340, global
	li r6, 1
	stw r6, SN_COPY_ACTIVE(r31)
	andi. r6, r3, 0x3
	bne .L_copy_bytes
	andi. r6, r4, 0x3
	bne .L_copy_bytes
	andi. r6, r5, 0x3
	bne .L_copy_bytes
	subi r3, r3, 4                          # the loop pre-increments (lwzu, stwu)
	subi r4, r4, 4
	add r5, r5, r4                          # r5 = address of the last source word
.L_copy_word_loop:
	lwzu r6, 4(r4)
	stwu r6, 4(r3)
	cmplw r4, r5
	blt .L_copy_word_loop
	li r6, 0
	stw r6, SN_COPY_ACTIVE(r31)
	li r3, 1
	blr
.L_copy_bytes:
	subi r3, r3, 1
	subi r4, r4, 1
	add r5, r5, r4                          # r5 = address of the last source byte
.L_copy_byte_loop:
	lbzu r6, 1(r4)
	stbu r6, 1(r3)
	cmplw r4, r5
	blt .L_copy_byte_loop
	li r6, 0
	stw r6, SN_COPY_ACTIVE(r31)
	li r3, 1
	blr
.endfn fn_801B0340

# -------------------------------------------------------------------------------------------------
# fn_801B03B8: where a copy that hit a bad address continues.
#
# Nothing branches here. lbl_801B1C64 puts this address in SRR0 when SN_COPY_ACTIVE is set and
# returns from the exception, so this runs with the registers fn_801B0340 had at the faulting
# instruction: r31 = state block, LR = return address of fn_801B0340's caller.
# Out:  r3 = 0, SN_COPY_ACTIVE cleared.
# Uses: r6.
.fn fn_801B03B8, global
	li r6, 0
	stw r6, SN_COPY_ACTIVE(r31)
	li r3, 0
	blr
.endfn fn_801B03B8

# -------------------------------------------------------------------------------------------------
# fn_801B03C8: callback of the comms driver: the host sent something while the program runs.
#
# fn_801B051C hands this address to the driver's init function. The drivers call it from their
# interrupt handler: the stub's own from fn_801B2C80, the SDK's from MWCallback (the C source
# passes it only a 0, but neither DBGHandler nor MWCallback changes r4 on the way).
# In:   r4 = OSContext of the interrupted code. r3 is not used.
# Out:  nothing.
# C convention: makes a frame, saves and restores r31, loads the state block's address itself.
#
# Does nothing while the stub is in control (lbl_8024AD10 not 0: fn_801B189C sets it on the way
# into the command loop, fn_801B0ED4 clears it, and it is 1 in .data to begin with). While
# lbl_8024AFD0 is not 0 the event is passed to fn_801B3894, a C function of libsn that
# dispatches on that value (the state of libsn's block transfer: fn_801B33F8 sets it,
# fn_801B3908 moves it on). Otherwise the program is made to stop after its next instruction:
# SN_MSR_SE is set in the MSR it resumes with and SN_RESUME is set, so that the trace exception
# lands in the command loop, which serves one command and resumes the program. In a mode other
# than SN_MODE_EXI2 and SN_MODE_DB this is done only if the driver's peek function reports
# something waiting.
# Two precautions about the program's own handling of the MSR, apparently to keep the
# single-step bit out of values the program reads and writes back:
#   - a program stopped in the first four instructions of OSDisableInterrupts (mfmsr r3;
#     rlwinm; mtmsr; rlwinm) is moved back to its first instruction;
#   - if the instruction to be stepped is mfmsr, its address and target register are recorded
#     (SN_MFMSR_ADDR, SN_MFMSR_SLOT), and the trace path of fn_801B189C clears the trace bits
#     in the saved register afterwards.
.fn fn_801B03C8, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	stw r4, 0xc(r1)                         # the context pointer, needed after the calls below
	lis r6, lbl_8024AD10@h
	ori r6, r6, lbl_8024AD10@l
	lwz r5, 0(r6)
	cmpwi r5, 0
	bne .L_callback_done                    # the stub is in control already
	lis r3, lbl_8024AFD0@h
	ori r3, r3, lbl_8024AFD0@l
	lwz r3, 0(r3)
	cmpwi r3, 0
	beq .L_callback_for_stub
	bl fn_801B3894                          # r3 = the value of lbl_8024AFD0
	b .L_callback_done
.L_callback_for_stub:
	lis r31, lbl_8030E2A0@h
	ori r31, r31, lbl_8030E2A0@l
	lwz r3, SN_MODE(r31)
	cmpwi r3, SN_MODE_EXI2
	beq .L_callback_stop_program
	cmpwi r3, SN_MODE_DB
	beq .L_callback_stop_program
	lwz r0, SN_COMM_PEEK(r31)               # any other mode: only if bytes are really waiting
	mtlr r0
	blrl
	cmpwi r3, 0
	beq .L_callback_done
.L_callback_stop_program:
	lwz r4, 0xc(r1)
	lwz r5, SN_CTX_SRR1(r4)
	ori r5, r5, SN_MSR_SE
	stw r5, SN_CTX_SRR1(r4)
	li r5, 1
	stw r5, SN_RESUME(r31)
	lwz r10, SN_CTX_SRR0(r4)                # r10 = the instruction the program continues with
	lis r7, OSDisableInterrupts@h
	ori r7, r7, OSDisableInterrupts@l
	cmplw r10, r7
	blt .L_callback_check_mfmsr
	lis r8, OSDisableInterrupts+0xC@h
	ori r8, r8, OSDisableInterrupts+0xC@l
	cmplw r10, r8
	bgt .L_callback_check_mfmsr
	stw r7, SN_CTX_SRR0(r4)                 # inside OSDisableInterrupts: run it from the top
	mr r10, r7
.L_callback_check_mfmsr:
	lwz r7, 0(r10)
	rlwinm r9, r7, 0, 11, 5                 # the instruction without its register field
	lis r8, SN_OP_MFMSR@h
	ori r8, r8, SN_OP_MFMSR@l
	cmpw r9, r8
	bne .L_callback_done
	rlwinm r7, r7, 14, 24, 28               # register number * 8 = offset of its slot
	stw r7, SN_MFMSR_SLOT(r31)
	stw r10, SN_MFMSR_ADDR(r31)
.L_callback_done:
	lwz r31, 0x8(r1)
	lwz r0, 0x14(r1)
	addi r1, r1, 0x10
	mtlr r0
	blr
.endfn fn_801B03C8

# -------------------------------------------------------------------------------------------------
# EnableMetroTRKInterrupts: switch the comms driver's interrupt on.
#
# The name is the one the SDK expects of a debugger: OSInit calls it near its end when the BI2
# debug flag is 2 or more (src/dolphin/os/OS.c).
# In:   nothing.
# Out:  nothing (r3 is whatever the last call left).
# C convention: makes a frame, saves and restores r31.
#
# Clears SN_RESUME, calls the driver's interrupt-enable function and reports
# "\nInt mode enabled\n" through OSReport. In SN_MODE_OWN it then calls two C functions of
# libsn: fn_801B3A44 (installs fn_801B3908 as the OS's handler of interrupt 0x10, which is
# OS_INTR_EXI_2_TC, unmasks it, and sets bit 3 and clears bit 2 of SN_EXI2_CSR) and
# fn_801B3FAC (acts only when lbl_8024AFE0 holds 0xFFFF8000, see fn_801B051C: installs
# fn_801B3C64 as the OS's handler of exception 2, DSI).
.fn EnableMetroTRKInterrupts, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	lis r31, lbl_8030E2A0@h
	ori r31, r31, lbl_8030E2A0@l
	li r5, 0
	stw r5, SN_RESUME(r31)
	lwz r0, SN_COMM_INIT_INT(r31)
	mtlr r0
	blrl
	mr r4, r3                               # the driver's result; the text has no % for it
	lis r3, lbl_8024ADF8@h                  # "\nInt mode enabled\n"
	ori r3, r3, lbl_8024ADF8@l
	bl OSReport
	lwz r3, SN_MODE(r31)
	cmpwi r3, SN_MODE_OWN
	bne .L_enable_done
	bl fn_801B3A44
	bl fn_801B3FAC
.L_enable_done:
	lwz r31, 0x8(r1)
	addi r1, r1, 0x10
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn EnableMetroTRKInterrupts

# -------------------------------------------------------------------------------------------------
# fn_801B051C: start the stub: choose the comms driver, take over exception vectors, patch the
# places in the program through which it calls the stub.
#
# Called once, by __start, when the BI2 debug flag is 2 or more.
# In:   r3 = mode: the debug flag itself, one of the SN_MODE_ values
# Out:  r3 = 1 for any other mode. By then the mode has been stored in SN_MODE and
#       SN_TEXT_TO_HOST cleared; nothing else is done. In that case r31 is NOT restored: the
#       frame is dropped with the state block's address still in it.
#       Otherwise r3 is not set (it is what the last ICInvalidateRange left).
# C convention: makes a frame, saves r31.
#
# In order:
#   - stores the mode and picks the driver table for it;
#   - SN_MODE_OWN only: sets SN_TEXT_TO_HOST; replaces the start of the SDK's WriteUARTN by the
#     word SN_SVC_TEXT and blr, and of InitializeUART by "li r3, 0; blr", so that what the
#     program prints reaches the host; passes the word stored just below the BI2 block to
#     libsn's fn_801B3F8C (C: if it is 0xFFFF8000, keeps it in lbl_8024AFE0 and clears
#     lbl_8024AD1C, the word that makes this routine take over the DSI vector);
#   - copies the table to SN_COMM_TABLE, calls the driver's init and open functions;
#   - calls InitMetroTRK (the stub's own, in sn_stub_4_vectors.s) with the masks of the
#     exceptions to catch: program, trace and breakpoint always; DSI, ISI and alignment each if
#     its word in .data (lbl_8024AD1C, lbl_8024AD18, lbl_8024AD20; all 1 in the file) is not 0;
#   - if PPCHalt consists of the five instructions listed at lbl_8024AD84, replaces its fourth
#     by the word SN_SVC_PAUSE, so that a halting program stops in the stub;
#   - calls fn_801B25B0, which stores service words into the twelve file-server entries at
#     fn_801B26A0;
#   - flushes the data cache and invalidates the instruction cache over 0x100 bytes at each of
#     the four patched places (the two UART functions also when they were not patched).
.fn fn_801B051C, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	lis r31, lbl_8030E2A0@h
	ori r31, r31, lbl_8030E2A0@l
	stw r3, SN_MODE(r31)
	li r5, 0
	stw r5, SN_TEXT_TO_HOST(r31)
	lis r4, lbl_8024AD30@h                  # EXI2_Init, EXI2_EnableInterrupts, EXI2_Poll, ...
	ori r4, r4, lbl_8024AD30@l
	cmpwi r3, SN_MODE_EXI2
	beq .L_start_have_driver
	lis r4, lbl_8024AD4C@h                  # DBInitComm, DBInitInterrupts, DBQueryData, ...
	ori r4, r4, lbl_8024AD4C@l
	cmpwi r3, SN_MODE_DB
	beq .L_start_have_driver
	lis r4, lbl_8024AD68@h                  # fn_801B2700, fn_801B2854, fn_801B289C, ...
	ori r4, r4, lbl_8024AD68@l
	cmpwi r3, SN_MODE_OWN
	bne .L_start_bad_mode
	li r5, 1
	stw r5, SN_TEXT_TO_HOST(r31)
	lis r3, WriteUARTN@h                    # WriteUARTN(buffer, length) becomes: SN_SVC_TEXT; blr
	ori r3, r3, WriteUARTN@l
	li r5, SN_SVC_TEXT
	stw r5, 0x0(r3)
	lis r5, SN_OP_BLR@h
	ori r5, r5, SN_OP_BLR@l
	stw r5, 0x4(r3)
	lis r3, InitializeUART@h                # InitializeUART becomes: li r3, 0; blr
	ori r3, r3, InitializeUART@l
	lis r5, SN_OP_LI_R3@h                   # the lower half of this word is 0
	stw r5, 0x0(r3)
	lis r5, SN_OP_BLR@h
	ori r5, r5, SN_OP_BLR@l
	stw r5, 0x4(r3)
	lis r3, SN_OS_BI2_PTR@h
	ori r3, r3, SN_OS_BI2_PTR@l
	lwz r3, 0x0(r3)                         # r3 = address of the BI2 block
	subi r3, r3, 4
	lwz r3, 0x0(r3)                         # the word just below it
	bl fn_801B3F8C                          # (leaves r4, the table address, alone)
	b .L_start_have_driver
.L_start_bad_mode:
	li r3, 1
	addi r1, r1, 0x10                       # r31 is not reloaded on this path
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.L_start_have_driver:
	addi r3, r31, SN_COMM_TABLE             # r4 = the table chosen above
	li r5, SN_COMM_TABLE_SIZE
	bl fn_801B0340
	li r5, 0
	stw r5, SN_RESUME(r31)
	addi r3, r31, SN_COMM_INPUT_PTR
	stw r5, 0x0(r3)
	lis r4, fn_801B03C8@h
	ori r4, r4, fn_801B03C8@l
	lwz r0, SN_COMM_INIT(r31)               # init(r3 = &SN_COMM_INPUT_PTR, r4 = the callback)
	mtlr r0
	blrl
	lwz r0, SN_COMM_OPEN(r31)
	mtlr r0
	blrl
	lis r3, SN_HOOK_VECTORS@h
	ori r3, r3, SN_HOOK_VECTORS@l
	li r4, SN_HOOK_OS_MASK
	lis r5, lbl_8024AD1C@h
	ori r5, r5, lbl_8024AD1C@l
	lwz r5, 0x0(r5)
	cmpwi r5, 0
	beq .L_start_option_isi
	ori r3, r3, SN_HOOK_DSI
	ori r4, r4, SN_HOOK_DSI
.L_start_option_isi:
	lis r5, lbl_8024AD18@h
	ori r5, r5, lbl_8024AD18@l
	lwz r5, 0x0(r5)
	cmpwi r5, 0
	beq .L_start_option_alignment
	ori r3, r3, SN_HOOK_ISI
	ori r4, r4, SN_HOOK_ISI
.L_start_option_alignment:
	lis r5, lbl_8024AD20@h
	ori r5, r5, lbl_8024AD20@l
	lwz r5, 0x0(r5)
	cmpwi r5, 0
	beq .L_start_hook
	ori r3, r3, SN_HOOK_ALIGNMENT
	ori r4, r4, SN_HOOK_ALIGNMENT
.L_start_hook:
	bl InitMetroTRK
	li r3, 0
	stw r3, 0x688(r31)                      # three words with no other use in the stub
	stw r3, 0x68c(r31)
	stw r3, 0x690(r31)
	lis r5, PPCHalt@h
	ori r5, r5, PPCHalt@l
	lis r3, lbl_8024AD84@h                  # sync; nop; li r3, 0; nop; b -0xC; -1 ends it
	ori r3, r3, lbl_8024AD84@l
.L_start_compare_halt:
	lwz r4, 0x0(r3)
	cmpwi r4, -1
	beq .L_start_patch_halt                 # reached the end mark: every word was equal
	lwz r6, 0x0(r5)
	cmplw r6, r4
	bne .L_start_patch_calls                # PPCHalt is not the expected code: leave it alone
	addi r3, r3, 4
	addi r5, r5, 4
	b .L_start_compare_halt
.L_start_patch_halt:
	lis r3, PPCHalt@h
	ori r3, r3, PPCHalt@l
	li r31, SN_SVC_PAUSE                    # r31 is a scratch register from here on: no state
	stw r31, 0xc(r3)                        # block after this point. 0xC = PPCHalt's second nop
.L_start_patch_calls:
	bl fn_801B25B0
	lis r3, WriteUARTN@h
	ori r3, r3, WriteUARTN@l
	li r4, 0x100
	bl DCFlushRange
	lis r3, InitializeUART@h
	ori r3, r3, InitializeUART@l
	li r4, 0x100
	bl DCFlushRange
	lis r3, fn_801B26A0@h                   # the file-server entries fn_801B25B0 wrote to
	ori r3, r3, fn_801B26A0@l
	li r4, 0x100
	bl DCFlushRange
	lis r3, PPCHalt@h
	ori r3, r3, PPCHalt@l
	li r4, 0x100
	bl DCFlushRange
	lis r3, WriteUARTN@h
	ori r3, r3, WriteUARTN@l
	li r4, 0x100
	bl ICInvalidateRange
	lis r3, InitializeUART@h
	ori r3, r3, InitializeUART@l
	li r4, 0x100
	bl ICInvalidateRange
	lis r3, fn_801B26A0@h
	ori r3, r3, fn_801B26A0@l
	li r4, 0x100
	bl ICInvalidateRange
	lis r3, PPCHalt@h
	ori r3, r3, PPCHalt@l
	li r4, 0x100
	bl ICInvalidateRange
	lwz r31, 0x8(r1)
	addi r1, r1, 0x10
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn fn_801B051C

# -------------------------------------------------------------------------------------------------
# fn_801B076C: set the word at 0x6d4 of the state block to 1.
#
# In:   nothing: it loads the state block's address itself, so C code can call it.
# Uses: r3, r4.
#
# Nothing in the game calls it (no branch to it and no pointer to it in main.dol), and nothing
# else in the stub stores to that word. Its only reader is command 0x08 (fn_801B0AF4), which
# sends it to the host together with SN_RESUME. What the 1 means to the host is not shown.
.fn fn_801B076C, global
	lis r3, lbl_8030E2A0@h
	ori r3, r3, lbl_8030E2A0@l
	li r4, 1
	stw r4, 0x6d4(r3)
	blr
.endfn fn_801B076C

# -------------------------------------------------------------------------------------------------
# fn_801B0780: the command loop: wait for a packet from the host and run its handler.
#
# Entered with a branch, never called: from the end of fn_801B189C once the program's registers
# are saved, and from its own end. It does not return: it leaves through fn_801B0ED4, which
# reloads the program's registers and resumes it.
# In:   r31 = state block
# Uses: r0, r3-r5, LR, and whatever the handler and the text routines use.
#
# Each round: call the driver's peek function until it reports bytes waiting (there is no time
# limit), read them, at most SN_PKT_MAX, into SN_PKT, and call the handler that the table
# lbl_8024ADA0 holds for the command number in the packet's first byte (the table is listed in
# sn_stub_2_commands.s). A handler is called with r31 set and returns with blr (handlers keep
# LR in r30). Afterwards: SN_RESUME still 0 means the program stays stopped and the loop goes
# round again; otherwise the program is resumed.
# A failed read or a command number of SN_CMD_COUNT or more is reported as text, through
# OSReport or, when SN_TEXT_TO_HOST is set, to the host (fn_801B1088).
.fn fn_801B0780, global
	li r3, 0
	stw r3, SN_RX_PENDING(r31)
.L_loop_wait:
	lwz r0, SN_COMM_PEEK(r31)
	mtlr r0
	blrl
	cmpwi r3, 0
	beq .L_loop_wait
	stw r3, SN_RX_PENDING(r31)
	cmplwi r3, SN_PKT_MAX
	ble .L_loop_read
	lis r3, SN_PKT_MAX@h                    # (0: the constant fits in the ori alone)
	ori r3, r3, SN_PKT_MAX@l
.L_loop_read:
	mr r4, r3
	stw r4, SN_RX_LENGTH(r31)
	addi r3, r31, SN_PKT
	lwz r0, SN_COMM_READ(r31)
	mtlr r0
	blrl
	cmpwi r3, 0
	beq .L_loop_have_packet
	lis r3, lbl_8024AE0C@h                  # "*** CMD READ ERROR ***\n"
	ori r3, r3, lbl_8024AE0C@l
	lwz r4, SN_TEXT_TO_HOST(r31)
	cmpwi r4, 0
	bne .L_loop_read_error_to_host
	bl OSReport
	b .L_loop_next
.L_loop_read_error_to_host:
	bl fn_801B1088
	b .L_loop_next
.L_loop_have_packet:
	lwz r3, SN_RX_PENDING(r31)
	lwz r4, SN_RX_LENGTH(r31)
	subf r3, r4, r3
	stw r3, SN_RX_PENDING(r31)              # what is left of the reported bytes; not used again
	lbz r3, SN_PKT(r31)                     # the command number
	cmplwi r3, SN_CMD_COUNT
	blt .L_loop_dispatch
	lis r3, lbl_8024AE25@h                  # "*** BAD COMMAND ***\n"
	ori r3, r3, lbl_8024AE25@l
	lwz r4, SN_TEXT_TO_HOST(r31)
	cmpwi r4, 0
	bne .L_loop_bad_command_to_host
	bl OSReport
	b .L_loop_next
.L_loop_bad_command_to_host:
	bl fn_801B1088
	b .L_loop_next
.L_loop_dispatch:
	lis r4, lbl_8024AD2C@h                  # set to 1 before every command; command 0x10
	ori r4, r4, lbl_8024AD2C@l              # (fn_801B0D20) clears it. No reader was found.
	li r5, 1
	stw r5, 0x0(r4)
	slwi r3, r3, 2
	lis r4, lbl_8024ADA0@h
	ori r4, r4, lbl_8024ADA0@l
	lwzx r5, r3, r4
	mtlr r5
	blrl
.L_loop_next:
	lwz r5, SN_RESUME(r31)
	cmpwi r5, 0
	beq fn_801B0780
	b fn_801B0ED4
.endfn fn_801B0780

# -------------------------------------------------------------------------------------------------
# fn_801B086C: common error exit of the command handlers.
#
# Not called: a handler branches here (bne fn_801B086C) when the driver's write function
# returned something other than 0.
# In:   r30 = the handler's return address, r31 = state block
# Uses: r3, r4 and whatever OSReport or fn_801B1088 changes.
#
# Reports "Comms Error\n" (through OSReport or, when SN_TEXT_TO_HOST is set, to the host) and
# returns to the handler's caller, the command loop.
.fn fn_801B086C, global
	lis r3, lbl_8024AE82@h                  # "Comms Error\n"
	ori r3, r3, lbl_8024AE82@l
	lwz r4, SN_TEXT_TO_HOST(r31)
	cmpwi r4, 0
	bne .L_comms_error_to_host
	bl OSReport
	b .L_comms_error_return
.L_comms_error_to_host:
	bl fn_801B1088
.L_comms_error_return:
	mtlr r30
	blr
.endfn fn_801B086C

# -------------------------------------------------------------------------------------------------
# fn_801B0894: the handler of commands that do nothing.
#
# Fills the unused entries of the command table lbl_8024ADA0 (commands 0x00, 0x07, 0x09, 0x0A
# and 0x0D) and of the table lbl_8024AEBC that the receive loop of fn_801B23B0 uses.
.fn fn_801B0894, global
	blr
.endfn fn_801B0894
