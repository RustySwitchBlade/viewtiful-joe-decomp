.include "macros.inc"

# _exit (0x801BC720): the word 0 and a blr.
#
# newlib's exit (src/game/exit.c) ends by calling it. The word 0 is not a PowerPC instruction, so
# executing it raises a program exception. With SN's debugger stub installed that exception ends in
# the stub, where a word it does not know stops the program (docs/sn_debugger_stub.md, "Service
# words"). The blr is reached only if whatever handled the exception continues after the word.

.text

.fn _exit, global
	.4byte 0x00000000
	blr
.endfn _exit
