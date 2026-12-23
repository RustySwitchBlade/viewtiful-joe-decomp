.include "macros.inc"
.include "sn_stub.inc"

# =================================================================================================
# SN Systems debugger stub, part 6 of 6: 0x801B2700..0x801B3124
# The stub's own comms driver: the link to the host through EXI channel 2.
#
#   fn_801B2700 .. fn_801B2C7C   the seven entries of the driver table lbl_8024AD68, in table
#                                order: init, init interrupts, peek, read, write, open, close.
#                                fn_801B051C copies that table to SN_COMM_TABLE in
#                                SN_MODE_OWN, and the stub calls its driver through the copy.
#                                The entries take the same arguments as the SDK's DBInitComm,
#                                DBInitInterrupts, DBQueryData, DBRead, DBWrite, DBOpen and
#                                DBClose (src/OdemuExi2/DebuggerDriver.c), which are the
#                                table of SN_MODE_DB. They build their frames as CodeWarrior
#                                does (return address stored before the stwu).
#   fn_801B2C80                  the interrupt handler that fn_801B2854 installs
#   fn_801B2CD4 .. fn_801B2DEC   small helpers: chip select, wait, transfers of one byte or
#                                word. Only this file calls them.
#   fn_801B2E1C .. fn_801B3080   single steps of the read and write entries, for libsn's C
#                                code, which lets an interrupt drive the DMA
#
# None of these routines uses r31 as the address of the state block. Where r31 appears it is an
# ordinary saved register, and the routines that use it save and restore it.
#
# This part was apparently a source file of its own: its variables (lbl_8024AFC0, lbl_8024AFC4
# and lbl_8024AFC8 in .data, lbl_80316AE0 in .bss) lie between the stub's and libsn's, and no
# code outside this file refers to them.
#
# The protocol, as far as this code shows it:
#   Before every step comes the same exchange, called the "ready handshake" below: with the
#   device selected, read single bytes for as long as they are 0x00; then deselect, reselect
#   and read a byte, for as long as that is 0xFF; then deselect and reselect once more.
#   Apparently 0x00 is "no answer yet" and 0xFF is "busy".
#   A transaction opens with a command byte:
#     SN_LINK_CMD_HELLO, then the bytes 0, 4, 0x80, 0
#                             the device answers two words: SN_LINK_MAGIC ("SNDL") and a
#                             count n. 1 << n is the block size of the DMA reads.
#     SN_LINK_CMD_PEEK        the device answers one word, which the callers take as the
#                             number of bytes waiting (0: nothing).
#     SN_LINK_CMD_READ        the data follows.
#     SN_LINK_CMD_WRITE, then the length's high byte and low byte
#                             the data follows, SN_LINK_WRITE_BLOCK bytes to a block.
#   Data moves in blocks by DMA, each block after its own handshake. What is left after the
#   last whole block goes after one more handshake: by DMA as far as it fills whole 32 bytes,
#   then word by word, then byte by byte. A transaction closes with an empty loop of
#   SN_LINK_END_DELAY rounds and a deselect. No wait has a time limit.
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# fn_801B2700: driver entry 0, init.
#
# In:   r3 = where to store a pointer (fn_801B051C passes the address of SN_COMM_INPUT_PTR)
#       r4 = routine for fn_801B2C80 to call, or 0 (fn_801B051C passes fn_801B03C8)
# Out:  nothing.
# Uses: the registers a call may change (r5 and r6 are used here too).
# C convention: makes a frame, saves and restores r30 and r31.
#
# Takes the place of the SDK's DBInitComm and follows its instructions for the first part (the
# `addi rX, rY, 0` moves are the ones in the compiled DBInitComm).
# With interrupts off it points lbl_8024AFC4 at the flag byte lbl_8024AFC8, stores the address
# of lbl_8024AFC4 through r3 (DBInitComm stores the address of its flag there, one level less),
# keeps r4 in lbl_8024AFC0, masks the EXI2 interrupts and clears SN_EXI2_CSR.
# Then it repeats SN_LINK_CMD_HELLO until the answer starts with SN_LINK_MAGIC, and fills
# lbl_80316AE0 (the SN_RDBLK_ words) from the count that follows it. There is no time limit.
.fn fn_801B2700, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	stw r30, 0xc(r1)
	addi r31, r4, 0x0                       # r31 = the callback
	addi r30, r3, 0x0                       # r30 = where the pointer goes
	bl OSDisableInterrupts
	lis r0, lbl_8024AFC8@h
	ori r0, r0, lbl_8024AFC8@l
	lis r4, lbl_8024AFC4@h
	ori r4, r4, lbl_8024AFC4@l
	stw r0, 0x0(r4)                         # lbl_8024AFC4 = &lbl_8024AFC8
	stw r4, 0x0(r30)                        # *argument = &lbl_8024AFC4
	addi r30, r3, 0x0                       # r30 = what OSDisableInterrupts returned
	lis r3, lbl_8024AFC0@h
	ori r3, r3, lbl_8024AFC0@l
	stw r31, 0x0(r3)                        # lbl_8024AFC0 = the callback
	lis r3, SN_OS_MASK_EXI2@h
	ori r3, r3, SN_OS_MASK_EXI2@l
	bl __OSMaskInterrupts
	li r0, 0x0
	lis r3, SN_HW_BASE@h
	stw r0, SN_EXI2_CSR@l(r3)               # nothing selected, no interrupts
