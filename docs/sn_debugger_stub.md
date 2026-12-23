# SN Systems' debugger stub in Viewtiful Joe (GVJE08)

`src/libsn/` holds assembly source for the parts of libsn that were written in assembly: the debugger stub at
0x801B0340..0x801B3124, libsn's DSI handler at 0x801B3C64, and seven one-instruction thunks at 0x801B316C
that apparently belong to libsn too (the data word after its version number holds the address of one of
them). Every file assembles to the original bytes.

Statements below are read from the code unless they say "apparently" or "inferred". Section 12 lists what is
not explained.

## 1. Files

| File | Addresses | Bytes | What it holds |
| --- | --- | --- | --- |
| `include/sn_stub.inc` | | | every `SN_` constant, with its evidence |
| `sn_stub_1_start.s` | 0x801B0340..0x801B0898 | 1368 | fault-tolerant copy, comms callback, start-up, command loop |
| `sn_stub_2_commands.s` | 0x801B0898..0x801B1130 | 2200 | command handlers, resume, text for the host |
| `sn_stub_3_exceptions.s` | 0x801B1130..0x801B1A9C | 2412 | register save and restore, vector code, exception handler |
| `sn_stub_4_vectors.s` | 0x801B1A9C..0x801B23A8 | 2316 | InitMetroTRK, DSI and ISI entries, FPU context helpers, data-breakpoint filter |
| `sn_stub_5_file_server.s` | 0x801B23B0..0x801B2700 | 848 | file-server calls |
| `sn_stub_6_exi2_driver.s` | 0x801B2700..0x801B3124 | 2596 | the stub's own comms driver (EXI channel 2) |
| `sn_cw_int64_thunks.s` | 0x801B316C..0x801B3188 | 28 | CodeWarrior's names for the 64-bit helpers |
| `sn_dsi_handler.s` | 0x801B3C64..0x801B3D18 | 180 | libsn's DSI handler for the OS |

The six `sn_stub_` files cover 0x801B0340..0x801B3124 without an overlap. The only bytes of that range in no
file are the eight zero bytes at 0x801B23A8..0x801B23B0, between parts 4 and 5: apparently alignment padding
(section 11), which the project's build keeps as a generated unit of its own. 0x801B3124..0x801B316C between
the stub and the thunks is compiled code (`__cvt_fp2unsigned`).

The files are the `libsn` library in `configure.py`. They are assembled with the project's assembler and linked
like every other unit, so the `main.dol` hash is the proof that they are right.

The boundaries at 0x801B23B0 and 0x801B2700 are apparently boundaries of the original source (section 11);
those at 0x801B0898, 0x801B1130 and 0x801B1A9C are only for size.

## 2. What the stub is

The target side of SN Systems' ProDG debugger. It is linked into the game from libsn and does nothing unless
the disc's BI2 block has a debug flag of 2 or more. When it is active it

- takes over exception vectors, so that program exceptions, trace exceptions, breakpoints and (optionally) DSI,
  ISI and alignment exceptions arrive in the stub;
- saves the program's whole processor state in one block of memory (the *state block*) and then serves
  commands from the host: read and write that block and memory, list threads and modules, resume, reset;
- gives the program a few services of its own, reached by executing words that are not instructions (*service
  words*): stop here, text output to the host, and calls to a file server on the host.

Conventions of its code:

- `r31` holds the address of the state block, `lbl_8030E2A0`, in the routines of parts 1 to 5 that use the
  state block (fn_801B076C and fn_801B1D74 load the address into `r3` instead); the driver (part 6) uses
  `r31` as an ordinary saved register. fn_801B03C8, EnableMetroTRKInterrupts and fn_801B051C make a stack
  frame, save `r31` and load the address themselves; InitMetroTRK makes a frame but expects its caller to
  have set `r31`.
- Inner routines keep their return address in `r30` (`mflr r30` ... `mtlr r30; blr`). While the stub is in
  control all registers of the program are in the state block, so the stub uses any register freely.
- The stub has a stack of its own that ends at `lbl_8030E280`, 0x20 bytes below the state block.
- Most addresses and 32-bit constants are built with `lis` + `ori`, also where the upper half is 0.

Bit numbers in this text and in the source: for processor registers and instruction words bit 0 is the most
significant bit, as in the PowerPC manuals; for hardware registers and for every other mask or argument bit
0 is the least significant bit (value 1).

## 3. How it is entered

### Start-up

1. `__start` reads the BI2 block's address from 0x800000F4. If the debug flag (word 0xC of the block) is 2 or
   more it calls **fn_801B051C** with the flag in r3, before `DBInit` and `OSInit`.
2. fn_801B051C stores the flag as the *mode* (2, 3 or 4), copies the comms driver table for that mode into the
   state block, calls the driver's init and open functions, calls **InitMetroTRK** (the stub's own routine
   under the name the SDK expects), and patches the program:
   - in mode 4 only: `WriteUARTN` becomes service word 3 + `blr`, `InitializeUART` becomes `li r3, 0; blr`;
   - `PPCHalt`'s fourth instruction becomes service word 1, if `PPCHalt` is the five instructions expected;
   - fn_801B25B0 stores service words 0x10..0x1B into the twelve file-server entries at fn_801B26A0.
3. InitMetroTRK copies the stub's vector code to the vectors asked for (always 0x700, 0xD00, 0x1300; with the
   three option words in `.data` at their value 1 also 0x400 and 0x600), writes `nop; b fn_801B1C48` on the DSI
   vector 0x300, puts special code on the program vector 0x700, keeps a patched copy of the OS's vector code
   for floating-point exceptions, and stores the mask of taken exceptions in the SDK's `DBInterface`.
   In mode 4 libsn's fn_801B3F8C may clear the DSI option before that (section 9), and the DSI vector is then
   left to the OS.
4. `OSInit` calls **EnableMetroTRKInterrupts** (the second name the SDK expects) when the debug flag is 2 or
   more. It calls the driver's interrupt-enable function and, in mode 4, libsn's fn_801B3A44 and fn_801B3FAC.
5. Back in `__start`, when the stub was started, the game prints "<< libsn version %d >>" and "Waiting for SN
   Debugger...", then continues through an `rfi` with MSR bit 0x200 (branch trace) set. The next branch is
   the call of `main`, so a trace exception brings the program into the stub at `main`'s first instruction:
   the stub sends the stop packet and waits for commands. (This step is in `__start`, `src/libsn/crt0_start.s`.)

