# sn_stub.inc
#
# Constants shared by the assembly source files of SN Systems' debugger stub (sn_stub_1_... to
# sn_stub_6_...) and by sn_dsi_handler.s. Every name is defined once, here, with the evidence
# for its meaning. Include it after macros.inc:
#
#       .include "macros.inc"
#       .include "sn_stub.inc"
#
# Words used the same way in every file:
#   state block     the stub's variables, lbl_8030E2A0 in .bss. r31 holds its address in the
#                   routines of parts 1 to 5 that use it, and fields are written NAME(r31).
#                   (fn_801B076C and fn_801B1D74 load the address into r3 instead; the driver,
#                   part 6, uses r31 as an ordinary register.)
#   register image  the first part of the state block, where the interrupted program's
#                   registers are kept while the stub is in control.
#   host            the computer at the other end of the link, which sends the commands.
#   comms driver    the seven functions through which the stub reaches the host (SN_COMM_).
#   service word    a word that is not an instruction, executed by the program to ask the stub
#                   for something (SN_SVC_).
#
# Bit numbers: for processor registers and instruction words bit 0 is the most significant bit,
# as in the PowerPC manuals (HID2 bit 2, DSISR bit 9, SRR1 bits 10-15, the W field in bit 16 of
# an instruction). For hardware registers and for every other mask or argument bit 0 is the
# least significant bit, value 1 (bit 0 of SN_EXI2_CR, bit n of InitMetroTRK's mask).
#
# A number whose meaning the code does not show has no name here and stays a number in the
# source. docs/sn_debugger_stub.md lists those too.


# =================================================================================================
# The state block: offsets from r31 = lbl_8030E2A0
# =================================================================================================

# ---- Register image -----------------------------------------------------------------------------
# One slot of 8 bytes for every register; a 32-bit register is in the first word of its slot,
# except FPSCR.
# Evidence for each offset: the store of that very register in the exception entry
# (sn_stub_3_exceptions.s: fn_801B14B0, fn_801B12F0, lbl_801B17C8, fn_801B189C) or in
# fn_801B1CBC.
# Only these are loaded back into the processor on resume: SN_GPR, SN_CR, SN_LR (fn_801B0ED4),
# SN_HID2, SN_HID1, SN_HID0, SN_DABR, SN_CTR, SN_XER, SN_SRR0, SN_SRR1 (fn_801B10EC), SN_FPSCR,
# SN_PS, SN_GQR, SN_FPR (fn_801B1130; SN_PS and SN_GQR only when HID2 has paired singles
# enabled). No other slot is ever loaded back: what the host writes there does not reach the
# processor. (The stub itself reads SN_DAR and SN_DSISR, in fn_801B2010 and fn_801B189C.)
.set SN_GPR,              0x000    # r0-r31: rN at SN_GPR + 8*N
.set SN_FPR,              0x100    # f0-f31 as doubles: fN at SN_FPR + 8*N (stfd, lfd)
.set SN_FPSCR,            0x200    # FPSCR, as the double that mffs and stfd give: the register
                                   # is the low word, at SN_FPSCR + 4
.set SN_GQR,              0x208    # GQR0-GQR7: GQRn at SN_GQR + 8*n
.set SN_PS,               0x248    # f0-f31 as pairs of singles: fN at SN_PS + 8*N (psq_st, psq_l)
.set SN_XER,              0x348
.set SN_CTR,              0x350
.set SN_LR,               0x358
.set SN_CR,               0x360
.set SN_MSR,              0x368    # MSR as mfmsr read it inside the entry code; not the
                                   # program's MSR (that is SN_SRR1)