.L_init_hello:
	bl fn_801B2CD4                          # select
.L_init_cmd_while_00:                           # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_init_cmd_while_00
.L_init_cmd_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_init_cmd_while_ff
	bl fn_801B2D00
	li r3, SN_LINK_CMD_HELLO                # the command and four more bytes: 0, 4, 0x80, 0
	bl fn_801B2D7C
	li r3, 0x0
	bl fn_801B2D7C
	li r3, 0x4
	bl fn_801B2D7C
	li r3, 0x80
	bl fn_801B2D7C
	li r3, 0x0
	bl fn_801B2D7C
	bl fn_801B2D00
.L_init_answer_while_00:                        # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_init_answer_while_00
.L_init_answer_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_init_answer_while_ff
	bl fn_801B2D00
	bl fn_801B2DB0
	mr r5, r3                               # r5 = first word of the answer
	bl fn_801B2DB0
	mr r6, r3                               # r6 = second word: the count n
	li r3, SN_LINK_END_DELAY
	mtctr r3
.L_init_end_delay:
	bdnz .L_init_end_delay
	bl fn_801B2CEC                          # deselect
	lis r4, SN_LINK_MAGIC@h
	ori r4, r4, SN_LINK_MAGIC@l
	subf r5, r4, r5
	cmpwi r5, 0x0
	bne .L_init_hello                       # not "SNDL": say hello again, for ever if need be
	lis r3, lbl_80316AE0@h
	ori r3, r3, lbl_80316AE0@l
	stw r6, SN_RDBLK_SHIFT(r3)
	li r5, 0x1
	slw r5, r5, r6
	stw r5, SN_RDBLK_SIZE(r3)               # 1 << n
	li r5, -0x1
	subfic r4, r6, 0x20
	srw r5, r5, r4                          # 0xFFFFFFFF >> (32 - n) = (1 << n) - 1
	clrrwi r4, r5, 2
	stw r5, SN_RDBLK_MASK(r3)
	stw r4, SN_RDBLK_WORDMASK(r3)           # the same without its two low bits
	mr r3, r30
	bl OSRestoreInterrupts
	lwz r31, 0x8(r1)
	lwz r30, 0xc(r1)
	lwz r0, 0x14(r1)
	addi r1, r1, 0x10
	mtlr r0
	blr
.endfn fn_801B2700

# -------------------------------------------------------------------------------------------------
# fn_801B2854: driver entry 1, init interrupts.
#
# In:   nothing.
# Out:  nothing.
# Uses: the registers a call may change.
# C convention: makes a frame.
#
# EnableMetroTRKInterrupts calls it through SN_COMM_INIT_INT. The SDK's DBInitInterrupts makes
# the same four calls with the same arguments: masks the EXI2 interrupts and the PI debug
# interrupt, installs a handler (here fn_801B2C80) for interrupt SN_OS_INTR_PI_DEBUG and
# unmasks that interrupt again.
.fn fn_801B2854, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r3, SN_OS_MASK_EXI2@h
	ori r3, r3, SN_OS_MASK_EXI2@l
	bl __OSMaskInterrupts
	li r3, SN_OS_MASK_PI_DEBUG
	bl __OSMaskInterrupts
	lis r4, fn_801B2C80@h
	ori r4, r4, fn_801B2C80@l
	li r3, SN_OS_INTR_PI_DEBUG
	bl __OSSetInterruptHandler
	li r3, SN_OS_MASK_PI_DEBUG
	bl __OSUnmaskInterrupts
	lwz r0, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r0
	blr
.endfn fn_801B2854