### Exceptions

- **Vector code.** The copied code (`lbl_801B16C4`, and `lbl_801B1718` for the program vector) runs with
  address translation off. It stores the program's r31, LR, SRR0, SRR1 and its own address in low memory
  (0xDE8..0xDF8) and continues by `rfi` at `lbl_801B17C8` with translation on. That code saves r0-r30,
  CR, the special-purpose registers (fn_801B14B0) and the floating-point state (fn_801B12F0), switches to the
  stub's stack and runs on into the exception handler **fn_801B189C** with the exception code (vector /
  0x100) in r8.
- **Program vector.** Before the above, a floating-point enabled exception (SRR1 bits 10-15 = 010000) is handed
  to the OS's own vector code when the word at `lbl_8024AD24+4` is 0 (its value in `.data`).
- **DSI vector.** `b fn_801B1C48`, then `lbl_801B1C64`: a fault inside the stub's own copy routine
  (fn_801B0340, flag `SN_COPY_ACTIVE`) resumes at fn_801B03B8, which makes the copy return 0; any other fault
  goes through fn_801B1CBC (the same saving as `lbl_801B17C8`) to fn_801B189C with code 3.
  When libsn has installed its own DSI handler with the OS (section 9), faults that are not its data
  breakpoint come from `sn_dsi_handler.s` to fn_801B1C48 as well.
- **fn_801B189C** sets r2 and r13 for compiled code, completes the register image, saves the memory
  protection register 0xCC004010 and opens it (0xFF), clears DABR, and then decides:
  - trace exception: end of a step over a data breakpoint (resume at once), or end of a step arranged by the
    comms callback, or a plain stop;
  - program exception: service word (section 7) or stop;
  - DSI with a DABR match: fn_801B2010 decides whether the access counts; if not, the instruction is stepped
    with DABR off and the program goes on, else the program stops with code 0x1F;
  - anything else: stop.
  A stop means: `SN_RESUME` = 0, the stop packet (07 00 00 00 00 00 00 00) is sent, and the command loop
  **fn_801B0780** runs until a command resumes the program.

### While the program runs

- **Comms interrupt.** The driver's interrupt handler calls **fn_801B03C8**. Unless the stub is already in
  control (`lbl_8024AD10`) or libsn's block transfer is under way (`lbl_8024AFD0`, section 9), it sets the
  single-step bit in the interrupted code's MSR and `SN_RESUME` = 1. The trace exception that follows brings
  the program into the command loop, which serves one command and resumes.
- **Service words** executed by the program (section 7).

### Leaving

**fn_801B0ED4** puts back what the stub restores (fn_801B10EC: HID2, HID1, HID0, DABR, CTR, XER, SRR0, SRR1;
fn_801B1130: the floating-point state; CR, LR, the memory protection register, r0-r31) and ends in `rfi`.
The other saved registers (BATs, segment registers, SPRG, DEC, IABR, L2CR, PMC, MMCR, THRM, ...) are not
written back: what the host changes in their slots never reaches the processor.

## 4. The state block (`lbl_8030E2A0`)

Offsets from r31. Names are those of `sn_stub.inc`. "Sure" means the code shows it directly.

### Register image

Every register has a slot of 8 bytes; a 32-bit register is in the first word, except FPSCR.

On resume only these slots are loaded back into the processor: `SN_GPR`, `SN_CR`, `SN_LR` (fn_801B0ED4),
`SN_HID2`, `SN_HID1`, `SN_HID0`, `SN_DABR`, `SN_CTR`, `SN_XER`, `SN_SRR0`, `SN_SRR1` (fn_801B10EC),
`SN_FPSCR`, `SN_FPR` and, when HID2 has paired singles enabled, `SN_PS` and `SN_GQR` (fn_801B1130). Every
other slot is stored on entry and never loaded back: a value the host writes there does not reach the
processor. (The stub itself reads `SN_DAR` and `SN_DSISR`.)

| Offset | Name | Contents |
| --- | --- | --- |
| 0x000 | `SN_GPR` | r0-r31, rN at 8*N |
| 0x100 | `SN_FPR` | f0-f31 as doubles |
| 0x200 | `SN_FPSCR` | FPSCR as the double that `mffs` and `stfd` give: the register is the low word, at 0x204 |
| 0x208 | `SN_GQR` | GQR0-GQR7 |
| 0x248 | `SN_PS` | f0-f31 as pairs of singles |
| 0x348, 0x350, 0x358, 0x360 | `SN_XER`, `SN_CTR`, `SN_LR`, `SN_CR` | |
| 0x368 | `SN_MSR` | MSR as it was inside the entry code; not the program's MSR (that is `SN_SRR1`) |
| 0x370 | `SN_SRR0` | the program's instruction address; where it resumes |
| 0x378 | `SN_SRR1` | the program's MSR; what it resumes with |
| 0x380, 0x388, 0x390 | `SN_HID0`, `SN_HID1`, `SN_HID2` | |
| 0x398 | `SN_IBAT` | IBAT0U, IBAT0L ... IBAT3L |
| 0x3D8 | `SN_DBAT` | DBAT0U, DBAT0L ... DBAT3L |
| 0x418 | `SN_SPRG` | SPRG0-SPRG3. After a program exception slots 0 and 1 hold the program's CR and XER, after a DSI entry all four hold the entry's scratch values |
| 0x438, 0x440, 0x448, 0x450 | `SN_DAR`, `SN_DSISR`, `SN_EAR`, `SN_DABR` | |
| 0x458, 0x460 | `SN_TBL`, `SN_TBU` | what `mfspr` 284 and 285 returned |
| 0x468, 0x470, 0x478 | `SN_L2CR`, `SN_DEC`, `SN_IABR` | |
| 0x480..0x498 | `SN_PMC1`..`SN_PMC4` | |
| 0x4A0, 0x4A8, 0x4B0 | `SN_SIA`, `SN_MMCR0`, `SN_MMCR1` | |
| 0x4B8..0x4C8 | `SN_THRM1`..`SN_THRM3` | |
| 0x4D0, 0x4D8, 0x4E0 | `SN_ICTC`, `SN_SDR1`, `SN_PVR` | |
| 0x4E4 | `SN_WATCH_IGNORE` | one byte in the second half of the PVR slot: which bytes of the block watched by DABR may be touched without a stop. Read by fn_801B2010; nothing in the stub writes it (apparently the host does, with command 0x01) |
| 0x4E8, 0x4F0, 0x4F8 | `SN_DMA_U`, `SN_DMA_L`, `SN_WPAR` | |
| 0x500 | `SN_SR` | SR0-SR15 |
| 0x580 | `SN_EXCEPTION` | exception code: vector / 0x100, or 0x1E (stopped by service word 1) or 0x1F (data breakpoint) |

