.include "macros.inc"
.include "sn_stub.inc"

# =================================================================================================
# SN Systems debugger stub, part 5 of 6: 0x801B23B0..0x801B2700
# The file-server calls.
#
#   fn_801B23B0   carries out one file-server call for the program
#   fn_801B25B0   arms the file-server entries (stores the service words into them)
#   fn_801B2674   what a file-server call does while the entries are not armed
#   fn_801B26A0   the file-server entries: twelve of 8 bytes each, up to 0x801B2700
#
# How a file-server call travels (each step is in the code named):
#   - The program calls an entry, for example `bl fn_801B26C8`. Unarmed, the entry is
#     `b fn_801B2674`: a message is printed and the call returns -1.
#   - fn_801B25B0 replaces the first word of entry n by the service word SN_SVC_FILE + n. That
#     is not a PowerPC instruction, so the call now raises a program exception.
#   - The exception handler fn_801B189C reads the word at the faulting address. For the calls
#     n = 0..6, and for 7..11 when SN_MODE is SN_MODE_OWN, it jumps to fn_801B23B0 with r3 = n
#     (the word's low four bits).
#   - fn_801B23B0 puts the result in the program's r3 in the register image, moves SN_SRR0 on
#     by 4 (to the entry's `blr`) and resumes the program through fn_801B0ED4.
#
# r31 holds the address of the state block (lbl_8030E2A0) in fn_801B23B0, which does not set
# it. The other routines do not use the state block.
#
# This part was apparently a source file of its own: it starts on a 16-byte boundary after
# eight bytes of padding, and its data (lbl_8024AEA0 to lbl_8024AF71: two tables, the request
# packet, a flag and three strings) is a block that only this code refers to.
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# fn_801B23B0: carry out one file-server call for the program.
#
# Jumped to by fn_801B189C when a program exception was raised by one of the service words
# SN_SVC_FILE + n that fn_801B25B0 stores into the entries at fn_801B26A0. Does not return: it
# leaves through fn_801B0ED4, which reloads the program's registers and resumes it.
# In:   r3  = call number 0..11 (the service word's low four bits)
#       r31 = state block; the program's r3-r6 in the register image are the call's arguments
# Out:  the program's r3 in the register image = result of the call
#       SN_SRR0 moved on by 4, past the service word
#       SN_SRR1 with SN_MSR_SE set if the host sent command 0x06 or 0x10 meanwhile
#
# Calls 0..6 are passed to the host. The request is the SN_FS_REQ_SIZE bytes at lbl_8024AF20,
# a packet with the header every packet has:
#     +0x00  byte    9, preset in the data: the packet's command number
#     +0x02  16 bits little-endian: SN_FS_REQ_DATA_SIZE, the length of the data
#     +0x08  byte    request code lbl_8024AEA0[call]; the table holds 1..7, so call + 1
#     +0x0c  word    the program's r3    \
#     +0x10  word    the program's r4     > stored as they are (big-endian)
#     +0x14  word    the program's r5    /
# Then packets from the host are read and dispatched, as in the command loop fn_801B0780, until
# one of them ends the call. The handlers are in lbl_8024AEBC, indexed by command number:
#     command 0x03   fn_801B0968, as in the command loop's table lbl_8024ADA0: write memory
#     command 0x04   fn_801B0A04, as in lbl_8024ADA0: read memory
#     command 0x06   .L_fs_cmd_stop_later
#     command 0x0A   .L_fs_cmd_result: the host's answer; ends the call
#     command 0x0F   fn_801B0D04, as in lbl_8024ADA0
#     command 0x10   .L_fs_cmd_fail: ends the call with -1
#     all others     fn_801B0894, a lone blr
#
# Calls 7..11 are passed to C functions of libsn instead. fn_801B189C lets their service words
# through only in SN_MODE_OWN.
.fn fn_801B23B0, global
	cmpwi r3, SN_FS_HOST_CALLS
	bge .L_fs_local

	# Build the request packet and send it.
	slwi r7, r3, 2
	lis r6, lbl_8024AEA0@h
	ori r6, r6, lbl_8024AEA0@l
	lwz r3, SN_GPR+8*3(r31)
	lwz r4, SN_GPR+8*4(r31)
	lwz r5, SN_GPR+8*5(r31)
	lwzx r6, r7, r6                         # r6 = request code for this call
	lis r7, lbl_8024AF20@h
	ori r7, r7, lbl_8024AF20@l              # r7 = request packet
	stb r6, SN_PKT_DATA-SN_PKT(r7)          # the data starts with the request code
	li r8, SN_FS_REQ_DATA_SIZE
	li r6, SN_PKT_LEN-SN_PKT
	sthbrx r8, r6, r7                       # the length field, little-endian
	stw r3, SN_PKT_DATA-SN_PKT+4(r7)
	stw r4, SN_PKT_DATA-SN_PKT+8(r7)
	stw r5, SN_PKT_DATA-SN_PKT+12(r7)
	mr r3, r7
	li r4, SN_FS_REQ_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl
	li r4, 0x0
	lis r3, lbl_8024AF38@h
	ori r3, r3, lbl_8024AF38@l
	stw r4, 0x0(r3)                         # lbl_8024AF38 = 0: no stop asked for yet

	# Serve the host until it ends the call.