# -------------------------------------------------------------------------------------------------
# fn_801B289C: driver entry 2, peek (DBQueryData in the SDK's table).
#
# In:   nothing.
# Out:  r3 = the word the device answers to SN_LINK_CMD_PEEK.
# Uses: r0, r4, r5, CTR and cr0.
# C convention: makes a frame.
#
# The stub calls it through SN_COMM_PEEK (fn_801B03C8, fn_801B0780, fn_801B189C, fn_801B23B0);
# libsn's fn_801B349C, fn_801B36C0 and fn_801B3768 call it by name. All take 0 as "nothing
# there". fn_801B0780, fn_801B23B0, fn_801B36C0 and fn_801B3768 repeat the call while the
# answer is 0 and then pass the answer to the read entry as a length (the first two limit it
# to SN_PKT_MAX), so it is apparently the number of bytes the host has waiting.
.fn fn_801B289C, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	bl fn_801B2CD4                          # select
.L_peek_cmd_while_00:                           # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_peek_cmd_while_00
.L_peek_cmd_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_peek_cmd_while_ff
	bl fn_801B2D00
	li r3, SN_LINK_CMD_PEEK
	bl fn_801B2D7C
	bl fn_801B2D00
.L_peek_answer_while_00:                        # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_peek_answer_while_00
.L_peek_answer_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_peek_answer_while_ff
	bl fn_801B2D00
	bl fn_801B2DB0
	mr r5, r3                               # the answer; r5 outlives the deselect
	li r3, SN_LINK_END_DELAY
	mtctr r3
.L_peek_end_delay:
	bdnz .L_peek_end_delay
	bl fn_801B2CEC                          # deselect
	mr r3, r5
	lwz r0, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r0
	blr
.endfn fn_801B289C

# -------------------------------------------------------------------------------------------------
# fn_801B2924: driver entry 3, read (DBRead in the SDK's table).
#
# In:   r3 = buffer, r4 = number of bytes
# Out:  r3 = 0, always.
# Uses: r0, r4, r5, CTR and cr0.
# C convention: makes a frame, saves and restores r28-r31 (r30 = where the next data goes,
# r31 = number of bytes, r28 and r29 = counters).
#
# The stub calls it through SN_COMM_READ (fn_801B0780 and fn_801B23B0 read a packet into SN_PKT
# with it); libsn's fn_801B36C0 and fn_801B3768 call it by name.
# Invalidates the buffer in the data cache, sends SN_LINK_CMD_READ and takes the data in three
# parts: whole blocks of SN_RDBLK_SIZE bytes by DMA, each after its own ready handshake; then,
# after one more handshake, what is left: by DMA as far as it fills whole 32 bytes, then
# (bytes & 0x1c) bytes word by word, then the last (bytes & 3) bytes one by one.
# Nothing here checks that the buffer suits a DMA transfer.
.fn fn_801B2924, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x18(r1)
	stw r31, 0x8(r1)
	stw r30, 0xc(r1)
	stw r29, 0x10(r1)
	stw r28, 0x14(r1)
	mr r31, r4
	mr r30, r3
	bl DCInvalidateRange                    # r3 and r4 are still the arguments
	bl fn_801B2CD4                          # select
.L_rd_cmd_while_00:                             # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_rd_cmd_while_00
.L_rd_cmd_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_rd_cmd_while_ff
	bl fn_801B2D00
	li r3, SN_LINK_CMD_READ
	bl fn_801B2D7C
	lis r3, lbl_80316AE0@h
	ori r3, r3, lbl_80316AE0@l
	lwz r4, SN_RDBLK_SHIFT(r3)
	srw r28, r31, r4                        # r28 = number of whole blocks
	cmpwi r28, 0x0
	bne .L_rd_block
	lwz r4, SN_RDBLK_MASK(r3)
	and. r28, r31, r4                       # no whole block: is there anything at all?
	beq .L_rd_end
	b .L_rd_rest
.L_rd_block:
	bl fn_801B2D00
.L_rd_block_while_00:                           # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_rd_block_while_00
.L_rd_block_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_rd_block_while_ff
	bl fn_801B2D00
	lis r5, lbl_80316AE0@h
	ori r5, r5, lbl_80316AE0@l
	lwz r5, SN_RDBLK_SIZE(r5)
	lis r29, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r29)
	stw r5, SN_EXI2_LENGTH@l(r29)
	li r3, SN_EXI_CR_DMA_READ
	stw r3, SN_EXI2_CR@l(r29)
	bl fn_801B2D28                          # wait for the block
	add r30, r30, r5
	subi r28, r28, 0x1
	cmpwi r28, 0x0
	bne .L_rd_block
	lis r5, lbl_80316AE0@h
	ori r5, r5, lbl_80316AE0@l
	lwz r5, SN_RDBLK_MASK(r5)
	and. r28, r31, r5                       # anything less than a block left?
	beq .L_rd_end