### Other fields

| Offset | Size | Name | Contents | How sure |
| --- | --- | --- | --- | --- |
| 0x688, 0x68C, 0x690 | 3 words | (none) | cleared by fn_801B051C; no other use | unknown |
| 0x694 | 7 pointers | `SN_COMM_TABLE` | the comms driver: init, init interrupts, peek, read, write, open, close | sure |
| 0x6B0 | word | `SN_COMM_INPUT_PTR` | filled in by the driver's init through its first argument; never read | sure of the use |
| 0x6B4 | word | `SN_RX_PENDING` | what peek returned (less what was read, in the command loop); not used otherwise | sure |
| 0x6B8 | word | `SN_RX_LENGTH` | length of the current read, at most 0x8008 | sure |
| 0x6BC | word | `SN_RESUME` | not 0: the command loop returns to the program after the next command; 0: the program stays stopped. Command 0x08 reports it | sure of the use |
| 0x6C0 | word | `SN_MFMSR_ADDR` | address of an `mfmsr rD` that the comms callback is stepping (0 = none) | sure |
| 0x6C4 | word | `SN_MFMSR_SLOT` | 8*D for that instruction | sure |
| 0x6C8 | word | `SN_SAVED_MI_PROT` | the memory protection register 0xCC004010 as it was on entry | sure |
| 0x6CC | word | `SN_MODE` | 2, 3 or 4: which driver table is in use | sure |
| 0x6D0 | word | `SN_TEXT_TO_HOST` | 1 in mode 4: the messages of the command loop, the error exit, the exception handler, InitMetroTRK and the file-server loop go to the host, not to OSReport. "Int mode enabled" (EnableMetroTRKInterrupts) and the message of fn_801B2674 always go to OSReport | sure |
| 0x6D4 | word | (none) | set to 1 only by fn_801B076C, which nothing calls; command 0x08 reports it | unknown |
| 0x6D8 | byte | `SN_TEXT_COUNT` | characters waiting in the text buffer | sure |
| 0x6D9 | 16 bytes | `SN_TEXT_BUF` | text collected by service word 3 | sure |
| 0x6EC | word | `SN_COPY_ACTIVE` | 1 while fn_801B0340 copies | sure |
| 0x6F0 | word | `SN_DABR_STEP` | 1 while one instruction is stepped with DABR off | sure |
| 0x6F4 | word | `SN_DABR_HELD` | the DABR value to put back after that step | sure |
| 0x700 | up to 0x8008 bytes | `SN_PKT` | the packet buffer (section 6) | sure |

No instruction of the stub addresses the bytes this list does not name (0x588..0x687, 0x6E9..0x6EB,
0x6F8..0x6FF). Commands 0x01 and 0x02 let the host reach any offset.

Size: the project's symbol list gives the block 0x8704 bytes. The packet buffer alone reaches 0x700 + 0x8008 =
0x8708, and the next symbol, `lbl_803169A4`, is only ever used as "address + 4" (a pre-incrementing copy in
InitMetroTRK, and the branch `b lbl_803169A4+0x4`). So the block is apparently 0x8708 bytes and the OS vector
copy starts at 0x803169A8.

### Related data outside the block

| Symbol | Contents |
| --- | --- |
| `lbl_8024AD10` | 1 while the stub is in control: set by fn_801B189C on the way to the command loop, cleared by fn_801B0ED4; fn_801B03C8 does nothing while it is set. 1 in `.data` |
| `lbl_8024AD18`, `lbl_8024AD1C`, `lbl_8024AD20` | not 0: take over the ISI, DSI and alignment vectors. All 1 in `.data`; libsn's fn_801B3F8C can clear the DSI one |
| `lbl_8024AD24` | not 0: single characters printed through service word 3 are collected. 1 in `.data`; no writer found |
| `lbl_8024AD24+4` | 0: floating-point enabled program exceptions go to the OS. 0 in `.data`; no writer found |
| `lbl_8024AD2C` | set to 1 before every command, cleared by command 0x10; no reader found |
| `lbl_8024AD30`, `lbl_8024AD4C`, `lbl_8024AD68` | the three driver tables (modes 2, 3, 4) |
| `lbl_8024AD84` | the five instructions `PPCHalt` must consist of, then -1 |
| `lbl_8024ADA0` | the command table, 20 pointers |
| `lbl_8024ADF0` | the stop packet: 07 00 00 00 00 00 00 00 |
| `lbl_8024ADF8`..`lbl_8024AE82` | the stub's strings |
| `lbl_8024AEA0`, `lbl_8024AEBC`, `lbl_8024AF20`, `lbl_8024AF38`, `lbl_8024AF3C`..`lbl_8024AF71` | file server: request codes, command table, request packet (0x18 bytes), "stop after this call" flag, strings |
| `lbl_8024AFC0`, `lbl_8024AFC4`, `lbl_8024AFC8` | own driver: callback, pointer to the flag byte, flag byte |
| `lbl_8030E280` | top of the stub's stack |
| `lbl_803169A4`+4 | copy of the OS's vector code, patched for the program exception (0x104 bytes) |
| `lbl_80316AC0` | 0x20 bytes: the DVD drive's answer for command 0x12 |
| `lbl_80316AE0` | own driver: four words describing the DMA block size of reads |

## 5. The communication path

The stub reaches the host through seven function pointers in the state block (`SN_COMM_TABLE`), which
fn_801B051C copies from one of three tables:

