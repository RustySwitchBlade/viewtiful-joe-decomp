.include "macros.inc"

# The program's entry point, first of the three pieces of the startup code in .init (0x80003100..0x800032B4).
# The other two are src/dolphin/os/__check_pad3.c and src/libsn/crt0_registers.s.
#
# This does the job of the Dolphin SDK's __start.c, in a version that starts SN Systems' debugger stub
# (docs/sn_debugger_stub.md) in place of MetroTRK. Like the stub it is written in assembly.
#
# r1, r2, r13 and the bounds of the two cleared ranges are plain numbers here. The original sets them with
# lis/ori, a pair the project's tools can't express for these linker symbols (config.yml, block_relocations).

.set STACK_ADDR,     0x80349DA0  # _stack_addr
.set SDA2_BASE,      0x8034F660  # _SDA2_BASE_, as the original loads it
.set SDA_BASE,       0x8033F660  # _SDA_BASE_
.set BSS_START,      0x80257CA0
.set BSS_END,        0x80337648
.set SBSS_START,     0x80338100
.set SBSS_END,       0x80338710

.set LOW_MEMORY,     0x8000      # upper half of the address of the system's low memory
.set ARENA_HI,       0x0034      # top of the free memory
.set EXCEPTION_MASK, 0x0044
.set BI2_ADDRESS,    0x00F4      # address of the disc header's second block (BI2), or 0
.set DVD_DEVICE,     0x30E6      # device code; bit 15 says that it is valid

.set BI2_DEBUG_FLAG, 0x0C
.set BI2_ARGUMENTS,  0x08        # offset of the program's arguments from the start of BI2, or 0

.section .init, "ax"
.balign 4

# __start
# Uses: r29 = 1 when fn_801B051C was called to start the debugger stub (its result is not tested),
#       r30 = argc, r31 = argv.
.fn __start, global
	lis r1, STACK_ADDR >> 16
	ori r1, r1, STACK_ADDR & 0xffff
	lis r2, SDA2_BASE >> 16
	ori r2, r2, SDA2_BASE & 0xffff
	lis r13, SDA_BASE >> 16
	ori r13, r13, SDA_BASE & 0xffff
	bl fn_800032F4                  # clear the graphics quantization registers
	bl fn_80003328                  # clear the floating-point registers
	bl fn_8000345C                  # paired singles, FPU and caches
	# the end of the stack's chain of frames
	li r0, -1
	stwu r1, -8(r1)
	stw r0, 4(r1)
	stw r0, 0(r1)
	# clear .bss
	lis r3, BSS_START >> 16
	ori r3, r3, BSS_START & 0xffff
	li r4, 0
	lis r5, BSS_END >> 16
	ori r5, r5, BSS_END & 0xffff
	subf r5, r3, r5
	bl memset
	# clear .sbss
	lis r3, SBSS_START >> 16
	ori r3, r3, SBSS_START & 0xffff
	li r4, 0
	lis r5, SBSS_END >> 16
	ori r5, r5, SBSS_END & 0xffff
	subf r5, r3, r5
	bl memset
	li r4, 0
	lis r5, LOW_MEMORY
	stw r4, EXCEPTION_MASK(r5)
	# start the debugger stub when BI2 is there and its debug flag is 2 or more; r3 = the flag
	li r29, 0
	lis r6, LOW_MEMORY
	ori r6, r6, BI2_ADDRESS
	lwz r6, 0(r6)
	cmpwi r6, 0
	beq .L_no_stub
	lwz r3, BI2_DEBUG_FLAG(r6)
	cmplwi r3, 2
	blt .L_no_stub
	bl fn_801B051C
	li r29, 1
.L_no_stub:
	bl fn_80003248                  # argc and argv
	mr r30, r3
	mr r31, r4
	bl DBInit
	bl OSInit
	# the pad check runs when the device code is not valid, or is 1
	lis r4, LOW_MEMORY
	lhz r3, DVD_DEVICE(r4)
	andi. r4, r3, 0x8000
	beq .L_check_pad
	andi. r3, r3, 0x7fff
	cmplwi r3, 1
	bne .L_pad_done
.L_check_pad:
	bl fn_800032B4
.L_pad_done:
	bl fn_80003458
	bl __init_user                  # the C++ constructors
	cmpwi r29, 0
	beq .L_run_main
	# with the stub: print libsn's version and "Waiting for SN Debugger..."
	lis r3, (lbl_8024AC54+0x8C)@h
	ori r3, r3, (lbl_8024AC54+0x8C)@l
	lis r4, (lbl_8024AC54+0xB0)@h
	ori r4, r4, (lbl_8024AC54+0xB0)@l
	lwz r4, 0(r4)
	bl OSReport
	lis r3, (lbl_8024AC54+0x6C)@h
	ori r3, r3, (lbl_8024AC54+0x6C)@l
	bl OSReport
	# go on at .L_run_main through rfi, with interrupts off meanwhile and MSR bit 0x200 (branch trace) set after it,
	# so that the first branch there stops in the debugger
	mfmsr r5
	ori r4, r5, 0x8000
	xori r4, r4, 0x8000
	mtmsr r4
	sync
	ori r5, r5, 0x200
	mtsrr1 r5
	lis r4, (__start+0x138)@h       # .L_run_main
	ori r4, r4, (__start+0x138)@l
	mtsrr0 r4
	rfi
.L_run_main:
	mr r3, r30
	mr r4, r31
	bl main
	b exit
.endfn __start

# fn_80003248: finds the program's arguments in BI2.
# Out: r3 = argc, r4 = argv; both 0 when there is no BI2 or it has no arguments.
# The block holds argc and then argc offsets from the start of BI2, which are turned into addresses in place.
# When there are arguments, the top of the free memory is set to argv rounded down to 32 bytes.
.fn fn_80003248, global
	lis r6, LOW_MEMORY
	ori r6, r6, BI2_ADDRESS
	lwz r5, 0(r6)
	cmpwi r5, 0
	bne .L_have_bi2
.L_no_arguments:
	li r3, 0
	li r4, 0
	blr
.L_have_bi2:
	lwz r6, BI2_ARGUMENTS(r5)
	cmpwi r6, 0
	beq .L_no_arguments
	add r6, r5, r6
	lwz r3, 0(r6)
	cmpwi r3, 0
	beq .L_no_arguments
	addi r4, r6, 4
	mtctr r3
.L_next_argument:
	addi r6, r6, 4
	lwz r7, 0(r6)
	add r7, r7, r5
	stw r7, 0(r6)
	bdnz .L_next_argument
	lis r5, LOW_MEMORY
	ori r5, r5, ARENA_HI
	clrrwi r7, r4, 5
	stw r7, 0(r5)
	blr
.endfn fn_80003248
