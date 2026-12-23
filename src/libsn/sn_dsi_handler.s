.include "macros.inc"
.include "sn_stub.inc"

# =================================================================================================
# libsn: the handler it gives the OS for the DSI exception, 0x801B3C64..0x801B3D18
#
#   fn_801B3C64   sorts a DSI exception: a data-breakpoint hit goes to the C function
#                 fn_801B3D18, anything else to the debugger stub's DSI entry fn_801B1C48
#   fn_801B3D04   calls fn_801B3D18 with four zero arguments; nothing reaches it
#
# These two stand between C functions of libsn (fn_801B3C44 before them, fn_801B3D18 after them)
# and are not part of the stub at 0x801B0340..0x801B3124. Both refer to fn_801B3D18, so they
# apparently belong to that function's source file.
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# fn_801B3C64: libsn's handler for the DSI exception, in the form the OS expects of a handler.
#
# libsn's fn_801B3FAC installs it with __OSSetExceptionHandler(2, fn_801B3C64), 2 being the
# OS's number for the DSI exception, after calling fn_801B3AD4, which sets the data breakpoint
# register (DABR) to 0xCC00601E: a breakpoint on writes to the eight bytes at 0xCC006018, in
# the DVD interface's registers.
# In:   r3 = exception number, r4 = OSContext of the interrupted code. The OS's vector code
#       (OSExceptionVector in src/dolphin/os/OS.c) has saved r3, r4, r5, CR, LR, CTR, XER, SRR0
#       and SRR1 in that context and comes here by `rfi` with address translation on. All other
#       registers are still the interrupted program's.
# Out:  does not return.
#
# DSISR bit 9 says the access matched DABR.
#
# If it did: stores the registers the vector code left out (r0-r2, r6-r31, GQR1-GQR7) in the
# context and goes on to the C function fn_801B3D18(exception, context, DSISR, DAR), which
# carries out or imitates the write and resumes the program. From `stw r0` to `mfdar r6` this
# is, word for word, the start of the SDK's OSDefaultExceptionHandler, which then makes a stack
# frame and goes to __OSUnhandledException.
#
# If it did not: this is a DSI exception that libsn has no use for. Puts back every register
# the vector code changed, from the context, and branches to fn_801B1C48, the stub's own entry
# for this exception (sn_stub_4_vectors.s). All is then as it was when the exception was taken,
# apart from three things: address translation is on in the MSR, SPRG0 holds what the vector
# code put there, and the context's state has the bit the vector code set in it.
.fn fn_801B3C64, global
	mfdsisr r5
	extrwi. r5, r5, 1, 9                    # DSISR bit 9: DABR match
	beq .L_dsi_not_breakpoint

	stw r0, SN_CTX_GPR+4*0(r4)
	stw r1, SN_CTX_GPR+4*1(r4)
	stw r2, SN_CTX_GPR+4*2(r4)
	stmw r6, SN_CTX_GPR+4*6(r4)
	mfspr r0, GQR1
	stw r0, SN_CTX_GQR+4*1(r4)
	mfspr r0, GQR2
	stw r0, SN_CTX_GQR+4*2(r4)
	mfspr r0, GQR3
	stw r0, SN_CTX_GQR+4*3(r4)
	mfspr r0, GQR4
	stw r0, SN_CTX_GQR+4*4(r4)
	mfspr r0, GQR5
	stw r0, SN_CTX_GQR+4*5(r4)
	mfspr r0, GQR6
	stw r0, SN_CTX_GQR+4*6(r4)
	mfspr r0, GQR7
	stw r0, SN_CTX_GQR+4*7(r4)
	mfdsisr r5
	mfdar r6
	b fn_801B3D18

.L_dsi_not_breakpoint:
	lwz r3, SN_CTX_CR(r4)
	mtcrf 255, r3
	lwz r3, SN_CTX_LR(r4)
	mtlr r3
	lwz r3, SN_CTX_CTR(r4)
	mtctr r3
	lwz r3, SN_CTX_XER(r4)
	mtxer r3
	lwz r3, SN_CTX_SRR0(r4)
	mtsrr0 r3
	lwz r3, SN_CTX_SRR1(r4)
	mtsrr1 r3
	lwz r3, SN_CTX_GPR+4*3(r4)
	lwz r5, SN_CTX_GPR+4*5(r4)
	lwz r4, SN_CTX_GPR+4*4(r4)              # r4 last: it is the pointer
	b fn_801B1C48
.endfn fn_801B3C64

# -------------------------------------------------------------------------------------------------
# fn_801B3D04: call fn_801B3D18 with all four arguments zero.
#
# Nothing in this game branches here or holds this address, and no instruction of its own
# follows the call: the next word is the first instruction of fn_801B3D18. That function reads
# through its second argument, the context, which would be a null pointer here. What this is
# for is not shown.
.fn fn_801B3D04, global
	li r3, 0x0
	li r4, 0x0
	li r5, 0x0
	li r6, 0x0
	bl fn_801B3D18
.endfn fn_801B3D04