| Mode | Table | Functions |
| --- | --- | --- |
| 2 | `lbl_8024AD30` | the SDK's `EXI2_Init`, `EXI2_EnableInterrupts`, `EXI2_Poll`, `EXI2_ReadN`, `EXI2_WriteN`, `EXI2_Reserve`, `EXI2_Unreserve`. In this game they do nothing |
| 3 | `lbl_8024AD4C` | the SDK's `DBInitComm`, `DBInitInterrupts`, `DBQueryData`, `DBRead`, `DBWrite`, `DBOpen`, `DBClose` (`src/OdemuExi2/DebuggerDriver.c`) |
| 4 | `lbl_8024AD68` | the stub's own driver in `sn_stub_6_exi2_driver.s`: fn_801B2700, fn_801B2854, fn_801B289C, fn_801B2924, fn_801B2AE0, fn_801B2C78, fn_801B2C7C |

How the functions are used: `init(address of SN_COMM_INPUT_PTR, callback)`; `peek()` returns 0 or a byte
count; `read(buffer, bytes)` and `write(buffer, bytes)` return 0 when they worked; `open()` is called once;
`close()` never.

The own driver talks to a device on EXI channel 2 (registers 0xCC006828..0xCC006838) and uses the PI debug
interrupt (OS interrupt 0x19). As far as the code shows:

