.include "macros.inc"
.include "sn_stub.inc"

# =================================================================================================
# SN Systems debugger stub, part 2 of 6: 0x801B0898..0x801B1130
# The handlers of the host's commands, the way back to the program, and text for the host.
#
#   fn_801B0898 .. fn_801B0E4C   command handlers, see the table below
#   fn_801B0D5C, fn_801B0D74     helpers of fn_801B0D88: the DVD interface
#   lbl_801B0EA4                 command 0x0E, runs on into fn_801B0ED4
#   fn_801B0ED4                  resume: puts the program's registers back and returns to it
#   fn_801B0FAC, fn_801B105C     service words SN_SVC_TEXT and SN_SVC_FLUSH_TEXT
#   fn_801B1088                  sends a string to the host as a text packet
#   fn_801B10AC                  its second entry: sends a text of known length
#   fn_801B10EC                  puts eight special-purpose registers back
#
# Packets. The command loop (fn_801B0780) reads a packet from the host into the state block at
# SN_PKT, checks that its first byte is below SN_CMD_COUNT and calls, with blrl, the handler
# which the table lbl_8024ADA0 holds for that number. A packet is an 8-byte header and its data:
#   SN_PKT       byte     command number
#   SN_PKT_ARG   byte     argument (only command 0x13 reads it)
#   SN_PKT_LEN   16 bits  number of bytes of data, little-endian
#   SN_PKT_ADDR  32 bits  address or offset in most commands, little-endian (the reply to
#                         command 0x08 carries the word at 0x6d4 here; command 0x11 reads its
#                         top byte and its low 16 bits separately)
#   SN_PKT_DATA  ...      data
# The header fields are little-endian: the handlers read and write them with the byte-reversing
# instructions (lhbrx, lwbrx, sthbrx, stwbrx). A reply is built in the same buffer and sent with
# the comms driver's write function (SN_COMM_WRITE): r3 = address, r4 = number of bytes; the
# result is 0 when it worked. Most handlers pass any other result to fn_801B086C, which reports
# "Comms Error" and returns to the command loop in the handler's place (through r30). After a
# handler returns, the loop looks at SN_RESUME: not 0, it leaves through fn_801B0ED4; 0, it
# waits for the next packet.
#
# The table lbl_8024ADA0, as it is in the original data (a number not listed here points to
# fn_801B0894, a lone blr):
#   command 0x01  fn_801B08D8   copy data into the state block
#   command 0x02  fn_801B0918   copy data out of the state block
#   command 0x03  fn_801B0968   write memory
#   command 0x04  fn_801B0A04   read memory
#   command 0x05  fn_801B0ED4   resume the program
#   command 0x06  fn_801B0898   stop: acknowledge, send the stop packet
#   command 0x08  fn_801B0AF4   report two words of the stub's state
#   command 0x0B  fn_801B0B3C   list the relocatable modules
#   command 0x0C  fn_801B0BDC   list the threads
#   command 0x0E  lbl_801B0EA4  run from an address
#   command 0x0F  fn_801B0D04   reset the console
#   command 0x10  fn_801B0D20   clear lbl_8024AD2C
#   command 0x11  fn_801B0D34   (has no effect)
#   command 0x12  fn_801B0D88   report the DVD drive's identification and two words of the OS
#   command 0x13  fn_801B0E4C   call libsn's fn_801B4028
# Packets the stub sends on its own account: first byte 0x07 (the 8 bytes at lbl_8024ADF0, the
# stop packet, sent when the program has stopped), first byte 0x09 (a file-server request, see
# fn_801B23B0) and first byte SN_MSG_TEXT (text, see fn_801B1088).
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# fn_801B0898: command 0x06, apparently "stop the program".
#
# In:   r31 = state block, packet at SN_PKT
# Out:  nothing. The results of the two writes are not looked at.
# Uses: r30 (return address), r0, r3-r5 and whatever the write function changes.
#
# Sends the command's 8-byte header back, then the stop packet (the 8 bytes at lbl_8024ADF0,
# which are 07 00 00 00 00 00 00 00; fn_801B189C also sends them when the program has stopped
# at an exception), and clears SN_RESUME, so that the command loop goes on reading commands
# instead of returning to the program.
.fn fn_801B0898, global
	mflr r30
	addi r3, r31, SN_PKT
	li r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(header, 8)
	lis r3, lbl_8024ADF0@h
	ori r3, r3, lbl_8024ADF0@l
	li r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(stop packet, 8)
	li r5, 0x0
	stw r5, SN_RESUME(r31)
	mtlr r30
	blr
.endfn fn_801B0898

# -------------------------------------------------------------------------------------------------
# fn_801B08D8: command 0x01, copy the packet's data into the state block.
#
# In:   r31 = state block, packet at SN_PKT
# Uses: r30 (return address), r0, r3-r6 and whatever the write function changes.
#
# The address field is an offset from the start of the state block, the length field the number
# of bytes. The program's registers are kept there (fn_801B0ED4 loads them back from it), so
# this is apparently how the host changes registers. Neither offset nor length is checked.
# Reply: the header alone, unchanged. The results of the copy and of the write are not looked
# at.
.fn fn_801B08D8, global
	mflr r30
	li r6, SN_PKT_ADDR
	lwbrx r3, r6, r31                       # r3 = offset
	addi r4, r31, 0x0                       # start of the state block
	add r3, r3, r4                          # r3 = destination
	addi r4, r31, SN_PKT_DATA               # r4 = source: the packet's data
	li r6, SN_PKT_LEN
	lhbrx r5, r6, r31                       # r5 = number of bytes
	bl fn_801B0340                          # copy r5 bytes from r4 to r3
	addi r3, r31, SN_PKT
	li r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(header, 8)
	mtlr r30
	blr
