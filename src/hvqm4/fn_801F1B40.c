/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
asm void fn_801F1B40(void) {
    nofralloc
    stwu r1, -0x10(r1)
    stw r31, 0xc(r1)
    lwz r0, 0x0(r5)
    lis r31, 0xff
    lis r12, 0x2
    lbz r11, 0x4(r5)
    ori r31, r31, 0xff
    ori r12, r12, 0x2
    and r8, r0, r31
    srwi r7, r0, 8
    rlwimi r11, r0, 8, 8, 15
    and r7, r7, r31
    lwzux r0, r5, r6
    add r7, r7, r8
    add r8, r8, r11
    lbz r11, 0x4(r5)
    and r10, r0, r31
    srwi r9, r0, 8
    rlwimi r11, r0, 8, 8, 15
    and r9, r9, r31
    add r9, r9, r10
    add r10, r10, r11
    add r7, r7, r9
    add r8, r8, r10
    add r7, r7, r12
    add r8, r8, r12
    srwi r7, r7, 2
    srwi r8, r8, 2
    lwzux r0, r5, r6
    and r7, r7, r31
    and r8, r8, r31
    lbz r11, 0x4(r5)
    slwi r7, r7, 8
    or r7, r7, r8
    stw r7, 0x0(r3)
    and r8, r0, r31
    srwi r7, r0, 8
    rlwimi r11, r0, 8, 8, 15
    and r7, r7, r31
    add r7, r7, r8
    add r8, r8, r11
    add r9, r9, r7
    add r10, r10, r8
    add r9, r9, r12
    add r10, r10, r12
    srwi r9, r9, 2
    srwi r10, r10, 2
    lwzux r0, r5, r6
    and r9, r9, r31
    and r10, r10, r31
    lbz r11, 0x4(r5)
    slwi r9, r9, 8
    or r9, r10, r9
    stwux r9, r3, r4
    and r10, r0, r31
    srwi r9, r0, 8
    rlwimi r11, r0, 8, 8, 15
    and r9, r9, r31
    add r9, r9, r10
    add r10, r10, r11
    add r7, r9, r7
    add r8, r10, r8
    add r7, r7, r12
    add r8, r8, r12
    srwi r7, r7, 2
    srwi r8, r8, 2
    lwzux r0, r5, r6
    and r7, r7, r31
    and r8, r8, r31
    lbz r11, 0x4(r5)
    slwi r7, r7, 8
    or r7, r8, r7
    stwux r7, r3, r4
    and r8, r0, r31
    srwi r7, r0, 8
    rlwimi r11, r0, 8, 8, 15
    and r7, r7, r31
    add r7, r7, r8
    add r8, r8, r11
    add r9, r9, r7
    add r10, r10, r8
    add r9, r9, r12
    add r10, r10, r12
    srwi r9, r9, 2
    srwi r10, r10, 2
    and r9, r9, r31
    and r10, r10, r31
    slwi r9, r9, 8
    or r9, r10, r9
    stwx r9, r3, r4
    lwz r31, 0xc(r1)
    addi r1, r1, 0x10
    blr
}
