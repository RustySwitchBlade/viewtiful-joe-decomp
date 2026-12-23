.include "macros.inc"

# The model code's vertex transform (0x801A5588..0x801A55DC), hand-written with the CPU's paired-single
# instructions. The game's compiler (ProDG 3.8.1) can't produce it from C: it has no ps_madds0/1, can't load or store
# through GQR6 and can't write a GQR. The only caller is fn_801A6B70.
# equivalents/vertex_transform.c says the same in plain C; it is not part of the build.

.text

# fn_801A5588: sets the format of the vertices that fn_801A5590 reads and writes.
# In:   r3 = the value for GQR6, bits counted from the lowest: the type (7 = s16) in bits 16-18 (loads) and 0-2
#       (stores), and how many of a coordinate's bits are its fraction in bits 24-29 (loads) and 8-13 (stores)
.fn fn_801A5588, global
	mtspr GQR6, r3
	blr
.endfn fn_801A5588

# fn_801A5590: out = matrix * in, for one vertex.
# In:   r3 = matrix, 12 floats column by column: x's, y's and z's factors, then the offset
#       r4 = the vertex, three numbers in GQR6's format; r5 = where the result goes, in the same format
# Each column is in a pair of registers, (x, y) and (z, -); f8 = (x, y) and f9 = (z, 1) of the vertex.
.fn fn_801A5590, global
	psq_l f0, 0x0(r3), 0, qr0
	psq_l f1, 0x8(r3), 1, qr0
	psq_l f2, 0xc(r3), 0, qr0
	psq_l f3, 0x14(r3), 1, qr0
	psq_l f4, 0x18(r3), 0, qr0
	psq_l f5, 0x20(r3), 1, qr0
	psq_l f6, 0x24(r3), 0, qr0
	psq_l f7, 0x2c(r3), 1, qr0
	psq_lu f8, 0x0(r4), 0, qr6
	psq_lu f9, 0x4(r4), 1, qr6
	ps_madds0 f12, f0, f8, f6       # x * column 0 + column 3
	ps_madds0 f13, f1, f8, f7
	ps_madds1 f12, f2, f8, f12      # + y * column 1
	ps_madds1 f13, f3, f8, f13
	ps_madds0 f12, f4, f9, f12      # + z * column 2
	ps_madds0 f13, f5, f9, f13
	psq_stu f12, 0x0(r5), 0, qr6
	psq_stu f13, 0x4(r5), 1, qr6
	blr
.endfn fn_801A5590