.endfn fn_801B08D8

# -------------------------------------------------------------------------------------------------
# fn_801B0918: command 0x02, copy bytes of the state block into the reply.
#
# In:   r31 = state block, packet at SN_PKT
# Uses: r29 (length), r30 (return address), r0, r3-r6 and whatever the write function changes.
#
# Offset and length as for command 0x01; apparently how the host reads registers.
# Reply: the header and `length` bytes of data.
.fn fn_801B0918, global
	mflr r30
	li r6, SN_PKT_ADDR
	lwbrx r4, r6, r31                       # r4 = offset
	addi r5, r31, 0x0                       # start of the state block
	add r4, r4, r5                          # r4 = source
	addi r3, r31, SN_PKT_DATA               # r3 = destination: the reply's data
	li r6, SN_PKT_LEN
	lhbrx r5, r6, r31                       # r5 = number of bytes
	mr r29, r5
	bl fn_801B0340                          # copy r5 bytes from r4 to r3
	addi r3, r31, SN_PKT
	mr r4, r29
	addi r4, r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, length + 8)
	cmpwi r3, 0x0
	bne fn_801B086C                         # write failed: report it, return from there
	mtlr r30
	blr
.endfn fn_801B0918

# -------------------------------------------------------------------------------------------------
# fn_801B0968: command 0x03, write memory.
#
# In:   r31 = state block, packet at SN_PKT
# Uses: r28 (address), r29 (length), r30 (return address), r0, r3-r7 and whatever the SDK's
#       cache functions and the write function change. The result of the write is not looked at.
#
# Copies `length` bytes of the packet's data to the address in the address field, then flushes
# the data cache and invalidates the instruction cache over that range (apparently so that
# instructions written this way take effect). Reply: the header alone.
#
# The test before the copy has the shape of the one in the read handler (fn_801B0A04): with the
# locked cache off (SN_HID2_LCE clear in the program's HID2), an access to SN_LC_BASE..SN_LC_LAST
# is refused and answered with length 0. Here, though, the two compares look at r4, which holds
# the address of the packet's data (inside the state block, so below SN_LC_BASE) and not at the
# destination in r3. As written, the first compare always branches to the copy.
#
# The result of the copy (1 = done, 0 = stopped by a fault, see fn_801B0340 and fn_801B03B8) is
# compared, but both outcomes continue at the same instruction.
# Also the handler of command 0x03 in lbl_8024AEBC, the table fn_801B23B0 uses.
.fn fn_801B0968, global
	mflr r30
	li r6, SN_PKT_ADDR
	lwbrx r3, r6, r31                       # r3 = destination address
	addi r4, r31, SN_PKT_DATA               # r4 = source: the packet's data
	li r6, SN_PKT_LEN
	lhbrx r5, r6, r31                       # r5 = number of bytes
	lwz r7, SN_HID2(r31)
	andis. r7, r7, SN_HID2_LCE@h
	bne .L_wm_copy                          # locked cache on: no range test
	lis r7, SN_LC_BASE@h
	cmplw r4, r7                            # (r4 is the source, see above)
	blt .L_wm_copy
	ori r7, r7, SN_LC_LAST@l
	cmplw r4, r7
	bgt .L_wm_copy
	li r6, SN_PKT_LEN                       # refused: answer with length 0
	li r4, 0x0
	sthbrx r4, r6, r31
	addi r3, r31, SN_PKT
	li r4, SN_PKT_HDR_SIZE
	b .L_wm_send
.L_wm_copy:
	mr r28, r3
	mr r29, r5
	bl fn_801B0340                          # copy r5 bytes from r4 to r3
	cmplwi r3, 0x1
	beq .L_wm_flush                         # taken or not, execution continues here:
.L_wm_flush:
	mr r3, r28
	mr r4, r29
	bl DCFlushRange
	mr r3, r28
	mr r4, r29
	bl ICInvalidateRange
	addi r3, r31, SN_PKT
.L_wm_send:
	li r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(header, 8)
	mtlr r30
	blr
.endfn fn_801B0968

# -------------------------------------------------------------------------------------------------
# fn_801B0A04: command 0x04, read memory.
#
# In:   r31 = state block, packet at SN_PKT
# Uses: r28 (address), r29 (length), r30 (return address), r0, r3-r7 and whatever DCFlushRange
#       and the write function change.
#
# Copies `length` bytes, at most SN_PKT_MAX_DATA, from the address in the address field into
# the reply. Reply: the header and the bytes. Three cases:
#   - locked cache off (SN_HID2_LCE clear in the program's HID2) and the address inside
#     SN_LC_BASE..SN_LC_LAST: nothing is read, the reply has length 0;
#   - locked cache off, any other address: copy; when the copy does not return 1 (a fault
#     stopped it, see fn_801B03B8) all of the reply's data is filled with SN_UNREADABLE_FILL;
#   - locked cache on: copy without looking at its result, then flush the data cache over the
#     range read, unless the copy ended inside SN_LC_BASE..SN_LC_LAST.
# Oddity: a length above the maximum is replaced by a 32-bit store at the 16-bit length field.
# That store also zeroes the two low bytes of the address field, which is read only afterwards,
# so such a request reads from the address rounded down to a multiple of 0x10000.
# Also the handler of command 0x04 in lbl_8024AEBC, the table fn_801B23B0 uses.
.fn fn_801B0A04, global
	mflr r30
	li r6, SN_PKT_LEN
	lis r3, SN_PKT_MAX_DATA@h
	ori r3, r3, SN_PKT_MAX_DATA@l
	lhbrx r5, r6, r31                       # r5 = number of bytes asked for
	cmplw r5, r3
	ble .L_rm_length_ok
	mr r5, r3
	stwbrx r5, r6, r31                      # 4 bytes stored: SN_PKT_LEN and half of SN_PKT_ADDR
