/* What the compiler that built libm did differently from SN's cc1.exe 3.8.1. tools/prodg_libm.py puts this into a
 * copy of that program (build/compilers/ProDG/3.8.1-libm); the original stays as it is.
 *
 * libm (0x801B40E4..0x801B7E04, 0x801F5620..0x801F673C) came as a prebuilt library. Its code fits GCC 2.95 with
 * SN's own options and the rs6000 port's original settings. 3.8.1 differs from those in these ways:
 *   - BRANCH_COST is 0 instead of 3, so the host compiler left out every `if (BRANCH_COST > n)` block;
 *   - compares, FP operations and double multiplies of the 750 have latency 1, 1 and 2 instead of 3, 3 and 4;
 *   - an FP register may not hold a 64-bit integer (HARD_REGNO_MODE_OK);
 *   - the register fctiwz writes is counted as a whole store, not as one in parts.
 * This is a reconstruction from the library's code. The build SN really used has not been found.
 *
 * The functions follow jump.c, fold-const.c, expmed.c, flow.c and rs6000.md of GCC 2.95 and call the compiler's
 * own routines, whose addresses prodg_libm.py gives to the linker.
 *
 * They are derived from GNU CC, which is Copyright (C) Free Software Foundation, Inc. So this file, hooks.s and
 * code.txt (the two of them compiled) are under the GNU General Public License, version 2 or later, without any
 * warranty: LICENSES/GPL-2.0.txt.
 * SPDX-License-Identifier: GPL-2.0-or-later */
typedef struct rtx_def *rtx;
struct rtx_def {
    unsigned short code, pad;
    signed char mode, flags[3];
    union { int i; rtx x; } u[8];
};
typedef struct tree_node *tree;
struct tree_node {
    tree chain, type;
    unsigned flags; /* tree code in the low byte */
    unsigned w[8];
};

enum { INSN = 0x1d, PARALLEL = 0x24, SET = 0x2b, CLOBBER = 0x2d, CONST_INT = 0x31, REG = 0x36, SUBREG = 0x38 };
#define PREV_INSN(I) ((I)->u[1].x)
#define NEXT_INSN(I) ((I)->u[2].x)
#define PATTERN(I) ((I)->u[3].x)
#define INSN_CODE(I) ((I)->u[4].i)
#define REG_NOTES(I) ((I)->u[6].x)
#define JUMP_LABEL(I) ((I)->u[7].x)
#define XEXP(e, n) ((e)->u[n].x)

extern int reload_completed, rs6000_cpu;
extern struct rtx_def const0;
extern const char tree_code_type[];
extern rtx next_nonnote_insn(rtx), next_active_insn(rtx), prev_active_insn(rtx), single_set(rtx), gen_reg_rtx(int);
extern rtx get_insns(void), emit_insns_after(rtx, rtx);
extern int simplejump_p(rtx), side_effects_p(rtx), may_trap_p(rtx), rtx_cost(rtx, int), max_reg_num(void);
extern int can_reverse_comparison_p(rtx, rtx), get_attr_type(rtx), ready_cost(rtx);
extern void start_sequence(void), end_sequence(void), emit_move_insn(rtx, rtx), delete_insn(rtx);
extern void emit_insn_after_with_line_notes(rtx, rtx, rtx), reg_scan_update(rtx, rtx, int);
extern tree build(int, tree, tree, tree), size_int(int, int, int);
extern void *sub_optab, *xor_optab, *ior_optab, *abs_optab, *neg_optab;
extern void count_reg_references(rtx);
extern int flag_expensive_optimizations, swap_condition(int);
extern const int mode_class[], mode_size[];
extern struct rtx_def const1;
extern rtx get_last_insn(void), expand_unop(int, void *, rtx, rtx, int), expand_binop(int, void *, rtx, rtx, rtx, int, int);
extern rtx expand_shift(int, int, rtx, tree, rtx, int), emit_store_flag(rtx, int, rtx, rtx, int, int, int);
extern void delete_insns_since(rtx), convert_move(rtx, rtx, int);
rtx libm_store_flag(rtx, int, rtx, rtx, int, int, int);

