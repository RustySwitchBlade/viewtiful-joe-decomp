.include "macros.inc"

# =================================================================================================
# CodeWarrior's names for the 64-bit arithmetic helpers, as branches to GCC's:
# seven routines of one instruction each, 0x801B316C..0x801B3188. Not part of the debugger stub:
# they stand between compiled code (__cvt_fp2unsigned before them, __va_arg after them).
#
# The SDK's libraries call runtime helpers named __div2i, __shr2i and so on where they divide or
# shift a 64-bit integer: the callers found in this game are all SDK functions
# (OSTicksToCalendarTime, InsertAlarm, __VIRetraceHandler, VIFlush, PADInit, __EXIProbe, the
# CARD library ...). Those are the names of the helpers in CodeWarrior's runtime. This game is
# linked with GCC's runtime instead, which does the same work in __divdi3, __ashrdi3 and so on,
# and each routine here gives one CodeWarrior name to the GCC routine by branching to it.
#
# Every routine is a plain `b`: no register is touched on the way, and the GCC routine returns
# straight to the caller. A 64-bit value is passed and returned with its high word in r3 and its
# low word in r4; a second 64-bit operand is in r5 (high) and r6 (low); a shift count is in r5.
#
# The last two have no name in the project's symbol list and nothing in this game calls them or
# holds their address. CodeWarrior's runtime has seven helpers of this kind; the two that are
# not among the five named here are __div2u and __mod2u, unsigned division and remainder, which
# is what these two branch to. So they are apparently __div2u and __mod2u; they keep the names
# the project gives them.
#
# One reference besides the calls: the data word after libsn's version number (the number that
# __start prints in "<< libsn version %d >>") holds the address of __mod2i. No code that reads
# that word was found.
# =================================================================================================

.text

# -------------------------------------------------------------------------------------------------
# __shr2u: 64-bit shift right, zeros shifted in. Branches to __lshrdi3.
#
# In:   r3:r4 = value, r5 = count.
# Out:  r3:r4.
#
# Called by __VIRetraceHandler and VIFlush.
.fn __shr2u, global
	b __lshrdi3
.endfn __shr2u

# -------------------------------------------------------------------------------------------------
# __div2i: 64-bit signed division. Branches to __divdi3.
#
# In:   r3:r4 = dividend, r5:r6 = divisor.
# Out:  r3:r4 = quotient.
#
# Called by InsertAlarm, OSGetResetButtonState, OSTicksToCalendarTime, OSCalendarTimeToTicks,
# __EXIProbe and the CARD library (14 calls).
.fn __div2i, global
	b __divdi3
.endfn __div2i

# -------------------------------------------------------------------------------------------------
# __shl2i: 64-bit shift left. Branches to __ashldi3.
#
# In:   r3:r4 = value, r5 = count.
# Out:  r3:r4.
#
# Called by __VIRetraceHandler and VIFlush.
.fn __shl2i, global
	b __ashldi3
.endfn __shl2i

# -------------------------------------------------------------------------------------------------
# __mod2i: 64-bit signed remainder. Branches to __moddi3.
#
# In:   r3:r4 = dividend, r5:r6 = divisor.
# Out:  r3:r4 = remainder.
#
# Called four times by OSTicksToCalendarTime.
.fn __mod2i, global
	b __moddi3
.endfn __mod2i

# -------------------------------------------------------------------------------------------------
# __shr2i: 64-bit shift right, sign shifted in. Branches to __ashrdi3.
#
# In:   r3:r4 = value, r5 = count.
# Out:  r3:r4.
#
# Called by PADInit and the CARD library (23 calls).
.fn __shr2i, global
	b __ashrdi3
.endfn __shr2i

# -------------------------------------------------------------------------------------------------
# fn_801B3180: 64-bit unsigned division. Branches to __udivdi3.
#
# In:   r3:r4 = dividend, r5:r6 = divisor.
# Out:  r3:r4 = quotient.
#
# Apparently CodeWarrior's __div2u. Not called.
.fn fn_801B3180, global
	b __udivdi3
.endfn fn_801B3180

# -------------------------------------------------------------------------------------------------
# fn_801B3184: 64-bit unsigned remainder. Branches to __umoddi3.
#
# In:   r3:r4 = dividend, r5:r6 = divisor.
# Out:  r3:r4 = remainder.
#
# Apparently CodeWarrior's __mod2u. Not called.
.fn fn_801B3184, global
	b __umoddi3
.endfn fn_801B3184