.L_rm_length_ok:
	mr r29, r5
	addi r3, r31, SN_PKT_DATA               # r3 = destination: the reply's data
	li r6, SN_PKT_ADDR
	lwbrx r4, r6, r31                       # r4 = source address
	lwz r7, SN_HID2(r31)
	andis. r7, r7, SN_HID2_LCE@h
	bne .L_rm_locked_cache_on
	lis r7, SN_LC_BASE@h
	cmplw r4, r7
	blt .L_rm_copy
	ori r7, r7, SN_LC_LAST@l
	cmplw r4, r7
	bgt .L_rm_copy
	li r6, SN_PKT_LEN                       # locked cache is off and the address is inside it:
	li r4, 0x0                              # answer with length 0
	sthbrx r4, r6, r31
	addi r3, r31, SN_PKT
	li r4, SN_PKT_HDR_SIZE
	b .L_rm_send
.L_rm_copy:
	bl fn_801B0340                          # copy r5 bytes from r4 to r3
	cmplwi r3, 0x1
	beq .L_rm_reply
	addi r6, r31, SN_PKT_DATA               # the copy was stopped: fill the data, last byte first
	mr r3, r29
	li r5, SN_UNREADABLE_FILL
.L_rm_fill:
	subi r3, r3, 0x1
	stbx r5, r3, r6
	cmpwi r3, 0x0
	bgt .L_rm_fill
	b .L_rm_reply
.L_rm_locked_cache_on:
	mr r28, r4
	bl fn_801B0340                          # copy r5 bytes from r4 to r3
	lis r7, SN_LC_BASE@h                    # r4 = where the copy's source pointer stopped
	cmplw r4, r7
	blt .L_rm_flush
	ori r7, r7, SN_LC_LAST@l
	cmplw r4, r7
	ble .L_rm_reply                         # inside the locked cache: no flush
.L_rm_flush:
	mr r3, r28
	mr r4, r29
	bl DCFlushRange
.L_rm_reply:
	addi r3, r31, SN_PKT
	mr r4, r29
	addi r4, r4, SN_PKT_HDR_SIZE
.L_rm_send:
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, length + 8)
	cmpwi r3, 0x0
	bne fn_801B086C                         # write failed: report it, return from there
	mtlr r30
	blr
.endfn fn_801B0A04

# -------------------------------------------------------------------------------------------------
# fn_801B0AF4: command 0x08, report two words of the stub's state.
#
# In:   r31 = state block
# Uses: r30 (return address), r0, r3-r6 and whatever the write function changes.
#
# Reply data, 4 bytes: SN_RESUME, stored as it is (big-endian, unlike the header fields).
# Reply address field: the word at 0x6d4 of the state block, little-endian. The only store to
# that word in the stub is in fn_801B076C, which sets it to 1; what it stands for is not shown.
.fn fn_801B0AF4, global
	mflr r30
	lwz r3, SN_RESUME(r31)
	stw r3, SN_PKT_DATA(r31)
	lwz r5, 0x6d4(r31)
	li r6, SN_PKT_ADDR
	stwbrx r5, r6, r31
	li r4, 0x4                              # length of the data
	li r6, SN_PKT_LEN
	sthbrx r4, r6, r31
	addi r3, r31, SN_PKT
	addi r4, r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, 12)
	cmpwi r3, 0x0
	bne fn_801B086C                         # write failed: report it, return from there
	mtlr r30
	blr
.endfn fn_801B0AF4

# -------------------------------------------------------------------------------------------------
# fn_801B0B3C: command 0x0B, list the relocatable modules.
#
# In:   r31 = state block
# Uses: r30 (return address), r0, r3-r10 and whatever the write function changes.
#
# Walks the SDK's module list (head pointer at SN_OS_MODULE_LIST) and writes one 16-byte record
# per module, at most SN_LIST_MAX records:
#   +0x0  address of the module's OSModuleInfo     +0x8  its nameOffset
#   +0x4  its id                                   +0xC  its nameSize
# Reply data: the number of records (32 bits), then the records; every word little-endian.
# Oddity: the length is stored with a 32-bit store at the 16-bit length field, so the two low
# bytes of the address field are overwritten as well (the thread list handler below uses a
# store of 16 bits).
.fn fn_801B0B3C, global
	mflr r30
	li r4, 0x0                              # r4 = number of records
	addi r5, r31, SN_PKT_DATA+4             # r5 = where the next record goes
	lis r6, SN_OS_MODULE_LIST@h
	lwz r6, SN_OS_MODULE_LIST@l(r6)         # r6 = first module
	cmpwi r6, 0x0
	beq .L_ml_done
	li r7, 0x0                              # r7-r10 = offsets in a record
	li r8, 0x4
	li r9, 0x8
	li r10, 0xc