.set SN_SRR0,             0x370    # SRR0: the program's instruction address; where it resumes
.set SN_SRR1,             0x378    # SRR1: the program's MSR; what it resumes with
.set SN_HID0,             0x380
.set SN_HID1,             0x388
.set SN_HID2,             0x390
.set SN_IBAT,             0x398    # IBATnU at SN_IBAT + 16*n, IBATnL 8 bytes after it
.set SN_DBAT,             0x3d8    # DBATnU at SN_DBAT + 16*n, DBATnL 8 bytes after it
.set SN_SPRG,             0x418    # SPRG0-SPRG3: SPRGn at SN_SPRG + 8*n
.set SN_DAR,              0x438
.set SN_DSISR,            0x440
.set SN_EAR,              0x448
.set SN_DABR,             0x450    # data address breakpoint register
.set SN_TBL,              0x458    # what mfspr SN_SPR_TBL returned
.set SN_TBU,              0x460    # what mfspr SN_SPR_TBU returned
.set SN_L2CR,             0x468
.set SN_DEC,              0x470
.set SN_IABR,             0x478
.set SN_PMC1,             0x480
.set SN_PMC2,             0x488
.set SN_PMC3,             0x490
.set SN_PMC4,             0x498
.set SN_SIA,              0x4a0
.set SN_MMCR0,            0x4a8
.set SN_MMCR1,            0x4b0
.set SN_THRM1,            0x4b8
.set SN_THRM2,            0x4c0
.set SN_THRM3,            0x4c8
.set SN_ICTC,             0x4d0
.set SN_SDR1,             0x4d8
.set SN_PVR,              0x4e0
.set SN_DMA_U,            0x4e8
.set SN_DMA_L,            0x4f0
.set SN_WPAR,             0x4f8
.set SN_SR,               0x500    # SR0-SR15: SRn at SN_SR + 8*n
# The exception code: the vector's address / 0x100 (the vector code and fn_801B1C30, lbl_801B1C64
# hand it over, fn_801B189C stores it) or one of the two codes fn_801B189C makes up. See SN_EXC_.
.set SN_EXCEPTION,        0x580

# A byte in the second half of the PVR slot. fn_801B2010 is its only reader and nothing in the
# stub writes it: one bit for each byte of the 8-byte block that DABR watches (0x80 = the first
# byte); an access that touches only bytes whose bit is set does not stop the program.
.set SN_WATCH_IGNORE,     0x4e4

# ---- The comms driver ---------------------------------------------------------------------------
# Seven function pointers, copied by fn_801B051C from one of three tables in .data (lbl_8024AD30,
# lbl_8024AD4C, lbl_8024AD68). The order is that of the tables, which hold the SDK's
# EXI2_Init/EnableInterrupts/Poll/ReadN/WriteN/Reserve/Unreserve, the SDK's
# DBInitComm/DBInitInterrupts/DBQueryData/DBRead/DBWrite/DBOpen/DBClose and the stub's own
# fn_801B2700, fn_801B2854, fn_801B289C, fn_801B2924, fn_801B2AE0, fn_801B2C78, fn_801B2C7C.
# Each is called as: lwz r0, SN_COMM_x(r31); mtlr r0; blrl.
.set SN_COMM_TABLE,       0x694
.set SN_COMM_TABLE_SIZE,  0x1c
.set SN_COMM_INIT,        0x694    # init(r3 = address of SN_COMM_INPUT_PTR, r4 = callback)
.set SN_COMM_INIT_INT,    0x698    # switch the driver's interrupt on
.set SN_COMM_PEEK,        0x69c    # returns 0 for nothing; else the callers use it as a byte count
.set SN_COMM_READ,        0x6a0    # read(r3 = buffer, r4 = bytes): 0 when it worked
.set SN_COMM_WRITE,       0x6a4    # write(r3 = buffer, r4 = bytes): 0 when it worked
.set SN_COMM_OPEN,        0x6a8    # called once, right after init
.set SN_COMM_CLOSE,       0x6ac    # never called: no instruction uses this name
# A word the driver's init fills in through its first argument (DBInitComm stores the address of
# its input flag there). fn_801B051C clears it; the stub never reads it.
.set SN_COMM_INPUT_PTR,   0x6b0