.L_fs_wait:
	li r3, 0x0
	stw r3, SN_RX_PENDING(r31)
.L_fs_poll:
	lwz r0, SN_COMM_PEEK(r31)
	mtlr r0
	blrl
	cmpwi r3, 0x0
	beq .L_fs_poll                          # nothing from the host yet
	stw r3, SN_RX_PENDING(r31)
	cmplwi r3, SN_PKT_MAX
	ble .L_fs_read
	lis r3, SN_PKT_MAX@h
	ori r3, r3, SN_PKT_MAX@l                # at most a header and SN_PKT_MAX_DATA bytes of data
.L_fs_read:
	mr r4, r3
	stw r4, SN_RX_LENGTH(r31)
	addi r3, r31, SN_PKT
	lwz r0, SN_COMM_READ(r31)
	mtlr r0
	blrl
	cmpwi r3, 0x0
	beq .L_fs_dispatch
	lis r3, lbl_8024AF3C@h
	ori r3, r3, lbl_8024AF3C@l              # "*** FS CMD READ ERROR ***\n"
.L_fs_report:                                   # r3 = message; print it and go on waiting
	lwz r4, SN_TEXT_TO_HOST(r31)
	cmpwi r4, 0x0
	bne .L_fs_report_to_host
	bl OSReport
	b .L_fs_wait
.L_fs_report_to_host:
	bl fn_801B1088
	b .L_fs_wait
.L_fs_dispatch:
	lbz r3, SN_PKT(r31)                     # command number
	cmplwi r3, SN_CMD_COUNT
	blt .L_fs_call_handler
	lis r3, lbl_8024AF58@h
	ori r3, r3, lbl_8024AF58@l              # "*** FS BAD COMMAND ***\n"
	b .L_fs_report
.L_fs_call_handler:
	slwi r3, r3, 2
	lis r4, lbl_8024AEBC@h
	ori r4, r4, lbl_8024AEBC@l
	lwzx r5, r3, r4
	mtlr r5
	blrl
	b .L_fs_wait

	# The next three pieces are entered only through lbl_8024AEBC, which holds their addresses
	# (written there as fn_801B23B0+0x114, +0x168 and +0x17C). None of them returns to the
	# `blrl` above.

	# Command 0x0A: the host's answer. The header is sent back with a zero length, and the
	# first word of the data is the result of the call.
.L_fs_cmd_result:
	li r4, 0x0
	sth r4, SN_PKT_LEN(r31)
	addi r3, r31, SN_PKT
	li r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl
	lwz r3, SN_PKT_DATA(r31)
.L_fs_finish:                                   # r3 = result
	stw r3, SN_GPR+8*3(r31)
	lwz r3, SN_SRR0(r31)
	addi r3, r3, 0x4                        # resume after the service word
	stw r3, SN_SRR0(r31)
	lis r3, lbl_8024AF38@h
	ori r3, r3, lbl_8024AF38@l
	lwz r3, 0x0(r3)
	cmpwi r3, 0x0
	beq fn_801B0ED4                         # no stop asked for: resume the program
	lwz r3, SN_SRR1(r31)
	ori r3, r3, SN_MSR_SE                   # resume with single-stepping on: the program comes
	stw r3, SN_SRR1(r31)                    # back to the stub after one instruction (trace)
	b fn_801B0ED4

	# Command 0x06 (fn_801B0898 in the command loop's table): remembered in lbl_8024AF38 until
	# the call is over; apparently the host asking for the program to be stopped.