.L_ml_next:
	addi r4, r4, 0x1
	stwbrx r6, r7, r5
	lwz r3, SN_MODULE_ID(r6)
	stwbrx r3, r8, r5
	lwz r3, SN_MODULE_NAME_OFF(r6)
	stwbrx r3, r9, r5
	lwz r3, SN_MODULE_NAME_SIZE(r6)
	stwbrx r3, r10, r5
	addi r5, r5, 0x10
	cmpwi r4, SN_LIST_MAX
	beq .L_ml_done
	lwz r6, SN_MODULE_NEXT(r6)
	cmpwi r6, 0x0
	bne .L_ml_next
.L_ml_done:
	addi r3, r31, SN_PKT_DATA
	li r6, 0x0
	stwbrx r4, r6, r3                       # first word of the data = number of records
	li r6, SN_PKT_LEN
	subf r4, r3, r5                         # r4 = length of the data
	stwbrx r4, r6, r31                      # 4 bytes stored: SN_PKT_LEN and half of SN_PKT_ADDR
	addi r4, r4, SN_PKT_HDR_SIZE
	addi r3, r31, SN_PKT
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, length + 8)
	cmpwi r3, 0x0
	bne fn_801B086C                         # write failed: report it, return from there
	mtlr r30
	blr
.endfn fn_801B0B3C

# -------------------------------------------------------------------------------------------------
# fn_801B0BDC: command 0x0C, list the threads.
#
# In:   r31 = state block
# Uses: r30 (return address), r0, r3-r12, r14-r18 and whatever the write function changes.
#
# Walks the SDK's queue of active threads (head pointer at SN_OS_THREAD_QUEUE) and writes one
# record per thread, at most SN_LIST_MAX records. A record is nine words and two lists:
#   +0x00  address of the OSThread              +0x14  its exit value
#   +0x04  its state and attributes (one word)  +0x18  its mutex pointer
#   +0x08  its suspend count                    +0x1C  number of threads in its join queue
#   +0x0C  its effective priority               +0x20  number of mutexes it owns
#   +0x10  its base priority
#   +0x24  the addresses of the threads in its join queue, then of the mutexes it owns
# Reply data: the number of records (32 bits), then the records; every word little-endian.
# The size of the reply is not checked against the size of the packet buffer.
.fn fn_801B0BDC, global
	mflr r30
	li r4, 0x0                              # r4 = number of records
	addi r5, r31, SN_PKT_DATA+4             # r5 = where the next record goes
	lis r6, SN_OS_THREAD_QUEUE@h
	lwz r6, SN_OS_THREAD_QUEUE@l(r6)        # r6 = first thread
	cmpwi r6, 0x0
	beq .L_tl_done
	li r7, 0x0                              # r7-r12, r14-r16 = offsets in a record
	li r8, 0x4
	li r9, 0x8
	li r10, 0xc
	li r11, 0x10
	li r12, 0x14
	li r14, 0x18
	li r15, 0x1c
	li r16, 0x20
.L_tl_next:
	addi r4, r4, 0x1
	stwbrx r6, r7, r5
	lwz r3, SN_THREAD_STATE(r6)
	stwbrx r3, r8, r5
	lwz r3, SN_THREAD_SUSPEND(r6)
	stwbrx r3, r9, r5
	lwz r3, SN_THREAD_PRIORITY(r6)
	stwbrx r3, r10, r5
	lwz r3, SN_THREAD_BASE_PRIO(r6)
	stwbrx r3, r11, r5
	lwz r3, SN_THREAD_EXIT_VAL(r6)
	stwbrx r3, r12, r5
	lwz r3, SN_THREAD_MUTEX(r6)
	stwbrx r3, r14, r5
	li r18, 0x0                             # r18 = bytes written to the list so far
	lwz r3, SN_THREAD_JOIN_HEAD(r6)
	addi r17, r5, 0x24                      # r17 = start of the list
.L_tl_join_queue:
	cmpwi r3, 0x0
	beq .L_tl_join_queue_end
	stwbrx r3, r18, r17
	addi r18, r18, 0x4
	lwz r3, SN_THREAD_NEXT(r3)
	b .L_tl_join_queue
.L_tl_join_queue_end:
	add r17, r17, r18
	srwi r18, r18, 2
	stwbrx r18, r15, r5                     # number of threads in the join queue
	li r18, 0x0
	lwz r3, SN_THREAD_OWNED_HEAD(r6)
.L_tl_mutexes:
	cmpwi r3, 0x0
	beq .L_tl_mutexes_end
	stwbrx r3, r18, r17
	addi r18, r18, 0x4
	lwz r3, SN_MUTEX_NEXT(r3)
	b .L_tl_mutexes
.L_tl_mutexes_end:
	add r17, r17, r18
	srwi r18, r18, 2
	stwbrx r18, r16, r5                     # number of mutexes owned
	mr r5, r17                              # the next record starts after the lists
	cmpwi r4, SN_LIST_MAX
	beq .L_tl_done
	lwz r6, SN_THREAD_ACTIVE_NEXT(r6)
	cmpwi r6, 0x0
	bne .L_tl_next
.L_tl_done:
	addi r3, r31, SN_PKT_DATA
	li r6, 0x0
	stwbrx r4, r6, r3                       # first word of the data = number of records
	li r6, SN_PKT_LEN
	subf r4, r3, r5                         # r4 = length of the data
	sthbrx r4, r6, r31
	addi r4, r4, SN_PKT_HDR_SIZE
	addi r3, r31, SN_PKT
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, length + 8)
	cmpwi r3, 0x0
	bne fn_801B086C                         # write failed: report it, return from there
	mtlr r30
	blr
.endfn fn_801B0BDC

