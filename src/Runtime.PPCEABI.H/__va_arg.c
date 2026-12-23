/* __va_arg of the Metrowerks PowerPC EABI runtime (0x801B3188). CodeWarrior code inside SN's library area:
 * the CodeWarrior-built SDK needs it, and it matches with GC/1.2.5n, not with the 1.3 compilers.
 *
 * Adapted from zeldaret/tww's Runtime/Src/__va_arg.c (CC0). This build differs from it in two ways: the type
 * is an unsigned byte, and type 4 is served from input_arg_area, rounded up to 16 bytes. The declarations are
 * repeated here because include/msl/__va_arg.h declares the second parameter as int. */

typedef signed long s32;
typedef unsigned long u32;

typedef struct __va_list_struct {
	char gpr;
	char fpr;
	char reserved[2];
	char* input_arg_area;
	char* reg_save_area;
} _va_list_struct;

typedef _va_list_struct __va_list[1];
#define va_list __va_list

/* Nothing in this DOL calls __va_arg, so the linker would drop it. */
#pragma force_active on

/* Returns the address of the next variable argument of the given type and advances the list. */
void* __va_arg(va_list v_list, unsigned char type) {
	char* addr;
	char* reg      = &(v_list->gpr);
	s32 g_reg      = v_list->gpr;
	s32 maxsize    = 8;
	s32 size       = 4;
	s32 increment  = 1;
	s32 even       = 0;
	s32 fpr_offset = 0;
	s32 regsize    = 4;

	if (type == 4) {
		addr                   = v_list->input_arg_area;
		addr                   = (char*)(((u32)(addr) + ((16) - 1)) & ~((16) - 1));
		v_list->input_arg_area = addr + 16;
		return addr;
	}
	if (type == 3) {
		reg        = &(v_list->fpr);
		g_reg      = v_list->fpr;
		size       = 8;
		fpr_offset = 32;
		regsize    = 8;
	}
	if (type == 2) {
		size = 8;
		maxsize--;
		if (g_reg & 1)
			even = 1;
		increment = 2;
	}
	if (g_reg < maxsize) {
		g_reg += even;
		addr = v_list->reg_save_area + fpr_offset + (g_reg * regsize);
		*reg = g_reg + increment;
	} else {
		*reg                   = 8;
		addr                   = v_list->input_arg_area;
		addr                   = (char*)(((u32)(addr) + ((size) - 1)) & ~((size) - 1));
		v_list->input_arg_area = addr + size;
	}
	if (type == 0)
		addr = *((char**)addr);

	return addr;
}

#pragma force_active reset