.L_rd_rest:
	bl fn_801B2D00
.L_rd_rest_while_00:                            # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_rd_rest_while_00
.L_rd_rest_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_rd_rest_while_ff
	bl fn_801B2D00
	lis r5, lbl_80316AE0@h
	ori r5, r5, lbl_80316AE0@l
	lwz r5, SN_RDBLK_WORDMASK(r5)
	and r29, r31, r5
	andi. r29, r29, 0xffe0                  # r29 = the rest as a multiple of 32, below 0x10000
	beq .L_rd_rest_words
	lis r28, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r28)
	stw r29, SN_EXI2_LENGTH@l(r28)
	li r3, SN_EXI_CR_DMA_READ
	stw r3, SN_EXI2_CR@l(r28)
	add r30, r30, r29
	andi. r29, r29, 0x1f                    # always 0 here; the result is not used
	bl fn_801B2D28                          # wait for the DMA
.L_rd_rest_words:
	andi. r28, r31, 0x1c                    # r28 = bytes to take as whole words
	beq .L_rd_rest_bytes
	li r29, 0x0
.L_rd_word_loop:
	bl fn_801B2DB0
	stwx r3, r30, r29
	addi r29, r29, 0x4
	cmpw r29, r28
	blt .L_rd_word_loop
	add r30, r30, r29
.L_rd_rest_bytes:
	andi. r28, r31, 0x3                     # r28 = single bytes after that
	beq .L_rd_end
	li r29, 0x0
.L_rd_byte_loop:
	bl fn_801B2D3C
	stbx r3, r30, r29
	addi r29, r29, 0x1
	cmpw r29, r28
	blt .L_rd_byte_loop
.L_rd_end:
	li r3, SN_LINK_END_DELAY
	mtctr r3
.L_rd_end_delay:
	bdnz .L_rd_end_delay
	bl fn_801B2CEC                          # deselect
	li r3, 0x0
	lwz r31, 0x8(r1)
	lwz r30, 0xc(r1)
	lwz r29, 0x10(r1)
	lwz r28, 0x14(r1)
	lwz r0, 0x1c(r1)
	addi r1, r1, 0x18
	mtlr r0
	blr
.endfn fn_801B2924

# -------------------------------------------------------------------------------------------------
# fn_801B2AE0: driver entry 4, write (DBWrite in the SDK's table).
#
# In:   r3 = buffer, r4 = number of bytes (only its low 16 bits are sent ahead as the length)
# Out:  r3 = 0, always.
# Uses: r0, r4, r5, CTR and cr0.
# C convention: makes a frame, saves and restores r28-r31 (r30 = where the next data comes
# from, r31 = number of bytes, r28 and r29 = counters).
#
# The stub calls it through SN_COMM_WRITE for every reply and every packet of its own; libsn's
# fn_801B36C0 and fn_801B3768 call it by name.
# Flushes the buffer from the data cache, sends SN_LINK_CMD_WRITE with the length and then the
# data in the same three parts as fn_801B2924, except that a block is always
# SN_LINK_WRITE_BLOCK bytes.
.fn fn_801B2AE0, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x18(r1)
	stw r31, 0x8(r1)
	stw r30, 0xc(r1)
	stw r29, 0x10(r1)
	stw r28, 0x14(r1)
	mr r31, r4
	mr r30, r3
	bl DCFlushRange                         # r3 and r4 are still the arguments
	bl fn_801B2CD4                          # select
.L_wr_cmd_while_00:                             # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_wr_cmd_while_00
.L_wr_cmd_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_wr_cmd_while_ff
	bl fn_801B2D00
	li r3, SN_LINK_CMD_WRITE
	bl fn_801B2D7C
	srwi r3, r31, 8                         # the length, high byte first
	bl fn_801B2D7C
	mr r3, r31                              # fn_801B2D7C sends the low 8 bits only
	bl fn_801B2D7C
	srwi r28, r31, SN_LINK_WRITE_SHIFT      # r28 = number of whole blocks
	cmpwi r28, 0x0
	bne .L_wr_block
	andi. r28, r31, SN_LINK_WRITE_BLOCK-1   # no whole block: is there anything at all?
	beq .L_wr_end
	b .L_wr_rest
.L_wr_block:
	bl fn_801B2D00