# ---- The command loop and the way back to the program -------------------------------------------
# Both receive loops (fn_801B0780, fn_801B23B0) keep what SN_COMM_PEEK returned and the length
# they then ask SN_COMM_READ for. fn_801B0780 also takes the length off the first word
# afterwards. Neither word is used for anything else.
.set SN_RX_PENDING,       0x6b4
.set SN_RX_LENGTH,        0x6b8
# What the command loop does after a command: not 0, it returns to the program (fn_801B0ED4);
# when it is 0, it waits for the next command, so the program stays stopped. Set by the comms
# callback fn_801B03C8 and by SN_SVC_POLL; cleared by fn_801B189C when the program stops, by
# command 0x06, by fn_801B0ED4 and at start-up. Command 0x08 sends it to the host.
.set SN_RESUME,           0x6bc
# Set by fn_801B03C8 when the instruction it is about to single-step is `mfmsr rD`: the
# instruction's address (0 = none pending) and 8*D, the offset of rD's slot. The trace path of
# fn_801B189C uses them to clear the trace bits in the value the instruction read.
.set SN_MFMSR_ADDR,       0x6c0
.set SN_MFMSR_SLOT,       0x6c4
# What SN_MI_PROT_TYPE held when the stub was entered (fn_801B189C); fn_801B0ED4 writes it back.
.set SN_SAVED_MI_PROT,    0x6c8
.set SN_MODE,             0x6cc    # argument of fn_801B051C: one of the SN_MODE_ values
# Set by fn_801B051C: 1 in SN_MODE_OWN, else 0. The command loop (fn_801B0780), the error exit
# (fn_801B086C), the exception handler (fn_801B189C), InitMetroTRK's fatal error and the
# file-server loop (fn_801B23B0) call OSReport when this is 0 and fn_801B1088, which sends the
# text to the host, when it is not. "Int mode enabled" (EnableMetroTRKInterrupts) and the
# message of fn_801B2674 always go to OSReport.
.set SN_TEXT_TO_HOST,     0x6d0
# Characters collected by SN_SVC_TEXT (fn_801B0FAC) until they are sent as one text packet.
.set SN_TEXT_COUNT,       0x6d8    # byte: how many are waiting
.set SN_TEXT_BUF,         0x6d9    # the characters
.set SN_TEXT_BUF_SIZE,    0x10     # how many are collected before they are sent
# Set to 1 while fn_801B0340 copies. A DSI exception taken meanwhile resumes at fn_801B03B8 (the
# test is at lbl_801B1C64), so a bad address ends the copy instead of stopping the stub.
.set SN_COPY_ACTIVE,      0x6ec
# Set by fn_801B189C when it lets an instruction run once with DABR off (single step); the trace
# exception that follows puts DABR back.
.set SN_DABR_STEP,        0x6f0    # not 0: such a step is under way
.set SN_DABR_HELD,        0x6f4    # the DABR value to put back

# ---- The packet buffer --------------------------------------------------------------------------
# A packet is a header of 8 bytes and its data. The handlers read and write the 16-bit and 32-bit
# header fields with byte-reversing instructions (lhbrx, lwbrx, sthbrx, stwbrx), so they are
# little-endian. Replies and the stub's own packets are built in the same buffer.
.set SN_PKT,              0x700    # header, byte 0: command number
.set SN_PKT_ARG,          0x701    # header, byte 1: argument (only command 0x13 reads it)
.set SN_PKT_LEN,          0x702    # header, 16 bits: number of bytes of data
.set SN_PKT_ADDR,         0x704    # header, 32 bits: address or offset in most commands (the
                                   # reply to 0x08 carries the word at 0x6d4 here; 0x11 reads
                                   # its top byte and its low 16 bits separately)
.set SN_PKT_DATA,         0x708    # data
.set SN_PKT_HDR_SIZE,     8
.set SN_PKT_MAX_DATA,     0x8000   # most data the read-memory command returns (fn_801B0A04)
.set SN_PKT_MAX,          0x8008   # most that is read at once: header + SN_PKT_MAX_DATA


