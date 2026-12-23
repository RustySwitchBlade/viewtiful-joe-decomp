/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
asm void fn_801F1908(void) {
    nofralloc
    lwz r0, 0x0(r5)
    lis r11, 0xff
    lis r10, 0x1
    ori r11, r11, 0xff
    ori r10, r10, 0x1
    srwi r7, r0, 8
    and r8, r0, r11
    lbz r9, 0x4(r5)
    and r7, r7, r11
    add r7, r7, r8
    rlwimi r9, r0, 8, 8, 15
    add r8, r8, r9
    add r7, r7, r10
    add r8, r8, r10
    lwzux r0, r5, r6
    srwi r7, r7, 1
    srwi r8, r8, 1
    and r7, r7, r11
    and r8, r8, r11
    slwi r7, r7, 8
    or r9, r7, r8
    stw r9, 0x0(r3)
    srwi r7, r0, 8
    and r8, r0, r11
    lbz r9, 0x4(r5)
    and r7, r7, r11
    add r7, r7, r8
    rlwimi r9, r0, 8, 8, 15
    add r8, r8, r9
    add r7, r7, r10
    add r8, r8, r10
    lwzux r0, r5, r6
    srwi r7, r7, 1
    srwi r8, r8, 1
    and r7, r7, r11
    and r8, r8, r11
    slwi r7, r7, 8
    or r9, r7, r8
    stwux r9, r3, r4
    srwi r7, r0, 8
    and r8, r0, r11
    lbz r9, 0x4(r5)
    and r7, r7, r11
    add r7, r7, r8
    rlwimi r9, r0, 8, 8, 15
    add r8, r8, r9
    add r7, r7, r10
    add r8, r8, r10
    lwzux r0, r5, r6
    srwi r7, r7, 1
    srwi r8, r8, 1
    and r7, r7, r11
    and r8, r8, r11
    slwi r7, r7, 8
    or r9, r7, r8
    stwux r9, r3, r4
    srwi r7, r0, 8
    and r8, r0, r11
    lbz r9, 0x4(r5)
    and r7, r7, r11
    add r7, r7, r8
    rlwimi r9, r0, 8, 8, 15
    add r8, r8, r9
    add r7, r7, r10
    add r8, r8, r10
    srwi r7, r7, 1
    srwi r8, r8, 1
    and r7, r7, r11
    and r8, r8, r11
    slwi r7, r7, 8
    or r9, r7, r8
    stwx r9, r3, r4
    blr
}