.L_wr_block_while_00:                           # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_wr_block_while_00
.L_wr_block_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_wr_block_while_ff
	bl fn_801B2D00
	lis r29, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r29)
	li r5, SN_LINK_WRITE_BLOCK
	stw r5, SN_EXI2_LENGTH@l(r29)
	li r3, SN_EXI_CR_DMA_WRITE
	stw r3, SN_EXI2_CR@l(r29)
	bl fn_801B2D28                          # wait for the block
	add r30, r30, r5
	subi r28, r28, 0x1
	cmpwi r28, 0x0
	bne .L_wr_block
	andi. r28, r31, SN_LINK_WRITE_BLOCK-1   # anything less than a block left?
	beq .L_wr_end
.L_wr_rest:
	bl fn_801B2D00
.L_wr_rest_while_00:                            # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_wr_rest_while_00
.L_wr_rest_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_wr_rest_while_ff
	bl fn_801B2D00
	andi. r29, r31, 0x1e0                   # r29 = the rest, down to a multiple of 32
	beq .L_wr_rest_words
	lis r28, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r28)
	stw r29, SN_EXI2_LENGTH@l(r28)
	li r3, SN_EXI_CR_DMA_WRITE
	stw r3, SN_EXI2_CR@l(r28)
	add r30, r30, r29
	andi. r29, r29, 0x1f                    # always 0 here; the result is not used
	bl fn_801B2D28                          # wait for the DMA
.L_wr_rest_words:
	andi. r28, r31, 0x1c                    # r28 = bytes to send as whole words
	beq .L_wr_rest_bytes
	li r29, 0x0
.L_wr_word_loop:
	lwzx r3, r30, r29
	bl fn_801B2DEC
	addi r29, r29, 0x4
	cmpw r29, r28
	blt .L_wr_word_loop
	add r30, r30, r29
.L_wr_rest_bytes:
	andi. r28, r31, 0x3                     # r28 = single bytes after that
	beq .L_wr_end
	li r29, 0x0
.L_wr_byte_loop:
	lbzx r3, r30, r29
	bl fn_801B2D7C
	addi r29, r29, 0x1
	cmpw r29, r28
	blt .L_wr_byte_loop
.L_wr_end:
	li r3, SN_LINK_END_DELAY
	mtctr r3
.L_wr_end_delay:
	bdnz .L_wr_end_delay
	bl fn_801B2CEC                          # deselect
	li r3, 0x0
	lwz r31, 0x8(r1)
	lwz r30, 0xc(r1)
	lwz r29, 0x10(r1)
	lwz r28, 0x14(r1)
	lwz r0, 0x1c(r1)
	addi r1, r1, 0x18
	mtlr r0
	blr
.endfn fn_801B2AE0

# -------------------------------------------------------------------------------------------------
# fn_801B2C78: driver entry 5, open (DBOpen in the SDK's table, which is empty too).
#
# fn_801B051C calls it through SN_COMM_OPEN right after the init entry. Does nothing.
.fn fn_801B2C78, global
	blr
.endfn fn_801B2C78

# -------------------------------------------------------------------------------------------------
# fn_801B2C7C: driver entry 6, close (DBClose in the SDK's table, which is empty too).
#
# Does nothing, and nothing calls it: the stub never uses SN_COMM_CLOSE.
.fn fn_801B2C7C, global
	blr
.endfn fn_801B2C7C

# -------------------------------------------------------------------------------------------------
# fn_801B2C80: the handler fn_801B2854 installs for interrupt SN_OS_INTR_PI_DEBUG.
#
# In:   r3, r4 = what the OS passes a handler (the interrupt number and the context)
# Out:  nothing.
# Uses: r0, r5 and whatever the callback changes.
# C convention: makes a frame.
#
# It does what DBGHandler and MWCallback do together in the SDK's driver. Writes
# SN_PI_INT_DEBUG to SN_PI_INTSR, as DBGHandler does, apparently to acknowledge the interrupt.
# If fn_801B2700 was given a callback, sets the flag byte lbl_8024AFC8 to 1 and calls it with
# r3 and r4 untouched. No other code in the game refers to the flag byte, so nothing reads or
# clears it.
.fn fn_801B2C80, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	li r0, SN_PI_INT_DEBUG
	lis r5, SN_PI_INTSR@h
	stw r0, SN_PI_INTSR@l(r5)
	lis r5, lbl_8024AFC0@h
	ori r5, r5, lbl_8024AFC0@l
	lwz r5, 0x0(r5)
	cmpwi r5, 0x0
	beq .L_dbgint_done                      # no callback
	mtlr r5
	lis r5, lbl_8024AFC8@h
	ori r5, r5, lbl_8024AFC8@l
	li r0, 0x1
	stb r0, 0x0(r5)
	blrl
.L_dbgint_done:
	lwz r0, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r0
	blr
.endfn fn_801B2C80