# =================================================================================================
# Numbers of the stub's own making
# =================================================================================================

# ---- Values of SN_MODE --------------------------------------------------------------------------
# __start passes the debug flag of the disc's BI2 block (word 0xC) when it is 2 or more. The
# three compares in fn_801B051C choose the driver table by it.
.set SN_MODE_EXI2,        2        # the SDK's EXI2_ functions (which do nothing in this game)
.set SN_MODE_DB,          3        # the SDK's DB functions (src/OdemuExi2/DebuggerDriver.c)
.set SN_MODE_OWN,         4        # the stub's own driver, sn_stub_6_exi2_driver.s

# ---- Commands -----------------------------------------------------------------------------------
# The first byte of a packet indexes a table of 20 handlers: lbl_8024ADA0 for the command loop
# fn_801B0780, lbl_8024AEBC while a file-server call waits in fn_801B23B0. The tables are data,
# so the code compares the byte with nothing but the count. The numbers, as the two tables and
# the packets in .data show them (a number not listed is fn_801B0894, a lone blr):
#   from the host (lbl_8024ADA0; what each handler does is listed in sn_stub_2_commands.s):
#     fn_801B08D8 0x01    fn_801B0898 0x06    lbl_801B0EA4 0x0E   fn_801B0D34 0x11
#     fn_801B0918 0x02    fn_801B0AF4 0x08    fn_801B0D04 0x0F    fn_801B0D88 0x12
#     fn_801B0968 0x03    fn_801B0B3C 0x0B    fn_801B0D20 0x10    fn_801B0E4C 0x13
#     fn_801B0A04 0x04    fn_801B0BDC 0x0C
#     fn_801B0ED4 0x05
#   from the host while a file-server call waits (lbl_8024AEBC): the same handlers for
#     commands 0x03, 0x04 and 0x0F, and three inside fn_801B23B0 for 0x06, 0x0A and 0x10
#   sent by the stub: 0x07 (lbl_8024ADF0: the program has stopped), 0x09 (lbl_8024AF20: a
#     file-server request) and SN_MSG_TEXT.
.set SN_CMD_COUNT,        0x14     # cmplwi against the command byte in both receive loops
.set SN_MSG_TEXT,         0x0d     # first byte of a text packet (fn_801B1088)
.set SN_UNREADABLE_FILL,  0xaa     # fn_801B0A04 fills its reply with it when the read faulted
.set SN_LIST_MAX,         0x40     # most records fn_801B0B3C and fn_801B0BDC put in a reply

# ---- Exception codes (SN_EXCEPTION; r8 on entry to fn_801B189C) ---------------------------------
.set SN_EXC_DSI,          0x03     # vector 0x300
.set SN_EXC_ISI,          0x04     # vector 0x400 (the number alone says so: see fn_801B1C30)
.set SN_EXC_PROGRAM,      0x07     # vector 0x700
.set SN_EXC_TRACE,        0x0d     # vector 0xD00
.set SN_EXC_PAUSE,        0x1e     # no vector: stored by fn_801B189C for SN_SVC_PAUSE
.set SN_EXC_DATA_BREAK,   0x1f     # no vector: stored by fn_801B189C for a DABR match that
                                   # fn_801B2010 does not dismiss

# ---- Service words ------------------------------------------------------------------------------
# Executing one raises a program exception (the words have primary opcode 0, which is no
# instruction); fn_801B189C reads the word at the faulting address and acts on it.
.set SN_SVC_PAUSE,        0x01     # stop in the stub and print "snPause() : Stopped.\n".
                                   # fn_801B051C stores it into PPCHalt
.set SN_SVC_POLL,         0x02     # serve one command if the host has sent something
.set SN_SVC_TEXT,         0x03     # fn_801B0FAC: send r4 bytes at r3 to the host as text.
                                   # fn_801B051C stores it over the start of WriteUARTN