- Every step starts with a "ready handshake": read bytes while they are 0x00, then deselect, reselect and read
  while they are 0xFF, then deselect and reselect once more. What the two values mean is inferred ("no answer
  yet", "busy").
- Command 0 followed by the bytes 0, 4, 0x80, 0: the device answers the word "SNDL" and a count n; 1 << n is
  the size of a DMA block when reading. Init repeats this until it gets "SNDL".
- Command 1: the device answers one word, used as the number of bytes waiting.
- Command 2: read. Command 3 followed by a 16-bit length: write, in blocks of 0x200 bytes.
- Data goes by DMA in whole blocks, then the remainder by DMA (a multiple of 32), by words and by bytes.
- No wait has a time limit.

fn_801B2E1C..fn_801B3080 offer the same transfers one step at a time to libsn's C code (section 9).

## 6. Packets and commands

A packet is a header of 8 bytes and its data; at most 0x8008 bytes are read at once.

| Offset | Size | Field |
| --- | --- | --- |
| 0 | byte | command number |
| 1 | byte | argument (only command 0x13 reads it) |
| 2 | 16 bits, little-endian | number of bytes of data |
| 4 | 32 bits, little-endian | address or offset in most commands (the reply to 0x08 carries the word at 0x6D4 here; 0x11 reads its top byte and its low 16 bits separately) |
| 8 | | data |

The command loop calls the handler that `lbl_8024ADA0` holds for the command number (0..0x13). Replies are
built in the same buffer. The descriptions say what the handler does; the names in quotes are inferred.

| Command | Handler | What it does |
| --- | --- | --- |
| 0x01 | fn_801B08D8 | copies the data into the state block at the offset given; replies with the header. Apparently how the host changes registers |
| 0x02 | fn_801B0918 | replies with bytes of the state block from the offset given. Apparently how the host reads registers |
| 0x03 | fn_801B0968 | "write memory": copies the data to the address, flushes the caches there; replies with the header |
| 0x04 | fn_801B0A04 | "read memory": replies with up to 0x8000 bytes from the address; 0xAA bytes if the read faulted |
| 0x05 | fn_801B0ED4 | resumes the program; no reply |
| 0x06 | fn_801B0898 | "stop": replies with the header and the stop packet, clears `SN_RESUME` |
| 0x08 | fn_801B0AF4 | replies with `SN_RESUME` (data) and the word at 0x6D4 (address field) |
| 0x0B | fn_801B0B3C | lists the relocatable modules (OS module list) |
| 0x0C | fn_801B0BDC | lists the threads (OS queue of active threads) with their join queues and mutexes |
| 0x0E | lbl_801B0EA4 | "run from an address": sets `SN_SRR0` from the address field, clears the interrupt-enable bit of the running MSR and the PI interrupt mask, writes 0 to the video register 0xCC002002, resumes; no reply |
| 0x0F | fn_801B0D04 | "reset": writes 3 and 0x4CC8 to the reset register 0xCC003024 for ever |
| 0x10 | fn_801B0D20 | clears `lbl_8024AD2C`; no reply |
| 0x11 | fn_801B0D34 | has no effect; no reply |
| 0x12 | fn_801B0D88 | sends the inquiry command to the DVD drive; replies with its status, the OS's memory size and console type and the drive's 0x20 bytes |
| 0x13 | fn_801B0E4C | passes the argument byte to libsn's fn_801B4028 (section 9); replies with 2 bytes |
| others | fn_801B0894 | nothing |

A handler that gets a non-zero result from `write` leaves through fn_801B086C ("Comms Error").

Packets the stub sends without being asked:

| First byte | Sent by | Contents |
| --- | --- | --- |
| 0x07 | fn_801B189C when the program stops; fn_801B0898 | header only (`lbl_8024ADF0`) |
| 0x09 | fn_801B23B0 (and libsn's fn_801B3284 with its own copy) | file-server request: 0x10 bytes of data, see below |
| 0x0D | fn_801B1088 | text: the length field and the characters |

The numbers 0x07, 0x09, 0x0A and 0x0D are empty in the command table: they are used in the other direction,
or (0x0A) only while a file-server call waits.

### File-server calls

The program calls one of twelve entries at fn_801B26A0 (8 bytes each: `b fn_801B2674; blr`, the first word
replaced by service word 0x10 + n at start-up). fn_801B23B0 serves the call:

- Calls 0..6 go to the host. Request packet: command 9, 0x10 bytes of data: the request code n + 1 in the
  first byte, then the program's r3, r4, r5 as three words at +4, +8, +12 (stored as they are, big-endian).
  The stub then serves packets with its second table, `lbl_8024AEBC`, until the call ends:

  | Command | What it does |
  | --- | --- |
  | 0x03, 0x04 | write memory, read memory: the handlers of the command loop |
  | 0x06 | remembered: the program is stopped (single step) when the call is over |
  | 0x0A | the host's answer: the first word of the data becomes the call's result; the header is sent back with length 0 |
  | 0x0F | reset, as in the command loop |
  | 0x10 | ends the call with -1 and stops the program likewise |
  | others | nothing |

- Calls 7..11 are accepted in mode 4 only and go to C functions of libsn: fn_801B3840 (7), fn_801B33F8 with a
  last argument of 1 (8) or 0 (10), fn_801B327C (9, 11; it only returns -1).
- The result goes to the program's r3; the program resumes at the entry's `blr`.

Only entry 5 (fn_801B26C8) is called in this game, from the C runtime's `write` (fn_801F55B0), so request
code 6 is apparently "write to a file on the host". What the other request codes mean is not shown.

## 7. Service words

Words with primary opcode 0, which is no instruction. Executing one raises a program exception; fn_801B189C
reads the word at the faulting address.

| Word | Name | What happens | Where it comes from |
| --- | --- | --- | --- |
| 1 | `SN_SVC_PAUSE` | exception code 0x1E, "snPause() : Stopped." is printed, the program stops after the word | stored into `PPCHalt` at start-up; also in libsn's fn_801B3D18 (unknown DVD command) |
| 2 | `SN_SVC_POLL` | calls the driver's peek; if something is waiting, one command is served; the program goes on after the word | nothing in the game contains it |
| 3 | `SN_SVC_TEXT` | fn_801B0FAC: sends r4 bytes at r3 to the host as text; r3 = 0 | stored over `WriteUARTN` in mode 4 |
| 4 | `SN_SVC_FLUSH_TEXT` | fn_801B105C: sends the text collected so far | nothing in the game contains it |
| 0x10..0x16 | `SN_SVC_FILE` + n | fn_801B23B0: file-server call n | stored into the entries at fn_801B26A0 |
| 0x17..0x1B | `SN_SVC_FILE` + n | the same, in mode 4 only | the same |
| anything else | | an ordinary program exception: the program stops | |

## 8. Exception codes

`SN_EXCEPTION` holds the vector's address / 0x100 (3 DSI, 4 ISI, 6 alignment, 7 program, 0xD trace, 0x13
breakpoint for the vectors InitMetroTRK can take over) or one of two codes the stub makes up: 0x1E after
service word 1, 0x1F for a data breakpoint that counts. The host can read it with command 0x02.

## 9. How libsn's C functions use the stub

The C functions are in the project's `src/game/`, one file to a function (`fn_801B327C.c` to `fn_801B4028.c`).
What follows is read from them.

**Calls from the stub into C**

| C function | Called by | What it does |
| --- | --- | --- |
| fn_801B3F8C | fn_801B051C (mode 4) with the word below the BI2 block | if that word is 0xFFFF8000: keeps it in `lbl_8024AFE0` and clears `lbl_8024AD1C`, so the stub leaves the DSI vector alone |
| fn_801B3A44 | EnableMetroTRKInterrupts (mode 4) | installs fn_801B3908 as the OS's handler of interrupt 0x10 (EXI channel 2 transfer complete) |
| fn_801B3FAC | EnableMetroTRKInterrupts (mode 4) | if `lbl_8024AFE0` is 0xFFFF8000: sets DABR to 0xCC00601E (fn_801B3AD4) and installs `fn_801B3C64` as the OS's DSI handler |
| fn_801B3894 | fn_801B03C8 while `lbl_8024AFD0` is not 0 | the comms interrupt during a block transfer: starts the reading (state 1) or takes the closing packet (state 5) |
| fn_801B3840 | fn_801B189C on every exception but trace; file-server call 7 | if a block transfer is under way, carries it to its end without interrupts; returns its result word |
| fn_801B33F8 | file-server calls 8 and 10 | starts a block transfer: sends a request record, sets `lbl_8024AFD0` to 1 |
| fn_801B327C | file-server calls 9 and 11 | returns -1 |
| fn_801B4028 | command 0x13 | switches libsn's DABR on or off and reports two flag bytes |

**Calls from C into the stub's driver**

- Whole transfers: fn_801B289C (peek), fn_801B2924 (read), fn_801B2AE0 (write), by fn_801B349C, fn_801B36C0
  and fn_801B3768.
- Single steps: fn_801B2F44 + fn_801B3080 send the 24-byte request record (fn_801B3284); fn_801B2E1C opens a
  read; fn_801B2E6C starts a DMA read whose end raises interrupt 0x10, where fn_801B3908 starts the next piece;
  fn_801B2EDC does a DMA read and waits (fn_801B349C, fn_801B353C). fn_801B2FA8 and fn_801B3018, the write
  counterparts, have no caller.

**The block transfer** (`lbl_8024AFD0` is its state; 0 = none). fn_801B33F8 sends the request and sets state
1. The host's answer raises the comms interrupt; fn_801B03C8 passes it to fn_801B3894, and fn_801B336C splits
the size into blocks of 0x400 bytes and starts the first DMA read (state 2). Each transfer-complete interrupt
(fn_801B3908) starts the next piece; at the end the state becomes 1 again (more than 0x1FC00 bytes: another
round), 5 (a closing packet is expected) or 0 (done, callback called). fn_801B3840 does the rest of this by
polling when the stub is entered in the middle.

**The DVD interface watch** (only when the word below the BI2 block is 0xFFFF8000). libsn sets DABR to watch
writes to the 8 bytes at 0xCC006018 (the DVD interface's length and control registers). `fn_801B3C64`
(`sn_dsi_handler.s`) receives the DSI exception from the OS: a DABR match goes to the C function fn_801B3D18,
which carries out the store itself or, for a write to the control register, acts on the command in the DVD
command buffer; for a read command it fetches the data from the host with fn_801B33F8. Any other DSI goes on to
the stub's DSI entry fn_801B1C48. That libsn serves the disc from the host this way is inferred from those
functions and from the string "Unknown DVD cmd (%08X)".

## 10. Every routine

Sizes are those of the function symbols the files define, which are the ones in `config/GVJE08/symbols.txt`. Files: 1-6 = `sn_stub_1_start.s` ... `sn_stub_6_exi2_driver.s`,
T = `sn_cw_int64_thunks.s`, D = `sn_dsi_handler.s`.

| Address | Size | File | Routine | What it does |
| --- | --- | --- | --- | --- |
| 0x801B0340 | 0x78 | 1 | fn_801B0340 | copies memory; returns 1, or 0 when a DSI exception cut the copy short |
| 0x801B03B8 | 0x10 | 1 | fn_801B03B8 | where such a copy continues after the fault: returns 0 |
| 0x801B03C8 | 0xF0 | 1 | fn_801B03C8 | callback of the comms driver: makes the running program single-step into the stub |
| 0x801B04B8 | 0x64 | 1 | EnableMetroTRKInterrupts | switches the driver's interrupt on; called by OSInit |
| 0x801B051C | 0x250 | 1 | fn_801B051C | starts the stub; called by __start with the mode |
| 0x801B076C | 0x14 | 1 | fn_801B076C | sets the word at 0x6D4 of the state block to 1; not called |
| 0x801B0780 | 0xEC | 1 | fn_801B0780 | the command loop |
| 0x801B086C | 0x28 | 1 | fn_801B086C | error exit of the command handlers: reports "Comms Error" |
| 0x801B0894 | 0x4 | 1 | fn_801B0894 | handler of commands that do nothing (`blr`) |
| 0x801B0898 | 0x40 | 2 | fn_801B0898 | command 0x06: stop |
| 0x801B08D8 | 0x40 | 2 | fn_801B08D8 | command 0x01: copy data into the state block |
| 0x801B0918 | 0x50 | 2 | fn_801B0918 | command 0x02: send bytes of the state block |
| 0x801B0968 | 0x9C | 2 | fn_801B0968 | command 0x03: write memory |
| 0x801B0A04 | 0xF0 | 2 | fn_801B0A04 | command 0x04: read memory |
| 0x801B0AF4 | 0x48 | 2 | fn_801B0AF4 | command 0x08: report `SN_RESUME` and the word at 0x6D4 |
| 0x801B0B3C | 0xA0 | 2 | fn_801B0B3C | command 0x0B: list the relocatable modules |
| 0x801B0BDC | 0x128 | 2 | fn_801B0BDC | command 0x0C: list the threads |
| 0x801B0D04 | 0x1C | 2 | fn_801B0D04 | command 0x0F: reset the console; does not return |
| 0x801B0D20 | 0x14 | 2 | fn_801B0D20 | command 0x10: clear `lbl_8024AD2C` |
| 0x801B0D34 | 0x28 | 2 | fn_801B0D34 | command 0x11: no effect |
| 0x801B0D5C | 0x18 | 2 | fn_801B0D5C | is an interrupt of the DVD interface waiting? |
| 0x801B0D74 | 0x14 | 2 | fn_801B0D74 | waits for the DVD interface to finish a command |
| 0x801B0D88 | 0xC4 | 2 | fn_801B0D88 | command 0x12: DVD drive inquiry, memory size, console type |
| 0x801B0E4C | 0x58 | 2 | fn_801B0E4C | command 0x13: call libsn's fn_801B4028 |
| 0x801B0EA4 | 0x30 | 2 | lbl_801B0EA4 | command 0x0E: run from an address; runs on into fn_801B0ED4 |
| 0x801B0ED4 | 0xD8 | 2 | fn_801B0ED4 | resume (also command 0x05): reloads the registers the stub puts back (section 3, Leaving), `rfi` |
| 0x801B0FAC | 0xB0 | 2 | fn_801B0FAC | service word 3: text for the host |
| 0x801B105C | 0x2C | 2 | fn_801B105C | service word 4: send the collected text |
| 0x801B1088 | 0x24 | 2 | fn_801B1088 | measures a zero-terminated string and runs on into fn_801B10AC |
| 0x801B10AC | 0x40 | 2 | fn_801B10AC | sends a text of known length to the host as a text packet; also called directly by the two text services |
| 0x801B10EC | 0x44 | 2 | fn_801B10EC | reloads HID2, HID1, HID0, DABR, CTR, XER, SRR0, SRR1 |
| 0x801B1130 | 0x1C0 | 3 | fn_801B1130 | reloads the floating-point state from the register image |
| 0x801B12F0 | 0x1C0 | 3 | fn_801B12F0 | saves the floating-point state into the register image |
| 0x801B14B0 | 0x214 | 3 | fn_801B14B0 | saves the special-purpose and segment registers |
| 0x801B16C4 | 0x54 | 3 | lbl_801B16C4 (its last word is the label lbl_801B1714) | the common vector code, copied to the vectors |
| 0x801B1718 | 0xB0 | 3 | lbl_801B1718 | the program vector code, copied to 0x80000700 |
| 0x801B17C8 | 0xD4 | 3 | lbl_801B17C8 | the common exception entry, where the vector code arrives: saves r0-r30, CR, MSR, calls the two save routines; runs on into fn_801B189C |
| 0x801B189C | 0x200 | 3 | fn_801B189C | the exception handler |
| 0x801B1A9C | 0x194 | 4 | InitMetroTRK | puts the stub's code on the exception vectors |
| 0x801B1C30 | 0x18 | 4 | fn_801B1C30 | entry with exception code 4 (ISI); nothing reaches it |
| 0x801B1C48 | 0x1C | 4 | fn_801B1C48 | DSI entry, first half |
| 0x801B1C64 | 0x58 | 4 | lbl_801B1C64 | DSI entry, second half: a fault in the stub's copy, or the program's; runs on into fn_801B1CBC |
| 0x801B1CBC | 0xB8 | 4 | fn_801B1CBC | saves the registers for these entries, goes to fn_801B189C |
| 0x801B1D74 | 0x10 | 4 | fn_801B1D74 | returns `SN_TEXT_TO_HOST`; not called |
| 0x801B1D84 | 0x128 | 4 | fn_801B1D84 | loads the floating-point registers from an OSContext (the SDK's __OSLoadFPUContext with the context in r3) |
| 0x801B1EAC | 0x12C | 4 | fn_801B1EAC | saves them into an OSContext (the SDK's __OSSaveFPUContext with the context in r3) |
| 0x801B1FD8 | 0x38 | 4 | fn_801B1FD8 | byte mask of a quantized load or store |
| 0x801B2010 | 0x398 | 4 | fn_801B2010 | data-breakpoint filter: did the access touch a byte that counts? |
| 0x801B23A8 | 0x8 | none | (padding) | eight zero bytes; in no file (section 1) |
| 0x801B23B0 | 0x200 | 5 | fn_801B23B0 | carries out one file-server call |
| 0x801B25B0 | 0xC4 | 5 | fn_801B25B0 | arms the file-server entries |
| 0x801B2674 | 0x2C | 5 | fn_801B2674 | a file-server call while the entries are not armed: message, -1 |
| 0x801B26A0 | 0x4 + 0x4 | 5 | fn_801B26A0, fn_801B26A4 | file-server entry 0 (host, request code 1) |
| 0x801B26A8 | 0x4 + 0x4 | 5 | fn_801B26A8, fn_801B26AC | entry 1 (host, request code 2) |
| 0x801B26B0 | 0x4 + 0x4 | 5 | fn_801B26B0, fn_801B26B4 | entry 2 (host, request code 3) |
| 0x801B26B8 | 0x4 + 0x4 | 5 | fn_801B26B8, fn_801B26BC | entry 3 (host, request code 4) |
| 0x801B26C0 | 0x4 + 0x4 | 5 | fn_801B26C0, fn_801B26C4 | entry 4 (host, request code 5) |
| 0x801B26C8 | 0x4 + 0x4 | 5 | fn_801B26C8, fn_801B26CC | entry 5 (host, request code 6); the only one the game calls |
| 0x801B26D0 | 0x4 + 0x4 | 5 | fn_801B26D0, fn_801B26D4 | entry 6 (host, request code 7) |
| 0x801B26D8 | 0x4 + 0x4 | 5 | fn_801B26D8, fn_801B26DC | entry 7 (libsn's fn_801B3840) |
| 0x801B26E0 | 0x4 + 0x4 | 5 | fn_801B26E0, fn_801B26E4 | entry 8 (libsn's fn_801B33F8, flag 1) |
| 0x801B26E8 | 0x4 + 0x4 | 5 | fn_801B26E8, fn_801B26EC | entry 9 (libsn's fn_801B327C, flag 1) |
| 0x801B26F0 | 0x4 + 0x4 | 5 | fn_801B26F0, fn_801B26F4 | entry 10 (libsn's fn_801B33F8, flag 0) |
| 0x801B26F8 | 0x4 + 0x4 | 5 | fn_801B26F8, fn_801B26FC | entry 11 (libsn's fn_801B327C, flag 0) |
| 0x801B2700 | 0x154 | 6 | fn_801B2700 | driver: init |
| 0x801B2854 | 0x48 | 6 | fn_801B2854 | driver: init interrupts |
| 0x801B289C | 0x88 | 6 | fn_801B289C | driver: peek |
| 0x801B2924 | 0x1BC | 6 | fn_801B2924 | driver: read |
| 0x801B2AE0 | 0x198 | 6 | fn_801B2AE0 | driver: write |
| 0x801B2C78 | 0x4 | 6 | fn_801B2C78 | driver: open (`blr`) |
| 0x801B2C7C | 0x4 | 6 | fn_801B2C7C | driver: close (`blr`) |
| 0x801B2C80 | 0x54 | 6 | fn_801B2C80 | handler of the PI debug interrupt: calls the callback |
| 0x801B2CD4 | 0x18 | 6 | fn_801B2CD4 | select the device |
| 0x801B2CEC | 0x14 | 6 | fn_801B2CEC | deselect the device |
| 0x801B2D00 | 0x28 | 6 | fn_801B2D00 | deselect, short delay, select |
| 0x801B2D28 | 0x14 | 6 | fn_801B2D28 | wait for the end of a transfer |
| 0x801B2D3C | 0x40 | 6 | fn_801B2D3C | read one byte |
| 0x801B2D7C | 0x34 | 6 | fn_801B2D7C | write one byte |
| 0x801B2DB0 | 0x3C | 6 | fn_801B2DB0 | read one word |
| 0x801B2DEC | 0x30 | 6 | fn_801B2DEC | write one word |
| 0x801B2E1C | 0x50 | 6 | fn_801B2E1C | for libsn: open a read |
| 0x801B2E6C | 0x70 | 6 | fn_801B2E6C | for libsn: start a DMA read, end by interrupt |
| 0x801B2EDC | 0x68 | 6 | fn_801B2EDC | for libsn: a DMA read, waited for |
| 0x801B2F44 | 0x64 | 6 | fn_801B2F44 | for libsn: open a write |
| 0x801B2FA8 | 0x70 | 6 | fn_801B2FA8 | start a DMA write, end by interrupt; not called |
| 0x801B3018 | 0x68 | 6 | fn_801B3018 | a DMA write, waited for; not called |
| 0x801B3080 | 0xA4 | 6 | fn_801B3080 | for libsn: send the last words and bytes of a write and close |
| 0x801B316C | 0x4 | T | __shr2u | `b __lshrdi3` |
| 0x801B3170 | 0x4 | T | __div2i | `b __divdi3` |
| 0x801B3174 | 0x4 | T | __shl2i | `b __ashldi3` |
| 0x801B3178 | 0x4 | T | __mod2i | `b __moddi3` |
| 0x801B317C | 0x4 | T | __shr2i | `b __ashrdi3` |
| 0x801B3180 | 0x4 | T | fn_801B3180 | `b __udivdi3`; apparently CodeWarrior's __div2u; not called |
| 0x801B3184 | 0x4 | T | fn_801B3184 | `b __umoddi3`; apparently CodeWarrior's __mod2u; not called |
| 0x801B3C64 | 0xA0 | D | fn_801B3C64 | libsn's DSI handler for the OS: DABR match to fn_801B3D18, anything else to fn_801B1C48 |
| 0x801B3D04 | 0x14 | D | fn_801B3D04 | calls fn_801B3D18 with four zeros; not called |

## 11. Where the original source files apparently began and ended

- **0x801B0340.** Eight zero bytes (0x801B0338) separate the compiled function before it from the stub, which
  starts on a 16-byte boundary.
- **0x801B0340..0x801B23A8 was apparently one file.** There is no padding inside it. Routines fall through into
  each other and branch conditionally across the boundaries of parts 1 to 4 (seven handlers end in `bne fn_801B086C`;
  fn_801B189C has `beq fn_801B105C`). Its strings form one block in `.data` that does not follow the order of
  the code. Its data comes block by block: flags, driver tables, the PPCHalt pattern, the command table, the
  stop packet, the strings. The boundaries at 0x801B0898, 0x801B1130 and 0x801B1A9C between the
  files here are therefore not boundaries of the original.
- **0x801B23B0.** Eight zero bytes (0x801B23A8) bring fn_801B23B0 to a 16-byte boundary, the same pattern as at
  the stub's start. In `.data`, zero bytes from the end of the stub's last string up to 0x8024AEA0 precede the
  file server's own block (0x8024AEA0..0x8024AFA8), which only the code at 0x801B23B0..0x801B2700 refers to.
  Apparently a second file.
- **0x801B2700.** The driver has data and bss of its own (0x8024AFC0..0x8024AFD0, `lbl_80316AE0`) between the
  stub's and libsn's, each at a multiple of 0x20, and nothing outside it refers to them. Apparently a third
  file. The address is a multiple of 16 without padding, so the code alone shows nothing.
- **0x801B2E1C** (inside the driver): from here on the frames are built the way GCC does it, before that the
  way CodeWarrior does it. The address is not a multiple of 16 and the routines call the helpers before it, so
  this is apparently a change of hand, not of file.
- **0x801B3124** is where the stub's assembly ends; compiled code follows without padding.
- The thunks and the DSI handler stand among compiled functions with no padding on either side.

## 12. Not explained

- The word at 0x6D4 of the state block, and who was meant to call fn_801B076C.
- The three words at 0x688, 0x68C and 0x690.
- `lbl_8024AD2C` (set before every command, cleared by command 0x10, never read).
- Who writes `SN_WATCH_IGNORE`, and who would write `lbl_8024AD24` and `lbl_8024AD24+4`.
- What command 0x11 was meant to do, why the reset code is 0x4CC8, and why a memory read with the locked
  cache on is followed by a data cache flush.
- What file-server request codes 1..5 and 7 mean, and what calls 7..11 are for.
- Who executes service words 2 and 4: nothing in the game contains them.
- What the device on EXI channel 2 is, and what the bytes 0, 4, 0x80, 0 of its hello mean.
- Who stores 0xFFFF8000 below the BI2 block.
- The four zero words after each piece of vector code (they are copied to the vectors with it).
- Why the OS vector copy is 0x104 bytes, one word more than a vector.
- Whether `mfspr` 284 and 285 return the time base on this processor (the architecture defines those numbers
  for writing it).
- Why fn_801B189C tests the word at SRR0 against 0x50..0x5F separately (both tests end in a stop, as every
  other unknown word does).
- "WAIT...\n" at 0x8024AE3B: nothing refers to it.
- The data word after libsn's version number, which holds the address of `__mod2i`.
- fn_801B1C30, fn_801B1D74, fn_801B2FA8, fn_801B3018, fn_801B3D04, fn_801B3180 and fn_801B3184 have no caller.

## 13. Oddities of the original, kept as they are

Each is commented at its place in the source.

- fn_801B0968 (write memory): the locked-cache range test looks at the source pointer, so it never refuses.
- fn_801B0A04 (read memory): a length above 0x8000 is replaced with a 32-bit store that also zeroes the low
  half of the address field before it is read.
- fn_801B0B3C (module list): the length is stored with a 32-bit store at the 16-bit field.
- lbl_801B0EA4 (command 0x0E): clears the interrupt-enable bit in the running MSR, not in the one the program
  resumes with.
- fn_801B051C: on the bad-mode path r31 is not restored.
- fn_801B2010: for paired-single stores the store type goes to r11 while fn_801B1FD8 reads r10; the indexed
  paired-single forms are only recognised with W = 0 and GQR 0; for `lswx`/`stswx` the whole XER is used as the
  byte count.
- fn_801B2700: stores the address of a pointer where the SDK's driver stores the address of a flag byte.
- fn_801B2924, fn_801B2AE0: an `andi.` whose result is always 0 and never used.

## 14. How the files sit in the project

- `configure.py` has a `libsn` library with the eight files of section 1 and four others that are not listed there:
  the startup code (`crt0_start.s`, `crt0_registers.s`), `_exit` (`sn_exit.s`) and `__save_gpr`/`__restore_gpr`
  (`sn_save_restore_gpr.s`). `include/sn_stub.inc` is on the assembler's include path (of the eight,
  `sn_cw_int64_thunks.s` alone does not use it).
- Every byte of the files is inside a function symbol, because the build's report compares functions by name.
  For that, `config/GVJE08/symbols.txt` has function symbols that were labels or did not exist before:
  `lbl_801B0EA4` (0x30 bytes), `lbl_801B16C4` (0x54), `lbl_801B1718` (0xB0), `lbl_801B17C8` (0xD4),
  `lbl_801B1C64` (0x58), and `fn_801B10AC` (0x40), the second entry of `fn_801B1088`, which is 0x24 bytes now.
  `lbl_801B1714` stays a label, inside `lbl_801B16C4`. A routine that is entered in its middle from another
  routine needs a symbol at that place: with only a local label there the bytes are right but the report
  counts both routines as different.
- `sn_stub_4_vectors.s` ends at 0x801B23A8. The eight zero bytes from there to 0x801B23B0, like those at
  0x801B0338 before the stub, are generated units of their own.
- Two kinds of spelling differ from the listing the project generates from the original (`build/GVJE08/asm`):
  - InitMetroTRK addresses the vector code as `lbl_801B1718-SN_VECTOR_CODE_SIZE-4` and `lbl_801B1718-4`
    (negative addends on a symbol of another file);
  - numbers that were raw in the listing are symbols (ordinary relocations): `lbl_8030E2A0`, `lbl_8030E280`,
    `fn_801B03B8`, `lbl_8024AD24+0x4`, `lbl_803169A4+0x4`, and `lbl_801B17C8` in the two pieces of vector code.
- The two immediates for r2 and r13 at the start of fn_801B189C stay numbers: the project has no symbols there
  and lists that range under `block_relocations` in `config.yml`.
- Two assembly-time checks stop the build when code that is addressed from outside its file moves: the sizes
  of the vector code (in `sn_stub_3_exceptions.s`, for InitMetroTRK) and the three handlers that the data table
  `lbl_8024AEBC` reaches as `fn_801B23B0+0x114`, `+0x168` and `+0x17C` (in `sn_stub_5_file_server.s`).
- A comment line must not begin with a number after the `#`: the assembler takes that as a line-number marker
  and its error messages then name wrong lines.
- Sizes in the project's symbol list that the code contradicts: `lbl_8024AF20` is the 0x18-byte request
  packet, not a 2-byte string; `lbl_8030E2A0` is apparently 0x8708 bytes, not 0x8704 (section 4).