# The helpers. All are called with `bl` from the routines of this file and leave r0 and r6-r31
# alone; only fn_801B2D00 changes r5. The callers count on that: they keep values in r5 and r6
# across these calls. The four helpers that make a call themselves hold their return address in
# r4, not r0, and store it in the caller's frame the way compiled code does.

# -------------------------------------------------------------------------------------------------
# fn_801B2CD4: select the device.
#
# Out:  r3 = the new value of SN_EXI2_CSR, r4 = SN_HW_BASE.
# Uses: cr0.
.fn fn_801B2CD4, global
	lis r4, SN_HW_BASE@h
	lwz r3, SN_EXI2_CSR@l(r4)
	andi. r3, r3, SN_EXI_CSR_KEEP
	ori r3, r3, SN_EXI_CSR_SELECT
	stw r3, SN_EXI2_CSR@l(r4)
	blr
.endfn fn_801B2CD4

# -------------------------------------------------------------------------------------------------
# fn_801B2CEC: deselect the device.
#
# Out:  r3 = the new value of SN_EXI2_CSR, r4 = SN_HW_BASE.
# Uses: cr0.
.fn fn_801B2CEC, global
	lis r4, SN_HW_BASE@h
	lwz r3, SN_EXI2_CSR@l(r4)
	andi. r3, r3, SN_EXI_CSR_KEEP
	stw r3, SN_EXI2_CSR@l(r4)
	blr
.endfn fn_801B2CEC

# -------------------------------------------------------------------------------------------------
# fn_801B2D00: deselect the device, let an empty loop go round SN_LINK_RESELECT_DELAY times,
# select it again.
#
# Out:  r3 = SN_LINK_RESELECT_DELAY, r4 = SN_HW_BASE, r5 = the new value of SN_EXI2_CSR,
#       CTR = 0.
# Uses: cr0.
.fn fn_801B2D00, global
	lis r4, SN_HW_BASE@h
	lwz r5, SN_EXI2_CSR@l(r4)
	andi. r5, r5, SN_EXI_CSR_KEEP
	stw r5, SN_EXI2_CSR@l(r4)
	li r3, SN_LINK_RESELECT_DELAY
	mtctr r3
.L_reselect_delay:
	bdnz .L_reselect_delay
	ori r5, r5, SN_EXI_CSR_SELECT
	stw r5, SN_EXI2_CSR@l(r4)
	blr
.endfn fn_801B2D00

# -------------------------------------------------------------------------------------------------
# fn_801B2D28: wait until the transfer that was started is done (bit 0 of SN_EXI2_CR reads 0).
#
# Out:  r3 = 0, r4 = SN_HW_BASE.
# Uses: cr0.
#
# There is no time limit.
.fn fn_801B2D28, global
	lis r4, SN_HW_BASE@h
.L_wait_transfer:
	lwz r3, SN_EXI2_CR@l(r4)
	clrlwi. r3, r3, 31                      # keep bit 0
	bne .L_wait_transfer
	blr
.endfn fn_801B2D28

# -------------------------------------------------------------------------------------------------
# fn_801B2D3C: read one byte from the device.
#
# Out:  r3 = the byte (0..0xFF).
# Uses: r4, cr0.
.fn fn_801B2D3C, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r4, SN_HW_BASE@h
	li r3, 0x0
	stw r3, SN_EXI2_DATA@l(r4)
	li r3, SN_EXI_CR_READ_BYTE
	stw r3, SN_EXI2_CR@l(r4)
	bl fn_801B2D28
	lis r4, SN_HW_BASE@h
	lwz r3, SN_EXI2_DATA@l(r4)
	srwi r3, r3, 24                         # the byte arrives in the top 8 bits
	lwz r4, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r4
	blr
.endfn fn_801B2D3C

# -------------------------------------------------------------------------------------------------
# fn_801B2D7C: write one byte to the device.
#
# In:   r3 = the byte; only its low 8 bits are sent.
# Out:  r3 = 0.
# Uses: r4, cr0.
.fn fn_801B2D7C, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	slwi r3, r3, 24
	lis r4, SN_HW_BASE@h
	stw r3, SN_EXI2_DATA@l(r4)
	li r3, SN_EXI_CR_WRITE_BYTE
	stw r3, SN_EXI2_CR@l(r4)
	bl fn_801B2D28
	lwz r4, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r4
	blr
.endfn fn_801B2D7C