# -------------------------------------------------------------------------------------------------
# fn_801B0D04: command 0x0F, apparently "reset the console". Does not return.
#
# Writes 3 and then 0x4CC8 to SN_PI_RESET, over and over. The SDK's own Reset routine
# (src/dolphin/os/OSReset.c) ends the same way: 3, then its reset code, to this register, then a
# nop and a branch.
# Also the handler of command 0x0F in lbl_8024AEBC, the table fn_801B23B0 uses.
.fn fn_801B0D04, global
.L_reset_again:
	lis r5, SN_PI_RESET@h
	li r3, 0x4cc8
	li r4, 0x3
	stw r4, SN_PI_RESET@l(r5)
	stw r3, SN_PI_RESET@l(r5)
	nop
	b .L_reset_again
.endfn fn_801B0D04

# -------------------------------------------------------------------------------------------------
# fn_801B0D20: command 0x10, clear the word lbl_8024AD2C.
#
# Uses: r4, r5. No reply is sent.
#
# The command loop sets that word to 1 before it calls any handler (this one included). No
# other reference to it was found in the game, so what it is for is not shown.
.fn fn_801B0D20, global
	lis r4, lbl_8024AD2C@h
	ori r4, r4, lbl_8024AD2C@l
	li r5, 0x0
	stw r5, 0x0(r4)
	blr
.endfn fn_801B0D20

# -------------------------------------------------------------------------------------------------
# fn_801B0D34: command 0x11. Has no effect.
#
# Uses: r3-r5, r30. No reply is sent.
#
# Loads the top byte of the address field, its low 16 bits and the first word of the data into
# r3, r4 and r5, compares r3 with 0xFF, and returns whatever the outcome.
.fn fn_801B0D34, global
	mflr r30
	lbz r3, SN_PKT_ADDR+3(r31)
	lis r4, SN_PKT_ADDR@h
	ori r4, r4, SN_PKT_ADDR@l
	lhbrx r4, r4, r31
	lwz r5, SN_PKT_DATA(r31)
	cmplwi r3, 0xff
	beq .L_cmd11_done                       # taken or not, execution continues here:
.L_cmd11_done:
	mtlr r30
	blr
.endfn fn_801B0D34

# -------------------------------------------------------------------------------------------------
# fn_801B0D5C: is an interrupt of the DVD interface waiting?
#
# In:   nothing.
# Out:  CR0 from (status register AND SN_DISR_INTS): "ne" when one of the two bits is set.
#       r3 = SN_DI_BASE, r4 = 0.
#
# Only caller: fn_801B0D88.
.fn fn_801B0D5C, global
	lis r3, SN_DI_BASE@h
	ori r3, r3, SN_DI_BASE@l
	lwz r4, SN_DISR(r3)
	andi. r4, r4, SN_DISR_INTS
	li r4, 0x0                              # (li leaves CR0 as andi. set it)
	blr
.endfn fn_801B0D5C

# -------------------------------------------------------------------------------------------------
# fn_801B0D74: wait until the DVD interface has finished a command.
#
# In:   r3 = SN_DI_BASE
# Out:  r4 = the bits that were set.
#
# Loops until one of the two SN_DISR_INTS bits is set in the status register, then writes the
# set bits back (in the public register map that acknowledges the interrupt; the other bits of
# the register, the interrupt masks among them, are written as 0). There is no time limit.
# Only caller: fn_801B0D88.
.fn fn_801B0D74, global
.L_di_wait:
	lwz r4, SN_DISR(r3)
	andi. r4, r4, SN_DISR_INTS
	beq .L_di_wait
	stw r4, SN_DISR(r3)
	blr
.endfn fn_801B0D74

# -------------------------------------------------------------------------------------------------
# fn_801B0D88: command 0x12, report the DVD drive's identification and two words of the OS.
#
# In:   r31 = state block
# Uses: r30 (return address), r0, r3-r6 and whatever DCInvalidateRange and the write function
#       change.
#
# Unless an interrupt of the DVD interface is already waiting, sends the command word
# SN_DI_CMD_INQUIRY to the drive by writing the interface's registers directly, with a DMA
# transfer of 0x20 bytes into lbl_80316AC0, and waits for the end. The SDK's DVDLowInquiry
# (src/dolphin/dvd/dvdlow.c) uses the same command word, transfer size and control value; it
# writes 0x20 to command buffer 2 where this code writes 0.
# Reply data, 0x2C bytes (the three words are stored as they are, big-endian):
#   +0x00  the status bits fn_801B0D74 returned, or 0 when the drive was not asked
#   +0x04  the word at SN_OS_MEM_SIZE
#   +0x08  the word at SN_OS_CONSOLE_TYPE
#   +0x0C  the 0x20 bytes of lbl_80316AC0
.fn fn_801B0D88, global
	mflr r30
	bl fn_801B0D5C                          # r4 = 0
	bne .L_inq_reply                        # an interrupt is waiting: leave the drive alone
	lis r3, lbl_80316AC0@h
	ori r3, r3, lbl_80316AC0@l
	li r4, SN_DI_INQUIRY_SIZE
	bl DCInvalidateRange
	lis r3, SN_DI_BASE@h
	ori r3, r3, SN_DI_BASE@l
	li r4, SN_DISR_INTS
	stw r4, SN_DISR(r3)                     # both interrupt bits written as 1, the rest as 0
	lis r4, SN_DI_CMD_INQUIRY@h
	stw r4, SN_DICMDBUF0(r3)
	li r4, 0x0
	stw r4, SN_DICMDBUF1(r3)
	stw r4, SN_DICMDBUF2(r3)
	lis r4, lbl_80316AC0@h
	ori r4, r4, lbl_80316AC0@l
	stw r4, SN_DIMAR(r3)
	li r4, SN_DI_INQUIRY_SIZE
	stw r4, SN_DILENGTH(r3)
	li r4, SN_DICR_START_DMA
	stw r4, SN_DICR(r3)
	bl fn_801B0D74                          # r4 = status bits