.set SN_SVC_FLUSH_TEXT,   0x04     # fn_801B105C: send the text fn_801B0FAC is still holding
.set SN_SVC_FILE,         0x10     # SN_SVC_FILE + n: file-server call n (fn_801B23B0).
                                   # fn_801B25B0 stores them into the entries at fn_801B26A0
.set SN_FS_CALLS,         12       # file-server calls: n = 0..11 (the twelve entries)
.set SN_FS_HOST_CALLS,    7        # calls 0..6 are passed to the host (cmpwi; bge in
                                   # fn_801B23B0); 7..11 are served by C functions of libsn and
                                   # accepted in SN_MODE_OWN only
.set SN_FS_REQ_DATA_SIZE, 0x10     # data bytes of the request packet lbl_8024AF20
.set SN_FS_REQ_SIZE,      SN_PKT_HDR_SIZE+SN_FS_REQ_DATA_SIZE

# ---- Arguments of the stub's InitMetroTRK -------------------------------------------------------
# r3: the exception vectors to take over, bit n for the vector at 0x100 * (n + 1) (its loop at
# .L_init_vector_loop). r4: the same exceptions in the OS's numbering; it stores r4 at
# SN_DB_EXCEPTION_MASK, which the OS tests in __DBIsExceptionMarked.
.set SN_HOOK_VECTORS,     0x00041040   # vectors 0x700 program, 0xD00 trace, 0x1300 breakpoint
.set SN_HOOK_OS_MASK,     0x1440       # OS exceptions 6 program, 10 trace, 12 breakpoint
# Added when the word in .data is not 0 (all three are 1); the bit is the same in both masks.
.set SN_HOOK_DSI,         0x4      # vector 0x300, OS exception 2: lbl_8024AD1C
.set SN_HOOK_ISI,         0x8      # vector 0x400, OS exception 3: lbl_8024AD18
.set SN_HOOK_ALIGNMENT,   0x20     # vector 0x600, OS exception 5: lbl_8024AD20

# ---- The code InitMetroTRK copies to the vectors (it stands in sn_stub_3_exceptions.s) ----------
.set SN_VECTOR_CODE_SIZE,    0x54   # bytes of the common vector code lbl_801B16C4, which ends
                                    # at lbl_801B1718
.set SN_PROGRAM_CODE_SIZE,   0xb0   # bytes of the program vector code at lbl_801B1718
.set SN_PROGRAM_CODE_BRANCH, 0x5c   # offset in it of the branch to the saved OS vector code
.set SN_OS_VECTOR_COPY_SIZE, 0x104  # bytes of the OS's vector kept at lbl_803169A4 + 4

# ---- Low memory used by the vector code ---------------------------------------------------------
# Absolute addresses, written while address translation is off and read back by lbl_801B17C8.
# They are used as SN_LOMEM_x(0): a base of 0 means no base register, not r0.
.set SN_LOMEM_VECTOR,     0xde8    # an address inside the vector that ran: 0x00000n38
                                   # (0x00000794 for the program exception)
.set SN_LOMEM_LR,         0xdec    # the program's LR
.set SN_LOMEM_SRR1,       0xdf0    # SRR1
.set SN_LOMEM_SRR0,       0xdf4    # SRR0
.set SN_LOMEM_R31,        0xdf8    # the program's r31