# -------------------------------------------------------------------------------------------------
# fn_801B2DB0: read one word (4 bytes, first byte highest) from the device.
#
# Out:  r3 = the word.
# Uses: r4, cr0.
.fn fn_801B2DB0, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r4, SN_HW_BASE@h
	li r3, 0x0
	stw r3, SN_EXI2_DATA@l(r4)
	li r3, SN_EXI_CR_READ_WORD
	stw r3, SN_EXI2_CR@l(r4)
	bl fn_801B2D28
	lis r4, SN_HW_BASE@h
	lwz r3, SN_EXI2_DATA@l(r4)
	lwz r4, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r4
	blr
.endfn fn_801B2DB0

# -------------------------------------------------------------------------------------------------
# fn_801B2DEC: write one word to the device.
#
# In:   r3 = the word.
# Out:  r3 = 0.
# Uses: r4, cr0.
#
# It pops its frame before it fetches the return address; the three routines above do it the
# other way round.
.fn fn_801B2DEC, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r4, SN_HW_BASE@h
	stw r3, SN_EXI2_DATA@l(r4)
	li r3, SN_EXI_CR_WRITE_WORD
	stw r3, SN_EXI2_CR@l(r4)
	bl fn_801B2D28
	addi r1, r1, 0x8
	lwz r4, 0x4(r1)
	mtlr r4
	blr
.endfn fn_801B2DEC

# The routines from here to the end are the steps of fn_801B2924 and fn_801B2AE0 one at a time,
# for libsn's C code. They build their frames the other way (stwu first, the return address
# above the frame, r28-r31 saved with stmw whether used or not) and leave the device selected
# between steps, except fn_801B3080, which ends the transaction.

# -------------------------------------------------------------------------------------------------
# fn_801B2E1C: open a read: select, ready handshake, SN_LINK_CMD_READ. The device stays
# selected.
#
# In:   nothing.
# Out:  nothing.
# Uses: r0, r3-r5, CTR and cr0.
#
# Called by libsn's fn_801B336C and fn_801B349C, each time just before one of the two routines
# below. It saves and restores r28-r31 without using them.
.fn fn_801B2E1C, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	bl fn_801B2CD4                          # select
.L_rdopen_while_00:                             # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_rdopen_while_00
.L_rdopen_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_rdopen_while_ff
	bl fn_801B2D00
	li r3, SN_LINK_CMD_READ
	bl fn_801B2D7C
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn fn_801B2E1C

# -------------------------------------------------------------------------------------------------
# fn_801B2E6C: start one DMA read and return without waiting for it.
#
# In:   r3 = address, r4 = number of bytes (the callers pass 0x400, 0x200 or what is left)
# Out:  nothing.
# Uses: r0, r3-r5, CTR and cr0.
#
# Sets SN_EXI_CSR_TCINT_ON in SN_EXI2_CSR, so that the end of the transfer raises the EXI2
# transfer-complete interrupt. Called by libsn's fn_801B336C for the first piece and by
# fn_801B3908 for the others; fn_801B3908 is the handler fn_801B3A44 installs for that
# interrupt (0x10, OS_INTR_EXI_2_TC).
.fn fn_801B2E6C, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl fn_801B2D00
.L_rdstart_while_00:                            # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_rdstart_while_00
.L_rdstart_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_rdstart_while_ff
	bl fn_801B2D00
	lis r29, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r29)
	stw r31, SN_EXI2_LENGTH@l(r29)
	li r3, SN_EXI_CR_DMA_READ
	stw r3, SN_EXI2_CR@l(r29)
	lwz r3, SN_EXI2_CSR@l(r29)
	ori r3, r3, SN_EXI_CSR_TCINT_ON
	stw r3, SN_EXI2_CSR@l(r29)
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn fn_801B2E6C

# -------------------------------------------------------------------------------------------------
# fn_801B2EDC: one DMA read, waited for.
#
# In:   r3 = address, r4 = number of bytes (the callers pass 0x400 or what is left)
# Out:  nothing.
# Uses: r0, r3-r5, CTR and cr0.
#
# The same as fn_801B2E6C up to the start of the transfer; then it waits instead of asking for
# the interrupt. Called by libsn's fn_801B349C and fn_801B353C.
.fn fn_801B2EDC, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl fn_801B2D00
.L_rdwait_while_00:                             # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_rdwait_while_00
.L_rdwait_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_rdwait_while_ff
	bl fn_801B2D00
	lis r29, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r29)
	stw r31, SN_EXI2_LENGTH@l(r29)
	li r3, SN_EXI_CR_DMA_READ
	stw r3, SN_EXI2_CR@l(r29)
	bl fn_801B2D28                          # wait for the DMA
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn fn_801B2EDC