.L_inq_reply:
	addi r3, r31, SN_PKT_DATA
	stw r4, 0x0(r3)
	lis r4, (SN_OS_MEM_SIZE-4)@h
	ori r4, r4, (SN_OS_MEM_SIZE-4)@l
	lwzu r5, 0x4(r4)                        # SN_OS_MEM_SIZE
	stwu r5, 0x4(r3)
	lwzu r5, 0x4(r4)                        # SN_OS_CONSOLE_TYPE
	stwu r5, 0x4(r3)
	addi r3, r3, 0x4
	lis r4, lbl_80316AC0@h
	ori r4, r4, lbl_80316AC0@l
	li r5, SN_DI_INQUIRY_SIZE
	bl fn_801B0340                          # copy r5 bytes from r4 to r3
	li r4, 0xc+SN_DI_INQUIRY_SIZE           # length of the data
	li r5, SN_PKT_LEN
	sthbrx r4, r5, r31
	addi r3, r31, SN_PKT
	addi r4, r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, 0x34)
	cmpwi r3, 0x0
	bne fn_801B086C                         # write failed: report it, return from there
	mtlr r30
	blr
.endfn fn_801B0D88

# -------------------------------------------------------------------------------------------------
# fn_801B0E4C: command 0x13, pass a sub-command to libsn's C function fn_801B4028.
#
# In:   r31 = state block, packet at SN_PKT
# Uses: r30 (return address), r0, r3-r5 and whatever the C function and the write function
#       change.
#
# The packet's argument byte is the sub-command. fn_801B4028 acts only while libsn's
# lbl_8024AFE0 holds 0xFFFF8000: 0 and 1 are stored in lbl_80316B91; 2 clears lbl_80316B90 and
# writes 0 to DABR (through fn_801B3AB4); 3 sets lbl_80316B90 and writes 0xCC00601E to DABR
# (through fn_801B3AD4). Its result is lbl_80316B90 << 8 | lbl_80316B91, with the top bit set
# after 2 or 3.
# Reply data, 2 bytes: the low half of that result, stored as it is (big-endian).
# When the top bit is set, the DABR which the C code has just written is moved into the
# register image (fn_801B10EC puts it back when the program resumes) and DABR itself is cleared
# again, as fn_801B189C leaves it while the stub is in control.
.fn fn_801B0E4C, global
	mflr r30
	lbz r3, SN_PKT_ARG(r31)
	bl fn_801B4028
	sth r3, SN_PKT_DATA(r31)
	clrrwi. r3, r3, 31                      # top bit: did the call write DABR?
	beq .L_cmd13_reply
	mfspr r4, DABR
	stw r4, SN_DABR(r31)
	li r3, 0x0
	mtspr DABR, r3
.L_cmd13_reply:
	li r4, 0x2                              # length of the data
	li r5, SN_PKT_LEN
	sthbrx r4, r5, r31
	addi r3, r31, SN_PKT
	addi r4, r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, 10)
	cmpwi r3, 0x0
	bne fn_801B086C                         # write failed: report it, return from there
	mtlr r30
	blr
.endfn fn_801B0E4C

# -------------------------------------------------------------------------------------------------
# lbl_801B0EA4: command 0x0E, apparently "run from this address". Does not return.
#
# In:   r31 = state block, packet at SN_PKT
#
# Not a routine with an end of its own: it runs on into fn_801B0ED4. The table lbl_8024ADA0
# points here.
# Makes the packet's address field the address at which the program resumes, clears the
# external-interrupt enable bit in the current MSR (not in SN_SRR1, which the program resumes
# with), writes 0 to the interrupt mask of the processor interface and 0 to SN_VI_DCR (the
# SDK's __OSDoHotReset also writes 0 to that register before a reset). The registers in the
# register image are left as they are. No reply is sent.
.fn lbl_801B0EA4, global
	li r6, SN_PKT_ADDR
	lwbrx r3, r6, r31
	stw r3, SN_SRR0(r31)
	mfmsr r3
	rlwinm r3, r3, 0, 17, 15                # clear MSR[EE] (0x8000)
	mtmsr r3
	lis r5, SN_PI_INTMSK@h
	li r4, 0x0
	stw r4, SN_PI_INTMSK@l(r5)
	li r4, 0x0
	lis r3, SN_VI_DCR@h
	sth r4, SN_VI_DCR@l(r3)
	# runs on into fn_801B0ED4
.endfn lbl_801B0EA4