/* Local variables of jump_optimize_1, by their place in its frame. */
#define L(off) (((rtx *) fp)[(off) / 4])
#define V(off) (((int *) fp)[(off) / 4])
#define reallabelprev L(-0x18)
#define this_is_simplejump V(-0x1c)
#define this_is_condjump V(-0x30)
#define old_max_reg V(-0x28)
#define after_regscan V(0x14)
#define next L(-0xc)
#define temp1 L(-0x8)
#define temp3 L(-0x10)
#define temp4 L(0x10)

/* `if (...) x = exp;` becomes `t = exp; if (...) x = t;` (BRANCH_COST >= 3). */
__attribute__((cdecl)) void libm_exp(rtx insn, char *fp) {
    rtx temp, set, dest, src, new, t;
    if (reload_completed || !this_is_condjump || this_is_simplejump)
        return;
    temp = next_nonnote_insn(insn);
    if (!temp || temp->code != INSN || REG_NOTES(temp))
        return;
    if (reallabelprev != temp) {
        t = next_active_insn(temp);
        if (!t || !simplejump_p(t) || JUMP_LABEL(t) != JUMP_LABEL(insn))
            return;
    }
    set = single_set(temp);
    if (!set || (dest = XEXP(set, 0))->code != REG)
        return;
    src = XEXP(set, 1);
    if (src->code == REG || src->code == SUBREG || src->code == CONST_INT || side_effects_p(src) || may_trap_p(src)
        || rtx_cost(src, SET) >= 10)
        return;
    new = gen_reg_rtx(dest->mode);
    XEXP(set, 0) = new;
    INSN_CODE(temp) = -1;
    start_sequence();
    emit_move_insn(dest, new);
    t = get_insns();
    end_sequence();
    next = emit_insns_after(t, insn);
    emit_insn_after_with_line_notes(PATTERN(temp), PREV_INSN(insn), temp);
    delete_insn(temp);
    reallabelprev = prev_active_insn(JUMP_LABEL(insn));
    if (after_regscan) {
        reg_scan_update(insn, NEXT_INSN(next), old_max_reg);
        old_max_reg = max_reg_num();
    }
}

/* Whether `x = a; if (...) x = b;` may use a store-flag insn. Returns reversep, or -1 for no. */
__attribute__((cdecl)) int libm_store_flag_ok(rtx temp2, rtx insn, char *fp) {
    int a, b, rev = 0;
    if (temp3->code != CONST_INT)
        temp3 = temp1; /* BRANCH_COST >= 3 */
    if (temp2 == &const0)
        return 0;
    if (temp3 == &const0 && (rev = can_reverse_comparison_p(temp4, insn)))
        return rev;
    if (temp2->code == CONST_INT && temp3->code == CONST_INT) {
        a = temp2->u[0].i;
        b = temp3->u[0].i;
        if ((a & b) != a && (a & b) == b)
            rev = can_reverse_comparison_p(temp4, insn);
    }
    return rev; /* BRANCH_COST >= 3 */
}

static int simple_operand_p(tree e) {
    unsigned c;
    while ((c = e->flags & 0xff) == 0x69 || c == 0x6a) {
        tree in = (tree) e->w[1];
        if ((unsigned char) e->type->w[6] != (unsigned char) in->type->w[6]) /* TYPE_MODE */
            break;
        e = in;
    }
    if (tree_code_type[c] == 'c')
        return 1;
    return tree_code_type[c] == 'd'
           && !(e->flags & (1 << 11 | 1 << 12 | 1 << 19))             /* addressable, volatile, public */
           && !(e->w[4] & (1 << 8 | 1 << 9))                          /* external, nonlocal */
           && (!(e->flags & 1 << 18) || (e->w[4] & 1 << 10));         /* static, register */
}

/* fold_truthop: evaluate a simple right-hand side unconditionally (BRANCH_COST >= 2). */
__attribute__((cdecl)) tree libm_truthop(int code, tree type, tree lhs, tree rhs) {
    tree l = (tree) rhs->w[1], r = (tree) rhs->w[2];
    unsigned t = l->type->flags & 0xff;
    if ((t == 7 || (t >= 10 && t <= 12)) && simple_operand_p(l) && simple_operand_p(r)) /* INTEGRAL_TYPE_P */
        return build(code, type, lhs, rhs);
    return 0;
}