# =================================================================================================
# The link to the host of the stub's own driver (sn_stub_6_exi2_driver.s)
# =================================================================================================
# First byte the driver writes after the first ready handshake of a transaction; the names are
# taken from what follows each.
.set SN_LINK_CMD_HELLO,      0x0   # then 0, 4, 0x80, 0; answered with SN_LINK_MAGIC and a count
.set SN_LINK_CMD_PEEK,       0x1   # answered with one word (see SN_COMM_PEEK)
.set SN_LINK_CMD_READ,       0x2   # the data follows
.set SN_LINK_CMD_WRITE,      0x3   # then the length in two bytes, then the data
.set SN_LINK_MAGIC,          0x534e444c   # "SNDL": compared with the first answer word in fn_801B2700
.set SN_LINK_WRITE_SHIFT,    9     # writes go in blocks of 1 << 9 bytes (srwi in fn_801B2AE0)
.set SN_LINK_WRITE_BLOCK,    0x200
.set SN_LINK_RESELECT_DELAY, 0x6   # rounds of the empty loop between deselect and select
.set SN_LINK_END_DELAY,      0xf   # rounds of the empty loop before the last deselect
# The four words fn_801B2700 leaves in lbl_80316AE0 and fn_801B2924 reads (offsets in it).
.set SN_RDBLK_SHIFT,         0x0   # n, the second word of the answer to SN_LINK_CMD_HELLO
.set SN_RDBLK_SIZE,          0x4   # 1 << n: bytes in one DMA block of a read
.set SN_RDBLK_MASK,          0x8   # (1 << n) - 1
.set SN_RDBLK_WORDMASK,      0xc   # ((1 << n) - 1) & ~3


# =================================================================================================
# The processor
# =================================================================================================
# MSR bits (PowerPC architecture).
.set SN_MSR_FP,           0x2000   # floating point available
.set SN_MSR_FE,           0x0900   # FE0 | FE1: floating-point exception modes
.set SN_MSR_SE,           0x0400   # single-step trace: trace exception after one instruction
.set SN_MSR_SE_BE,        0x0600   # single-step trace | branch trace
.set SN_MSR_IR_DR,        0x0030   # instruction and data address translation
.set SN_MSR_DR,           0x0010   # data address translation
# Special-purpose register numbers that macros.inc does not name.
.set SN_SPR_TBL,          284      # the architecture's number for writing the time base, lower
.set SN_SPR_TBU,          285      # ... and upper word; the stub reads them with mfspr
# HID2 and the locked cache.
.set SN_HID2_LCE,         0x10000000   # locked cache enable (one of the bits the SDK's LCEnable
                                       # sets: it ORs 0x100F0000 into HID2)
.set SN_LC_BASE,          0xE0000000   # first address of the locked cache
.set SN_LC_LAST,          0xE0003FFF   # last address of the locked cache
# Instruction words the stub writes into code or looks for.
.set SN_OP_MFMSR,         0x7c0000a6   # mfmsr r0; the register number is in bits 6-10
.set SN_OP_BLR,           0x4e800020   # blr
.set SN_OP_NOP,           0x60000000   # nop
.set SN_OP_B,             0x48000000   # b, displacement 0
.set SN_OP_LI_R3,         0x38600000   # li r3, 0; add the number to load


# =================================================================================================
# Hardware registers (public GameCube register map)
# =================================================================================================
# A register is named by its full address and reached with `lis rX, NAME@h` and `NAME@l(rX)`.
# Where one lis serves several registers it is written `lis rX, SN_HW_BASE@h`.
.set SN_HW_BASE,          0xCC000000
.set SN_VI_DCR,           0xCC002002   # video interface, 16 bits: the SDK's __VIRegs[1]
.set SN_PI_INTSR,         0xCC003000   # processor interface: interrupt cause
.set SN_PI_INTMSK,        0xCC003004   # processor interface: interrupt mask
.set SN_PI_RESET,         0xCC003024   # processor interface: the register the SDK's Reset writes
.set SN_PI_INT_DEBUG,     0x1000       # cause bit of the debug interrupt (the SDK's DBGHandler
                                       # writes the same value to SN_PI_INTSR)
# Memory interface, 16 bits: the SDK's __MEMRegs[8], two bits of access rights for each of the
# four protected ranges (OSProtectRange in src/dolphin/os/OSMemory.c).
.set SN_MI_PROT_TYPE,     0xCC004010
.set SN_MI_PROT_ALLOW_ALL, 0xff        # what OSMemory.c writes to allow everything

