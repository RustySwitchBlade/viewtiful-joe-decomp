/* The jumps from SN's cc1.exe into libmcc.c, which says more. Derived from GNU CC 2.95, Copyright (C) Free Software
 * Foundation, Inc.; GNU General Public License, version 2 or later: LICENSES/GPL-2.0.txt.
 * SPDX-License-Identifier: GPL-2.0-or-later */
    .intel_syntax noprefix
    .text
    .globl hook_exp, hook_flag, hook_truthop, hook_cost, hook_store_flag, hook_refs, fp_mode_class, ready_cost, emit_store_flag
hook_exp:                       /* at 4fc43c: mov eax, [reload_completed] */
    push ebp
    push esi
    call libm_exp
    add esp, 8
    mov eax, [reload_completed]
    jmp ret_exp
hook_flag:                      /* at 4fc67b */
    push ebp
    push esi
    push ebx
    call libm_store_flag_ok
    add esp, 12
    test eax, eax
    jns ret_flag_ok
    jmp ret_flag_no
hook_truthop:                   /* at 499e54: esi = lhs, edi = rhs */
    push edi
    push esi
    push dword ptr [esp + 0xa8]
    push dword ptr [esp + 0xa8]
    call libm_truthop
    add esp, 16
    test eax, eax
    jnz ret_truthop_done
    mov eax, [esi + 0x10]
    mov ebx, [edi + 0x10]
    jmp ret_truthop
hook_cost:                      /* at the start of result_ready_cost */
    jmp libm_ready_cost
ready_cost:                     /* the original function: its first two instructions, then the rest */
    push esi
    mov esi, [esp + 8]
    jmp ready_cost_rest
hook_store_flag:                /* at the start of emit_store_flag */
    jmp libm_store_flag
hook_refs:                      /* the call of count_reg_references(PATTERN (insn)) in recompute_reg_usage */
    jmp libm_count_refs
emit_store_flag:                /* the original function: its first two instructions, then the rest */
    sub esp, 8
    mov eax, [esp + 12]
    jmp emit_store_flag_rest
    .align 4
fp_mode_class:                  /* mode_class as HARD_REGNO_MODE_OK sees it for an FP register: DImode is allowed */
    .long 0, 3, 1, 3, 1, 3, 1, 3, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 0, 4, 0