# -------------------------------------------------------------------------------------------------
# fn_801B0ED4: resume: put the program's registers back and return to it with rfi.
#
# Does not return to its caller. Reached as command 0x05 through the table lbl_8024ADA0, from
# the command loop when SN_RESUME is set after a command, from lbl_801B0EA4 above, from the two
# text services below and from several places in fn_801B189C and fn_801B23B0.
# In:   r31 = state block, holding the program's registers; SN_SRR0 and SN_SRR1 = the address
#       and the MSR to continue with.
#
# In order:
#   - SN_MODE_DB only: writes SN_PI_INT_DEBUG to the interrupt cause register of the processor
#     interface, apparently to acknowledge the debug interrupt;
#   - clears SN_RESUME;
#   - fn_801B10EC: HID2, HID1, HID0, DABR, CTR, XER, SRR0, SRR1;
#   - fn_801B1130: the floating-point state;
#   - CR and LR;
#   - writes SN_SAVED_MI_PROT back to SN_MI_PROT_TYPE (fn_801B189C saved that register and
#     wrote SN_MI_PROT_ALLOW_ALL to it);
#   - clears lbl_8024AD10, the word that is 1 while the stub is in control (fn_801B189C sets
#     it; fn_801B03C8 does nothing while it is set);
#   - r30 down to r0, r31 last, then rfi.
.fn fn_801B0ED4, global
	lwz r4, SN_MODE(r31)
	cmpwi r4, SN_MODE_DB
	bne .L_resume_no_ack
	lis r5, SN_PI_INTSR@h
	li r4, SN_PI_INT_DEBUG
	stw r4, SN_PI_INTSR@l(r5)
.L_resume_no_ack:
	li r5, 0x0
	stw r5, SN_RESUME(r31)
	bl fn_801B10EC
	bl fn_801B1130
	lwz r5, SN_CR(r31)
	mtcrf 255, r5
	lwz r5, SN_LR(r31)
	mtlr r5
	lwz r5, SN_SAVED_MI_PROT(r31)
	lis r4, SN_MI_PROT_TYPE@h
	sth r5, SN_MI_PROT_TYPE@l(r4)
	lis r5, lbl_8024AD10@h
	ori r5, r5, lbl_8024AD10@l
	li r4, 0x0
	stw r4, 0x0(r5)
	lwz r30, SN_GPR+8*30(r31)
	lwz r29, SN_GPR+8*29(r31)
	lwz r28, SN_GPR+8*28(r31)
	lwz r27, SN_GPR+8*27(r31)
	lwz r26, SN_GPR+8*26(r31)
	lwz r25, SN_GPR+8*25(r31)
	lwz r24, SN_GPR+8*24(r31)
	lwz r23, SN_GPR+8*23(r31)
	lwz r22, SN_GPR+8*22(r31)
	lwz r21, SN_GPR+8*21(r31)
	lwz r20, SN_GPR+8*20(r31)
	lwz r19, SN_GPR+8*19(r31)
	lwz r18, SN_GPR+8*18(r31)
	lwz r17, SN_GPR+8*17(r31)
	lwz r16, SN_GPR+8*16(r31)
	lwz r15, SN_GPR+8*15(r31)
	lwz r14, SN_GPR+8*14(r31)
	lwz r13, SN_GPR+8*13(r31)
	lwz r12, SN_GPR+8*12(r31)
	lwz r11, SN_GPR+8*11(r31)
	lwz r10, SN_GPR+8*10(r31)
	lwz r9, SN_GPR+8*9(r31)
	lwz r8, SN_GPR+8*8(r31)
	lwz r7, SN_GPR+8*7(r31)
	lwz r6, SN_GPR+8*6(r31)
	lwz r5, SN_GPR+8*5(r31)
	lwz r4, SN_GPR+8*4(r31)
	lwz r2, SN_GPR+8*2(r31)
	lwz r3, SN_GPR+8*3(r31)
	lwz r1, SN_GPR+8*1(r31)
	lwz r0, SN_GPR+8*0(r31)
	lwz r31, SN_GPR+8*31(r31)
	rfi
.endfn fn_801B0ED4

# -------------------------------------------------------------------------------------------------
# fn_801B0FAC: service word SN_SVC_TEXT, "send text to the host".
#
# Does not return to its caller. fn_801B189C branches here when the program has stopped at a
# program exception and the word at the address where it stopped is SN_SVC_TEXT. fn_801B051C
# stores that very word, followed by blr, over the start of the SDK's WriteUARTN in
# SN_MODE_OWN; in that mode this routine therefore receives WriteUARTN's arguments.
# In:   r31 = state block; the program's r3 = address of the text, the program's r4 = its
#       length (both read from the register image).
# Out:  the program's r3 = 0 and its resume address moved past the word; leaves through
#       fn_801B0ED4.
# Uses: r0, r3-r6, r28, r29 and whatever the write function changes, before all registers are
#       reloaded.
#
# While lbl_8024AD24 is not 0 (it starts as 1 and no code that writes it was found), a text of
# length 1 that is neither a line feed nor a carriage return is collected in SN_TEXT_BUF and
# sent only when SN_TEXT_BUF_SIZE characters are there. Every other text first sends what has
# been collected and then goes out itself.
.fn fn_801B0FAC, global
	lwz r5, SN_GPR+8*4(r31)                 # the program's r4: the length
	cmpwi r5, 0x0
	beq .L_text_return                      # nothing to send
	lis r3, lbl_8024AD24@h
	ori r3, r3, lbl_8024AD24@l
	lwz r3, 0x0(r3)
	cmpwi r3, 0x0
	beq .L_text_direct
	cmpwi r5, 0x1
	bne .L_text_direct
	lwz r3, SN_GPR+8*3(r31)                 # the program's r3: the text
	lbz r3, 0x0(r3)
	cmpwi r3, 0xa                           # line feed
	beq .L_text_direct
	cmpwi r3, 0xd                           # carriage return
	beq .L_text_direct
	lbz r5, SN_TEXT_COUNT(r31)              # collect the character
	add r4, r5, r31
	stb r3, SN_TEXT_BUF(r4)
	addi r5, r5, 0x1
	stb r5, SN_TEXT_COUNT(r31)
	cmpwi r5, SN_TEXT_BUF_SIZE
	bne .L_text_return
	addi r4, r31, SN_TEXT_BUF               # the buffer is full: send it
	bl fn_801B10AC
	li r5, 0x0
	stb r5, SN_TEXT_COUNT(r31)
	b .L_text_return