.L_fs_cmd_stop_later:
	li r4, 0x1
	lis r3, lbl_8024AF38@h
	ori r3, r3, lbl_8024AF38@l
	stw r4, 0x0(r3)
	b .L_fs_wait

	# Command 0x10 (fn_801B0D20 in the command loop's table): ends the call with the result
	# -1, and asks for the stop as command 0x06 does.
.L_fs_cmd_fail:
	li r4, 0x1
	lis r3, lbl_8024AF38@h
	ori r3, r3, lbl_8024AF38@l
	stw r4, 0x0(r3)
	lis r3, 0xffff
	ori r3, r3, 0xffff
	b .L_fs_finish

	# Calls 7..11: the program's r3-r6 go on as arguments, with -1 in r7 and a flag in r8.
	#     call 7    fn_801B3840
	#     call 8    fn_801B33F8, r8 = 1
	#     call 9    fn_801B327C, r8 = 1   (that function only returns -1)
	#     call 10   fn_801B33F8, r8 = 0
	#     call 11   fn_801B327C, r8 = 0
	# fn_801B33F8 keeps its last argument in lbl_80316B14 and calls fn_801B3284, which sends a
	# record of 0x18 bytes with the same header as the request packet above (9, length 0x10)
	# and, at +8, the code 9 when lbl_80316B14 is not 0 and 11 when it is 0: call + 1 again.
.L_fs_local:
	mr r30, r3                              # r30 = call number
	lwz r3, SN_GPR+8*3(r31)
	lwz r4, SN_GPR+8*4(r31)
	lwz r5, SN_GPR+8*5(r31)
	lwz r6, SN_GPR+8*6(r31)
	li r7, -0x1
	li r8, 0x0
	cmpwi r30, 0x7
	beq .L_fs_local_7
	cmpwi r30, 0xa
	beq .L_fs_local_8_10
	cmpwi r30, 0xb
	beq .L_fs_local_9_11
	li r8, 0x1
	cmpwi r30, 0x8
	bne .L_fs_local_9_11
.L_fs_local_8_10:
	bl fn_801B33F8
	b .L_fs_local_done
.L_fs_local_9_11:
	bl fn_801B327C
	b .L_fs_local_done
.L_fs_local_7:
	bl fn_801B3840
.L_fs_local_done:
	stw r3, SN_GPR+8*3(r31)                 # result
	lwz r3, SN_SRR0(r31)
	addi r3, r3, 0x4                        # resume after the service word
	stw r3, SN_SRR0(r31)
	b fn_801B0ED4
.endfn fn_801B23B0

# The table lbl_8024AEBC is in the data, outside this file, and gives the three handlers above
# as distances from fn_801B23B0. This stops the build if they move.
.if .L_fs_cmd_result - fn_801B23B0 != 0x114
	.error "lbl_8024AEBC expects the handler of command 0x0A at fn_801B23B0+0x114"
.endif
.if .L_fs_cmd_stop_later - fn_801B23B0 != 0x168
	.error "lbl_8024AEBC expects the handler of command 0x06 at fn_801B23B0+0x168"
.endif
.if .L_fs_cmd_fail - fn_801B23B0 != 0x17c
	.error "lbl_8024AEBC expects the handler of command 0x10 at fn_801B23B0+0x17C"
.endif

# -------------------------------------------------------------------------------------------------
# fn_801B25B0: arm the file-server entries.
#
# Called once by fn_801B051C, which afterwards flushes the data cache and invalidates the
# instruction cache for 0x100 bytes from fn_801B26A0.
# In:   nothing (r31 is not used).
# Uses: r3, r4.
#
# Stores the service word SN_SVC_FILE + n over the first instruction of entry n, for all twelve
# entries. The macro SN_FS_ARM is one such store.
.macro SN_FS_ARM function, entry
	li r3, SN_SVC_FILE + \function
	lis r4, \entry@h
	ori r4, r4, \entry@l
	stw r3, 0x0(r4)
.endm

.fn fn_801B25B0, global
	SN_FS_ARM  0, fn_801B26A0
	SN_FS_ARM  1, fn_801B26A8
	SN_FS_ARM  2, fn_801B26B0
	SN_FS_ARM  3, fn_801B26B8
	SN_FS_ARM  4, fn_801B26C0
	SN_FS_ARM  5, fn_801B26C8
	SN_FS_ARM  6, fn_801B26D0
	SN_FS_ARM  7, fn_801B26D8
	SN_FS_ARM  8, fn_801B26E0
	SN_FS_ARM  9, fn_801B26E8
	SN_FS_ARM 10, fn_801B26F0
	SN_FS_ARM 11, fn_801B26F8
	blr