# DVD interface. The code keeps SN_DI_BASE in a register, so the registers are offsets from it.
.set SN_DI_BASE,          0xCC006000
.set SN_DISR,             0x00     # status
.set SN_DICMDBUF0,        0x08     # command buffers
.set SN_DICMDBUF1,        0x0c
.set SN_DICMDBUF2,        0x10
.set SN_DIMAR,            0x14     # address of the DMA transfer
.set SN_DILENGTH,         0x18     # length of the DMA transfer
.set SN_DICR,             0x1c     # control
.set SN_DISR_INTS,        0x14     # status bits 0x10 and 0x04 (in the map: transfer complete
                                   # and device error interrupts)
.set SN_DI_CMD_INQUIRY,   0x12000000   # the command word the SDK's DVDLowInquiry sends
.set SN_DI_INQUIRY_SIZE,  0x20     # bytes the drive returns for it (dvdlow.c)
.set SN_DICR_START_DMA,   3        # control value that starts a DMA transfer (dvdlow.c)

# EXI channel 2. The SDK's DebuggerDriver.c uses __EXIRegs[10], [13] and [14] the same way.
.set SN_EXI2_CSR,         0xCC006828   # status, clock and chip select
.set SN_EXI2_MAR,         0xCC00682C   # DMA address
.set SN_EXI2_LENGTH,      0xCC006830   # DMA length
.set SN_EXI2_CR,          0xCC006834   # control; bit 0 starts a transfer and reads 1 until it is done
.set SN_EXI2_DATA,        0xCC006838   # immediate data, first byte in the top 8 bits
# Values for SN_EXI2_CSR.
.set SN_EXI_CSR_KEEP,     0x5      # the two bits the select and deselect helpers (fn_801B2CD4,
                                   # fn_801B2CEC, fn_801B2D00) keep of the old value (the
                                   # interrupt masks in the map); everything else is cleared
.set SN_EXI_CSR_SELECT,   0xd0     # 0x80 selects device 0, 5 << 4 is the clock (the SDK's
                                   # DBGEXISelect writes 0x80 | v << 4)
.set SN_EXI_CSR_TCINT_ON, 0xc      # bit 2 enables, bit 3 acknowledges the transfer-complete
                                   # interrupt (in the map)
# Values for SN_EXI2_CR: 1 starts, 2 is DMA, 4 is write, (bytes - 1) << 4 (the SDK's DBGEXIImm
# writes 1 | write << 2 | (bytes - 1) << 4).
.set SN_EXI_CR_READ_BYTE,  0x1
.set SN_EXI_CR_WRITE_BYTE, 0x5
.set SN_EXI_CR_READ_WORD,  0x31
.set SN_EXI_CR_WRITE_WORD, 0x35
.set SN_EXI_CR_DMA_READ,   0x3
.set SN_EXI_CR_DMA_WRITE,  0x7


# =================================================================================================
# Nintendo's SDK
# =================================================================================================
# ---- OS data in low memory, by full address (include/dolphin/os/, src/dolphin/os/OS.c) ----------
.set SN_OS_MEM_SIZE,      0x80000028   # boot info: memory size
.set SN_OS_CONSOLE_TYPE,  0x8000002C   # boot info: console type. No instruction uses this name:
                                       # fn_801B0D88 reaches the word with lwzu from
                                       # SN_OS_MEM_SIZE-4
.set SN_DB_PRESENT,       0x80000040   # DBInterface.bPresent (include/dolphin/db/db.h)
.set SN_DB_EXCEPTION_MASK, 0x80000044  # DBInterface.exceptionMask
.set SN_OS_CURRENT_CTX,   0x800000D4   # __OSCurrentContext (OSContext.c)
.set SN_OS_FPU_CTX,       0x800000D8   # __OSFPUContext
.set SN_OS_THREAD_QUEUE,  0x800000DC   # head of the queue of active threads (OSThread.h)
.set SN_OS_BI2_PTR,       0x800000F4   # address of the BI2 block (OS_BI2_DEBUG_ADDRESS in OS.c)
.set SN_OS_MODULE_LIST,   0x800030C8   # head of the list of relocatable modules (OSLink.h)

