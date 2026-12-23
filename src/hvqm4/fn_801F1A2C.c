/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
asm void fn_801F1A2C(void) {
    nofralloc
    lwz r0, 0x0(r5)
    lis r12, 0xff
    lis r11, 0x1
    ori r12, r12, 0xff
    ori r11, r11, 0x1
    srwi r7, r0, 8
    and r8, r0, r12
    lwzux r0, r5, r6
    and r7, r7, r12
    srwi r9, r0, 8
    and r10, r0, r12
    and r9, r9, r12
    add r7, r7, r11
    add r7, r7, r9
    srwi r7, r7, 1
    add r8, r8, r11
    add r8, r8, r10
    srwi r8, r8, 1
    lwzux r0, r5, r6
    and r7, r7, r12
    and r8, r8, r12
    slwi r7, r7, 8
    or r7, r7, r8
    stw r7, 0x0(r3)
    srwi r7, r0, 8
    and r8, r0, r12
    and r7, r7, r12
    add r9, r9, r11
    add r9, r9, r7
    srwi r9, r9, 1
    add r10, r10, r11
    add r10, r10, r8
    srwi r10, r10, 1
    lwzux r0, r5, r6
    and r9, r9, r12
    and r10, r10, r12
    slwi r9, r9, 8
    or r9, r9, r10
    stwux r9, r3, r4
    srwi r9, r0, 8
    and r10, r0, r12
    and r9, r9, r12
    add r7, r7, r11
    add r7, r7, r9
    srwi r7, r7, 1
    add r8, r8, r11
    add r8, r8, r10
    srwi r8, r8, 1
    lwzx r0, r5, r6
    and r7, r7, r12
    and r8, r8, r12
    slwi r7, r7, 8
    or r7, r7, r8
    stwux r7, r3, r4
    srwi r7, r0, 8
    and r8, r0, r12
    and r7, r7, r12
    add r9, r9, r11
    add r9, r9, r7
    srwi r9, r9, 1
    add r10, r10, r11
    add r10, r10, r8
    srwi r10, r10, 1
    and r9, r9, r12
    and r10, r10, r12
    slwi r9, r9, 8
    or r9, r9, r10
    stwx r9, r3, r4
    blr
}
