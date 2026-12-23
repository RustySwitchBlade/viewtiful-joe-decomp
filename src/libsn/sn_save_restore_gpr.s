.include "macros.inc"

# Out-of-line save and restore of the general registers r14 to r31 (0x801F6AB4..0x801F6B4C), the last
# code in .text.
#
# The PowerPC EABI helpers: a function that keeps registers rN to r31 calls _savegpr_N with r11 pointing
# just above its register save area, and _restgpr_N to load them back. Entry N is one store (or load);
# each entry runs on through the entries after it to the blr.
# In:   r11 = address just above the save area (r31 is at -4, r30 at -8, ... r14 at -0x48)
#
# The names are those of the project's symbol list; compiled code in the DOL calls the entries by them.
# libgcc's eabi.asm has this code, and so has CodeWarrior's runtime; which library this copy came from
# the code does not show.
# In the original, 20 zero bytes follow, up to the start of .rodata at 0x801F6B60.

.text

# __save_gpr: the stores.
.fn __save_gpr, global
.sym _savegpr_14, global
	stw r14, -0x48(r11)
.sym _savegpr_15, global
	stw r15, -0x44(r11)
.sym _savegpr_16, global
	stw r16, -0x40(r11)
.sym _savegpr_17, global
	stw r17, -0x3c(r11)
.sym _savegpr_18, global
	stw r18, -0x38(r11)
.sym _savegpr_19, global
	stw r19, -0x34(r11)
.sym _savegpr_20, global
	stw r20, -0x30(r11)
.sym _savegpr_21, global
	stw r21, -0x2c(r11)
.sym _savegpr_22, global
	stw r22, -0x28(r11)
.sym _savegpr_23, global
	stw r23, -0x24(r11)
.sym _savegpr_24, global
	stw r24, -0x20(r11)
.sym _savegpr_25, global
	stw r25, -0x1c(r11)
.sym _savegpr_26, global
	stw r26, -0x18(r11)
.sym _savegpr_27, global
	stw r27, -0x14(r11)
.sym _savegpr_28, global
	stw r28, -0x10(r11)
.sym _savegpr_29, global
	stw r29, -0xc(r11)
.sym _savegpr_30, global
	stw r30, -0x8(r11)
.sym _savegpr_31, global
	stw r31, -0x4(r11)
	blr
.endfn __save_gpr

# __restore_gpr: the same for loading the registers back.
.fn __restore_gpr, global
.sym _restgpr_14, global
	lwz r14, -0x48(r11)
.sym _restgpr_15, global
	lwz r15, -0x44(r11)
.sym _restgpr_16, global
	lwz r16, -0x40(r11)
.sym _restgpr_17, global
	lwz r17, -0x3c(r11)
.sym _restgpr_18, global
	lwz r18, -0x38(r11)
.sym _restgpr_19, global
	lwz r19, -0x34(r11)
.sym _restgpr_20, global
	lwz r20, -0x30(r11)
.sym _restgpr_21, global
	lwz r21, -0x2c(r11)
.sym _restgpr_22, global
	lwz r22, -0x28(r11)
.sym _restgpr_23, global
	lwz r23, -0x24(r11)
.sym _restgpr_24, global
	lwz r24, -0x20(r11)
.sym _restgpr_25, global
	lwz r25, -0x1c(r11)
.sym _restgpr_26, global
	lwz r26, -0x18(r11)
.sym _restgpr_27, global
	lwz r27, -0x14(r11)
.sym _restgpr_28, global
	lwz r28, -0x10(r11)
.sym _restgpr_29, global
	lwz r29, -0xc(r11)
.sym _restgpr_30, global
	lwz r30, -0x8(r11)
.sym _restgpr_31, global
	lwz r31, -0x4(r11)
	blr
.endfn __restore_gpr