.L_text_direct:
	lbz r5, SN_TEXT_COUNT(r31)
	cmpwi r5, 0x0
	beq .L_text_nothing_collected
	addi r4, r31, SN_TEXT_BUF               # first what has been collected
	bl fn_801B10AC
	li r5, 0x0
	stb r5, SN_TEXT_COUNT(r31)
.L_text_nothing_collected:
	lwz r4, SN_GPR+8*3(r31)                 # then the program's text
	lwz r5, SN_GPR+8*4(r31)
	bl fn_801B10AC
.L_text_return:
	lwz r3, SN_SRR0(r31)
	addi r3, r3, 0x4
	stw r3, SN_SRR0(r31)                    # resume after the service word
	li r3, 0x0
	stw r3, SN_GPR+8*3(r31)                 # the program's r3 = 0
	b fn_801B0ED4
.endfn fn_801B0FAC

# -------------------------------------------------------------------------------------------------
# fn_801B105C: service word SN_SVC_FLUSH_TEXT, "send the collected text now".
#
# Does not return to its caller. fn_801B189C branches here when the program has stopped at a
# program exception and the word at the address where it stopped is SN_SVC_FLUSH_TEXT. No code
# that stores or contains that word was found in the stub or in libsn.
# In:   r31 = state block
# Out:  the program's resume address moved past the word, its registers untouched; leaves
#       through fn_801B0ED4.
.fn fn_801B105C, global
	lbz r5, SN_TEXT_COUNT(r31)
	cmpwi r5, 0x0
	beq .L_flush_return
	addi r4, r31, SN_TEXT_BUF
	bl fn_801B10AC
	li r5, 0x0
	stb r5, SN_TEXT_COUNT(r31)
.L_flush_return:
	lwz r3, SN_SRR0(r31)
	addi r3, r3, 0x4
	stw r3, SN_SRR0(r31)                    # resume after the service word
	b fn_801B0ED4
.endfn fn_801B105C

# -------------------------------------------------------------------------------------------------
# fn_801B1088: send a zero-terminated string to the host as a text packet.
#
# In:   r3 = address of the string, r31 = state block
# Uses: r28 (length), r29 (return address), r0, r3-r6 and whatever the write function changes.
#
# The stub's own messages come through here when SN_TEXT_TO_HOST is set; otherwise they go to
# OSReport. (Two messages always go to OSReport: see SN_TEXT_TO_HOST in sn_stub.inc.)
#
# Measures the string and runs on into fn_801B10AC, which sends it.
.fn fn_801B1088, global
	mr r5, r3
	lbz r0, 0x0(r5)
	cmpwi r0, 0x0
	beq .L_string_end
.L_string_next:
	lbzu r0, 0x1(r5)
	cmpwi r0, 0x0
	bne .L_string_next
.L_string_end:
	subf r5, r3, r5                         # r5 = length of the string
	mr r4, r3
	# runs on into fn_801B10AC
.endfn fn_801B1088

# -------------------------------------------------------------------------------------------------
# fn_801B10AC: send a text of known length to the host as a text packet.
#
# The second entry of the routine above: fn_801B1088 falls into it, and the two text services
# call it directly.
# In:   r4 = address of the text, r5 = its length, r31 = state block
# Uses: r28 (length), r29 (return address), r0, r3-r6 and whatever the write function changes.
#
# Copies the text into the packet buffer behind the header, puts SN_MSG_TEXT into the first
# byte of the header and the length into the length field, and writes header and text. The
# other five bytes of the header keep what the last packet left there. The result of the write
# is not looked at.
.fn fn_801B10AC, global
	addi r3, r31, SN_PKT_DATA
	mr r28, r5
	mflr r29
	bl fn_801B0340                          # copy r5 bytes from r4 to r3
	mr r4, r28
	addi r3, r31, SN_PKT
	li r6, SN_MSG_TEXT
	stb r6, 0x0(r3)                         # first byte of the header
	li r6, SN_PKT_LEN-SN_PKT
	sthbrx r4, r6, r3                       # length field
	addi r4, r4, SN_PKT_HDR_SIZE
	lwz r0, SN_COMM_WRITE(r31)
	mtlr r0
	blrl                                    # write(packet, length + 8)
	mtlr r29
	blr
.endfn fn_801B10AC

# -------------------------------------------------------------------------------------------------
# fn_801B10EC: put eight special-purpose registers of the program back from the register image.
#
# In:   r31 = state block
# Uses: r5 and the eight registers: HID2, HID1, HID0, DABR, CTR, XER, and SRR0 and SRR1 (which
#       rfi turns into the program's address and MSR).
#
# Only caller: fn_801B0ED4.
.fn fn_801B10EC, global
	lwz r5, SN_HID2(r31)
	mtspr HID2, r5
	lwz r5, SN_HID1(r31)
	mtspr HID1, r5
	lwz r5, SN_HID0(r31)
	mtspr HID0, r5
	lwz r5, SN_DABR(r31)
	mtspr DABR, r5
	lwz r5, SN_CTR(r31)
	mtctr r5
	lwz r5, SN_XER(r31)
	mtxer r5
	lwz r5, SN_SRR0(r31)
	mtsrr0 r5
	lwz r5, SN_SRR1(r31)
	mtsrr1 r5
	blr
.endfn fn_801B10EC