/* The end of emit_store_flag: what to do when there is no scc insn (BRANCH_COST > 0; LE and GT, > 1). */
enum { NE = 0x5f, EQ, GE, GT, LE, LT, GEU, GTU, LEU, LTU, OPTAB_WIDEN = 2, RSHIFT_EXPR = 0x51 };
__attribute__((cdecl)) rtx libm_store_flag(rtx target, int code, rtx op0, rtx op1, int mode, int unsignedp, int normalizep) {
    rtx last, sub, tem = emit_store_flag(target, code, op0, op1, mode, unsignedp, normalizep);
    tree bits;
    if (tem)
        return tem;
    if (op0->code == CONST_INT && op1->code != CONST_INT) {
        tem = op0, op0 = op1, op1 = tem;
        code = swap_condition(code);
    }
    if (!mode)
        mode = op0->mode;
    if (mode_class[mode] != 1 || mode_size[mode] != 4) /* MODE_INT; libm only compares words */
        return 0;
    if (op1 == &const1) {
        if (code == LT) code = LE, op1 = &const0;
        else if (code == GE) code = GT, op1 = &const0;
        else if (code == GEU) code = NE, op1 = &const0;
        else if (code == LTU) code = EQ, op1 = &const0;
    }
    last = get_last_insn();
    sub = !flag_expensive_optimizations && target->mode == mode ? target : 0;
    if ((code == EQ || code == NE) && op1 != &const0) {
        tem = expand_binop(mode, xor_optab, op0, op1, sub, 1, OPTAB_WIDEN);
        tem = libm_store_flag(target, code, tem, &const0, mode, unsignedp, normalizep);
        if (!tem)
            delete_insns_since(last);
        return tem;
    }
    if (op1 != &const0 || (code != EQ && code != NE && code != LE && code != GT))
        return 0;
    if (!normalizep)
        normalizep = 1;
    bits = size_int(31, 0, 0);
    if (code == LE) { /* A | (A - 1) */
        tem = expand_binop(mode, sub_optab, op0, &const1, sub, 0, OPTAB_WIDEN);
        tem = expand_binop(mode, ior_optab, op0, tem, sub, 0, OPTAB_WIDEN);
    } else if (code == GT) { /* (A >> 31) - A */
        tem = expand_shift(RSHIFT_EXPR, mode, op0, bits, sub, 0);
        tem = expand_binop(mode, sub_optab, tem, op0, sub, 0, OPTAB_WIDEN);
    } else {
        tem = expand_unop(mode, abs_optab, op0, sub, 1);
        tem = code == EQ ? expand_binop(mode, sub_optab, tem, &const1, sub, 0, OPTAB_WIDEN)
                         : expand_unop(mode, neg_optab, tem, sub, 0);
    }
    tem = expand_shift(RSHIFT_EXPR, mode, tem, bits, sub, normalizep == 1);
    if (target->mode != mode)
        convert_move(target, tem, 0);
    else if (!sub)
        emit_move_insn(target, tem);
    else
        return tem;
    return target;
}

/* recompute_reg_usage: count the register a double-to-int conversion (fctiwz, unspec 30) writes once more, as GCC
 * does for a register that is stored in parts. The library's register choices show it was counted that way. */
__attribute__((cdecl)) void libm_count_refs(rtx pat) {
    count_reg_references(pat);
    if (pat->code == SET && XEXP(pat, 1)->code == 0x27 /* UNSPEC */ && XEXP(pat, 1)->u[1].i == 30)
        count_reg_references(XEXP(pat, 0));
}

/* rs6000.md, latencies of the ppc750: compare 3, fp 3, dmul 4. SN's cc1.exe has 1, 1 and 2. For fpcompare the
 * library only shows that it is 3 or more; 5 is what cc1.exe has for the rios2. */
__attribute__((cdecl)) int libm_ready_cost(rtx insn) {
    int c = ready_cost(insn);
    if (rs6000_cpu == 9) {
        int type = get_attr_type(insn);
        if (type == 8 || type == 9 || type == 12) /* compare, delayed_compare, fp */
            c = 3;
        if (type == 10) /* fpcompare */
            c = 5;
        if (type == 13) /* dmul */
            c = 4;
    }
    return c;
}