# ---- Exception vectors (__OSExceptionLocations in OS.c) -----------------------------------------
.set SN_VEC_FIRST,        0x80000100
.set SN_VEC_DSI,          0x80000300
.set SN_VEC_EXTERNAL,     0x80000500
.set SN_VEC_PROGRAM,      0x80000700
.set SN_VEC_SPACING,      0x100        # from one vector to the next
.set SN_VEC_AREA_SIZE,    0x2000       # what InitMetroTRK flushes: 32 vectors
# The OS's own exception numbers (OSExceptionVector in OS.c loads them with li r3, n).
.set SN_OSEXC_EXTERNAL,   4
.set SN_OSEXC_PROGRAM,    6

# ---- Interrupts (include/dolphin/os/OSInterrupt.h) ----------------------------------------------
.set SN_OS_INTR_PI_DEBUG, 0x19         # OS_INTR_PI_DEBUG
.set SN_OS_MASK_PI_DEBUG, 0x40         # OS_INTERRUPTMASK(OS_INTR_PI_DEBUG)
.set SN_OS_MASK_EXI2,     0x18000      # OS_INTERRUPTMASK_EXI_2: interrupts 15 and 16

# ---- OSContext (include/dolphin/os/OSContext.h) -------------------------------------------------
.set SN_CTX_GPR,          0x000    # u32 gpr[32]: rN at SN_CTX_GPR + 4*N
.set SN_CTX_CR,           0x080
.set SN_CTX_LR,           0x084
.set SN_CTX_CTR,          0x088
.set SN_CTX_XER,          0x08c
.set SN_CTX_FPR,          0x090    # f64 fpr[32]: fN at SN_CTX_FPR + 8*N
.set SN_CTX_FPSCR,        0x190    # FPSCR stored as a double; the register is its low word
.set SN_CTX_SRR0,         0x198    # where the interrupted code continues
.set SN_CTX_SRR1,         0x19c    # the MSR it continues with
.set SN_CTX_STATE,        0x1a2    # u16 state
.set SN_CTX_STATE_FPSAVED, 0x1     # OS_CONTEXT_STATE_FPSAVED: the context holds the
                                   # floating-point registers
.set SN_CTX_GQR,          0x1a4    # u32 gqr[8]: GQRn at SN_CTX_GQR + 4*n
.set SN_CTX_PSF,          0x1c8    # f64 psf[32]: second halves of the paired singles

# ---- OSModuleInfo (include/dolphin/os/OSLink.h), read by fn_801B0B3C ----------------------------
.set SN_MODULE_ID,        0x00     # id
.set SN_MODULE_NEXT,      0x04     # link.next
.set SN_MODULE_NAME_OFF,  0x14     # nameOffset
.set SN_MODULE_NAME_SIZE, 0x18     # nameSize

# ---- OSThread and OSMutex (include/dolphin/os/OSThread.h), read by fn_801B0BDC ------------------
.set SN_THREAD_STATE,     0x2c8    # state (16 bits) and attributes (16 bits)
.set SN_THREAD_SUSPEND,   0x2cc    # suspend count
.set SN_THREAD_PRIORITY,  0x2d0    # effective priority
.set SN_THREAD_BASE_PRIO, 0x2d4    # base priority
.set SN_THREAD_EXIT_VAL,  0x2d8    # exit value
.set SN_THREAD_NEXT,      0x2e0    # link.next
.set SN_THREAD_JOIN_HEAD, 0x2e8    # join queue: head
.set SN_THREAD_MUTEX,     0x2f0    # mutex
.set SN_THREAD_OWNED_HEAD, 0x2f4   # mutexes it owns: head
.set SN_THREAD_ACTIVE_NEXT, 0x2fc  # link in the queue of active threads: next
.set SN_MUTEX_NEXT,       0x10     # OSMutex.link.next