# -------------------------------------------------------------------------------------------------
# fn_801B2F44: open a write: select, ready handshake, SN_LINK_CMD_WRITE and the length in two
# bytes, high byte first. The device stays selected.
#
# In:   r3 = number of bytes that will follow
# Out:  nothing.
# Uses: r0, r3-r5, CTR and cr0.
#
# Called by libsn's fn_801B3284 with 24, just before fn_801B3080.
.fn fn_801B2F44, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r3
	bl fn_801B2CD4                          # select
.L_wropen_while_00:                             # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_wropen_while_00
.L_wropen_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_wropen_while_ff
	bl fn_801B2D00
	li r3, SN_LINK_CMD_WRITE
	bl fn_801B2D7C
	srwi r3, r31, 8
	bl fn_801B2D7C
	mr r3, r31                              # fn_801B2D7C sends the low 8 bits only
	bl fn_801B2D7C
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn fn_801B2F44

# -------------------------------------------------------------------------------------------------
# fn_801B2FA8: start one DMA write and return without waiting for it; fn_801B2E6C with the
# direction turned round.
#
# In:   r3 = address, r4 = number of bytes
# Out:  nothing.
# Uses: r0, r3-r5, CTR and cr0.
#
# No call to it and no copy of its address was found in the game.
.fn fn_801B2FA8, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl fn_801B2D00
.L_wrstart_while_00:                            # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_wrstart_while_00
.L_wrstart_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_wrstart_while_ff
	bl fn_801B2D00
	lis r29, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r29)
	stw r31, SN_EXI2_LENGTH@l(r29)
	li r3, SN_EXI_CR_DMA_WRITE
	stw r3, SN_EXI2_CR@l(r29)
	lwz r3, SN_EXI2_CSR@l(r29)
	ori r3, r3, SN_EXI_CSR_TCINT_ON
	stw r3, SN_EXI2_CSR@l(r29)
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn fn_801B2FA8

# -------------------------------------------------------------------------------------------------
# fn_801B3018: one DMA write, waited for; fn_801B2EDC with the direction turned round.
#
# In:   r3 = address, r4 = number of bytes
# Out:  nothing.
# Uses: r0, r3-r5, CTR and cr0.
#
# No call to it and no copy of its address was found in the game.
.fn fn_801B3018, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl fn_801B2D00
.L_wrwait_while_00:                             # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_wrwait_while_00
.L_wrwait_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_wrwait_while_ff
	bl fn_801B2D00
	lis r29, SN_HW_BASE@h
	stw r30, SN_EXI2_MAR@l(r29)
	stw r31, SN_EXI2_LENGTH@l(r29)
	li r3, SN_EXI_CR_DMA_WRITE
	stw r3, SN_EXI2_CR@l(r29)
	bl fn_801B2D28                          # wait for the DMA
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn fn_801B3018

# -------------------------------------------------------------------------------------------------
# fn_801B3080: send the end of a write without DMA and close the transaction.
#
# In:   r3 = buffer, r4 = number of bytes
# Out:  nothing.
# Uses: r0, r3-r5, CTR and cr0.
#
# After a ready handshake: the words in (bytes & 0x1c), then the last (bytes & 3) bytes, then
# the empty loop and the deselect. Whatever the count holds above 31 is ignored.
# Called by libsn's fn_801B3284 with a record of 24 bytes, just after fn_801B2F44.
.fn fn_801B3080, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl fn_801B2D00
.L_wrlast_while_00:                             # ready handshake
	bl fn_801B2D3C
	cmpwi r3, 0x0
	beq .L_wrlast_while_00
.L_wrlast_while_ff:
	bl fn_801B2D00
	bl fn_801B2D3C
	cmpwi r3, 0xff
	beq .L_wrlast_while_ff
	bl fn_801B2D00
	andi. r28, r31, 0x1c                    # r28 = bytes to send as whole words
	beq .L_wrlast_bytes
	li r29, 0x0
.L_wrlast_word_loop:
	lwzx r3, r30, r29
	bl fn_801B2DEC
	addi r29, r29, 0x4
	cmpw r29, r28
	blt .L_wrlast_word_loop
	add r30, r30, r29
.L_wrlast_bytes:
	andi. r28, r31, 0x3                     # r28 = single bytes after that
	beq .L_wrlast_end
	li r29, 0x0
.L_wrlast_byte_loop:
	lbzx r3, r30, r29
	bl fn_801B2D7C
	addi r29, r29, 0x1
	cmpw r29, r28
	blt .L_wrlast_byte_loop
.L_wrlast_end:
	li r3, SN_LINK_END_DELAY
	mtctr r3
.L_wrlast_end_delay:
	bdnz .L_wrlast_end_delay
	bl fn_801B2CEC                          # deselect
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn fn_801B3080