.endfn fn_801B25B0

# -------------------------------------------------------------------------------------------------
# fn_801B2674: a file-server call made while the entries are not armed.
#
# In:   nothing (r31 is not used).
# Out:  r3 = -1
# C convention: makes a frame.
#
# Every entry branches here until fn_801B25B0 has replaced its first word. Prints
# "File server function not available in non debug mode\n" and returns -1. The entry branched
# without linking, so the `blr` here returns to whoever called the entry.
.fn fn_801B2674, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r3, lbl_8024AF71@h
	ori r3, r3, lbl_8024AF71@l
	bl OSReport
	li r3, -0x1
	addi r1, r1, 0x8
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn fn_801B2674

# -------------------------------------------------------------------------------------------------
# fn_801B26A0 to fn_801B26FC: the file-server entries, twelve of two instructions each.
#
# The program calls an entry like a function, arguments in r3 onwards, result in r3. As
# assembled, an entry is `b fn_801B2674` and `blr`. fn_801B25B0 overwrites the first of the two
# with the service word SN_SVC_FILE + n; calling the entry then raises a program exception,
# fn_801B23B0 does the work and the program resumes at the entry's `blr` with the result in r3.
#
#   call      entry         word   served by
#   call 0    fn_801B26A0   0x10   the host, request code 1
#   call 1    fn_801B26A8   0x11   the host, request code 2
#   call 2    fn_801B26B0   0x12   the host, request code 3
#   call 3    fn_801B26B8   0x13   the host, request code 4
#   call 4    fn_801B26C0   0x14   the host, request code 5
#   call 5    fn_801B26C8   0x15   the host, request code 6
#   call 6    fn_801B26D0   0x16   the host, request code 7
#   call 7    fn_801B26D8   0x17   fn_801B3840()                          \
#   call 8    fn_801B26E0   0x18   fn_801B33F8(r3, r4, r5, r6, -1, 1)      \  fn_801B189C accepts
#   call 9    fn_801B26E8   0x19   fn_801B327C(r3, r4, r5, r6, -1, 1)       > these only in
#   call 10   fn_801B26F0   0x1a   fn_801B33F8(r3, r4, r5, r6, -1, 0)      /  SN_MODE_OWN
#   call 11   fn_801B26F8   0x1b   fn_801B327C(r3, r4, r5, r6, -1, 0)     /
#
# Entry 5 is the only one this game calls, from fn_801F55B0. The project's source for that
# routine (src/game/fn_801F55B0.c) describes it as the C runtime's write(fd, buffer, length):
# it passes its three arguments on to entry 5 for every fd other than 0, 1 and 2. So request
# code 6 is apparently "write to a file on the host"; the code shows nothing about what the
# other codes mean. A call served by the host carries three arguments (r3, r4, r5).
#
# The symbols on the second instructions exist only because the project's symbol list has
# them; nothing refers to them. The macro SN_FS_CALL is one entry.
.macro SN_FS_CALL entry, resume
.fn \entry, global
	b fn_801B2674                           # SN_SVC_FILE + n once armed
.endfn \entry
.fn \resume, global
	blr                                     # an armed call resumes here
.endfn \resume
.endm

	SN_FS_CALL fn_801B26A0, fn_801B26A4     # call 0
	SN_FS_CALL fn_801B26A8, fn_801B26AC     # call 1
	SN_FS_CALL fn_801B26B0, fn_801B26B4     # call 2
	SN_FS_CALL fn_801B26B8, fn_801B26BC     # call 3
	SN_FS_CALL fn_801B26C0, fn_801B26C4     # call 4
	SN_FS_CALL fn_801B26C8, fn_801B26CC     # call 5
	SN_FS_CALL fn_801B26D0, fn_801B26D4     # call 6
	SN_FS_CALL fn_801B26D8, fn_801B26DC     # call 7
	SN_FS_CALL fn_801B26E0, fn_801B26E4     # call 8
	SN_FS_CALL fn_801B26E8, fn_801B26EC     # call 9
	SN_FS_CALL fn_801B26F0, fn_801B26F4     # call 10
	SN_FS_CALL fn_801B26F8, fn_801B26FC     # call 11
