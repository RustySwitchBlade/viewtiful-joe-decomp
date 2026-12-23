/* The Dolphin SDK's AXFX library, reverb_hi_4ch.c: the high-quality reverb for a Dolby Pro
   Logic II auxiliary bus (four channels, no crosstalk). 0x801D8FE8..0x801D9F20.

   HandleReverb is written in assembly in the original, so it is assembly here too. */
#include "dolphin/types.h"
#include "dolphin/os/OS.h"

void* memset(void* dst, int value, u32 size);
f32 powf(f32 base, f32 exponent);

typedef struct AXFX_BUFFERUPDATE_DPL2 {
    s32* left;
    s32* right;
    s32* leftSurround;
    s32* rightSurround;
} AXFX_BUFFERUPDATE_DPL2;

typedef struct _SND_REVDPL2_DELAYLINE {
    s32 inPoint;    /* 0x00, byte offsets */
    s32 outPoint;   /* 0x04 */
    s32 length;     /* 0x08 */
    f32* inputs;    /* 0x0C */
    f32 lastOutput; /* 0x10 */
} _SND_REVDPL2_DELAYLINE;

typedef struct _SND_REVDPL2_WORK {
    _SND_REVDPL2_DELAYLINE AP[12]; /* 0x000 */
    _SND_REVDPL2_DELAYLINE C[12];  /* 0x0F0 */
    f32 allPassCoeff;              /* 0x1E0 */
    f32 combCoef[12];              /* 0x1E4 */
    f32 lpLastout[4];              /* 0x214 */
    f32 level;                     /* 0x224 */
    f32 damping;                   /* 0x228 */
    s32 preDelayTime;              /* 0x22C */
    f32 unk230;                    /* 0x230, never written; crosstalk in the 3-channel version */
    f32* preDelayLine[4];          /* 0x234 */
    f32* preDelayPtr[4];           /* 0x244 */
} _SND_REVDPL2_WORK;

typedef struct AXFX_REVERBDPL2 {
    _SND_REVDPL2_WORK rv;
    u8 tempDisableFX; /* 0x254 */
    f32 coloration;   /* 0x258 */
    f32 mix;          /* 0x25C */
    f32 time;         /* 0x260 */
    f32 damping;      /* 0x264 */
    f32 preDelay;     /* 0x268 */
} AXFX_REVERBDPL2;

extern void* (*__AXFXAlloc)(u32);
extern void (*__AXFXFree)(void*);

static void DLsetdelay(_SND_REVDPL2_DELAYLINE* dl, s32 lag) {
    dl->outPoint = dl->inPoint - (lag * sizeof(f32));
    while (dl->outPoint < 0) {
        dl->outPoint += dl->length;
    }
}

/* The buffer pointer goes through a local before memset. With memset(dl->inputs, ...)
   written directly the instructions are the same but ReverbDPL2Create keeps rv and k in the
   two lowest saved registers instead of the two highest: the local is merged into r3 and
   counts as one more neighbour for every value alive there, which is what tips this
   compiler's register colouring. Whether the original spelled it this way is not known. */
static void DLcreate(_SND_REVDPL2_DELAYLINE* dl, s32 len) {
    f32* inputs;

    dl->length = len * sizeof(f32);
    dl->inputs = (f32*)__AXFXAlloc(len * sizeof(f32));
    inputs = dl->inputs;
    memset(inputs, 0, len * sizeof(f32));
    dl->lastOutput = 0.0f;
    DLsetdelay(dl, len >> 1);
    dl->inPoint = 0;
    dl->outPoint = 0;
}

static void DLdelete(_SND_REVDPL2_DELAYLINE* dl) {
    __AXFXFree(dl->inputs);
}

static BOOL ReverbDPL2Create(_SND_REVDPL2_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay) {
    static s32 lens[9] = {1789, 1999, 2333, 433, 149, 47, 73, 67, 71};
    u8 k;
    u8 i;

    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f || mix > 1.0f ||
        damping < 0.0f || damping > 1.0f || predelay < 0.0f || predelay > 0.1f) {
        return FALSE;
    }

    memset(rv, 0, sizeof(_SND_REVDPL2_WORK));

    for (k = 0; k < 4; k++) {
        for (i = 0; i < 3; i++) {
            DLcreate(&rv->C[i + k * 3], lens[i] + 2);
            DLsetdelay(&rv->C[i + k * 3], lens[i]);
            rv->combCoef[i + k * 3] = powf(10.0f, (lens[i] * -3) / (32000.0f * time));
        }
        for (i = 0; i < 2; i++) {
            DLcreate(&rv->AP[i + k * 3], lens[i + 3] + 2);
            DLsetdelay(&rv->AP[i + k * 3], lens[i + 3]);
        }
        DLcreate(&rv->AP[k * 3 + 2], lens[k + 5] + 2);
        DLsetdelay(&rv->AP[k * 3 + 2], lens[k + 5]);
        rv->lpLastout[k] = 0.0f;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = 1.0f - (rv->damping * 0.8f + 0.05f);

    if (predelay != 0.0f) {
        rv->preDelayTime = predelay * 32000.0f;
        for (i = 0; i < 4; i++) {
            rv->preDelayLine[i] = (f32*)__AXFXAlloc(rv->preDelayTime * sizeof(f32));
            memset(rv->preDelayLine[i], 0, rv->preDelayTime * sizeof(f32));
            rv->preDelayPtr[i] = rv->preDelayLine[i];
        }
    } else {
        rv->preDelayTime = 0;
        for (i = 0; i < 4; i++) {
            rv->preDelayPtr[i] = NULL;
            rv->preDelayLine[i] = NULL;
        }
    }
    return TRUE;
}

static BOOL ReverbDPL2Modify(_SND_REVDPL2_WORK* rv, f32 coloration, f32 time, f32 mix, f32 damping, f32 predelay) {
    u8 i;

    if (coloration < 0.0f || coloration > 1.0f || time < 0.01f || time > 10.0f || mix < 0.0f || mix > 1.0f ||
        damping < 0.0f || damping > 1.0f || predelay < 0.0f || predelay > 100.0f) {
        return FALSE;
    }

    rv->allPassCoeff = coloration;
    rv->level = mix;
    rv->damping = damping;
    if (rv->damping < 0.05f) {
        rv->damping = 0.05f;
    }
    rv->damping = 1.0f - (rv->damping * 0.8f + 0.05f);

    for (i = 0; i < 12; i++) {
        DLdelete(&rv->AP[i]);
    }
    for (i = 0; i < 12; i++) {
        DLdelete(&rv->C[i]);
    }
    if (rv->preDelayTime != 0) {
        for (i = 0; i < 4; i++) {
            __AXFXFree(rv->preDelayLine[i]);
        }
    }
    return ReverbDPL2Create(rv, coloration, time, mix, damping, predelay);
}


static const f32 value0_3 = 0.3f;
static const f32 value0_6 = 0.6f;
static const double i2fMagic = 4503601774854144.0;

static asm void HandleReverb(s32* sptr, _SND_REVDPL2_WORK* rv, s32 k) {
    nofralloc
    stwu r1, -0xc0(r1)
    stmw r14, 0x8(r1)
    stfd f14, 0x60(r1)
    stfd f15, 0x68(r1)
    stfd f16, 0x70(r1)
    stfd f17, 0x78(r1)
    stfd f18, 0x80(r1)
    stfd f19, 0x88(r1)
    stfd f20, 0x90(r1)
    stfd f21, 0x98(r1)
    stfd f22, 0xa0(r1)
    stfd f23, 0xa8(r1)
    stfd f24, 0xb0(r1)
    stfd f25, 0xb8(r1)
    stw r5, 0x50(r1)
    stw r4, 0x54(r1)
    lis r31, value0_3@ha
    lfs f6, value0_3@l(r31)
    lis r31, value0_6@ha
    lfs f9, value0_6@l(r31)
    lis r31, i2fMagic@ha
    lfd f5, i2fMagic@l(r31)
    lfs f2, 0x1e0(r4)
    lfs f15, 0x228(r4)
    lfs f8, 0x224(r4)
    fmuls f3, f8, f9
    fsubs f4, f9, f3
    slwi r30, r5, 1
    add r30, r30, r5
    mulli r31, r30, 0x14
    addi r29, r4, 0xf0
    add r29, r29, r31
    addi r27, r4, 0x0
    add r27, r27, r31
    slwi r31, r30, 2
    add r31, r31, r4
    lfs f22, 0x1e4(r31)
    lfs f23, 0x1e8(r31)
    lfs f24, 0x1ec(r31)
    slwi r31, r5, 2
    add r31, r31, r4
    lfs f25, 0x214(r31)
    lwz r31, 0x22c(r4)
    lis r30, 0x4330
    stw r30, 0x58(r1)
    subi r22, r31, 0x1
    slwi r22, r22, 2
    slwi r28, r5, 2
    add r28, r28, r4
    cmpwi cr7, r31, 0x0
    lwz r21, 0x0(r29)
    lwz r20, 0x4(r29)
    lwz r19, 0x14(r29)
    lwz r18, 0x18(r29)
    lwz r17, 0x28(r29)
    lwz r16, 0x2c(r29)
    lfs f16, 0x10(r29)
    lfs f17, 0x24(r29)
    lfs f18, 0x38(r29)
    lwz r25, 0x8(r29)
    lwz r24, 0x1c(r29)
    lwz r23, 0x30(r29)
    lwz r4, 0xc(r29)
    lwz r5, 0x20(r29)
    lwz r6, 0x34(r29)
    lwz r12, 0x0(r27)
    lwz r11, 0x4(r27)
    lwz r10, 0x14(r27)
    lwz r9, 0x18(r27)
    lwz r8, 0x28(r27)
    lwz r7, 0x2c(r27)
    lfs f19, 0x10(r27)
    lfs f20, 0x24(r27)
    lfs f21, 0x38(r27)
    lwz r15, 0x8(r27)
    lwz r14, 0x1c(r27)
    lwz r30, 0x0(r3)
    xoris r30, r30, 0x8000
    stw r30, 0x5c(r1)
    lfd f12, 0x58(r1)
    fsubs f12, f12, f5
    li r31, 0x9f
    mtctr r31
L1:
    fmr f13, f12
    beq cr7, L3
    lwz r30, 0x234(r28)
    lwz r29, 0x244(r28)
    add r31, r22, r30
    addi r29, r29, 0x4
    lfs f13, -0x4(r29)
    cmpw r29, r31
    stfs f12, -0x4(r29)
    bne+ L2
    mr r29, r30
L2:
    stw r29, 0x244(r30)
L3:
    fmadds f8, f22, f16, f13
    lwzu r29, 0x4(r3)
    fmadds f9, f23, f17, f13
    stfsx f8, r4, r21
    addi r21, r21, 0x4
    stfsx f9, r5, r19
    lfsx f14, r4, r20
    addi r20, r20, 0x4
    lfsx f17, r5, r18
    cmpw r21, r25
    cmpw cr1, r20, r25
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f16, f14
    cmpw cr5, r19, r24
    fadds f14, f14, f17
    cmpw cr6, r18, r24
    bne+ L4
    li r21, 0x0
L4:
    fmadds f8, f24, f18, f13
    bne+ cr1, L5
    li r20, 0x0
L5:
    stfsx f8, r6, r17
    addi r17, r17, 0x4
    bne+ cr5, L6
    li r19, 0x0
L6:
    lfsx f18, r6, r16
    addi r16, r16, 0x4
    cmpw r17, r23
    bne+ cr6, L7
    li r18, 0x0
L7:
    fadds f14, f14, f18
    cmpw cr1, r16, r23
    lwz r26, 0xc(r27)
    fmadds f9, f2, f19, f14
    bne+ L8
    li r17, 0x0
L8:
    bne+ cr1, L9
    li r16, 0x0
L9:
    xoris r29, r29, 0x8000
    stfsx f9, r26, r12
    fnmsubs f14, f2, f9, f19
    addi r12, r12, 0x4
    lfsx f19, r26, r11
    cmpw cr5, r12, r15
    addi r11, r11, 0x4
    lwz r26, 0x20(r27)
    cmpw cr6, r11, r15
    fmadds f8, f2, f20, f14
    bne+ cr5, L10
    li r12, 0x0
L10:
    stw r29, 0x5c(r1)
    stfsx f8, r26, r10
    fnmsubs f14, f2, f8, f20
    addi r10, r10, 0x4
    bne+ cr6, L11
    li r11, 0x0
L11:
    lfsx f20, r26, r9
    cmpw r10, r14
    fmuls f14, f14, f6
    addi r9, r9, 0x4
    cmpw cr1, r9, r14
    lfd f10, 0x58(r1)
    fmadds f14, f15, f25, f14
    bne+ L12
    li r10, 0x0
L12:
    lwz r26, 0x34(r27)
    fmadds f9, f2, f21, f14
    fmr f25, f14
    bne+ cr1, L13
    li r9, 0x0
L13:
    stfsx f9, r26, r8
    fnmsubs f14, f2, f9, f21
    lwz r31, 0x30(r27)
    fmuls f8, f4, f12
    lfsx f21, r26, r7
    addi r8, r8, 0x4
    addi r7, r7, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r8, r31
    cmpw cr6, r7, r31
    fctiwz f14, f14
    bne+ cr5, L14
    li r8, 0x0
L14:
    bne+ cr6, L15
    li r7, 0x0
L15:
    li r31, -0x4
    fsubs f12, f10, f5
    stfiwx f14, r3, r31
    bdnz L1
    fmr f13, f12
    beq cr7, L17
    lwz r30, 0x234(r28)
    lwz r29, 0x244(r28)
    add r31, r22, r30
    addi r29, r29, 0x4
    lfs f13, -0x4(r29)
    cmpw r29, r31
    stfs f12, -0x4(r29)
    bne+ L16
    mr r29, r30
L16:
    stw r29, 0x244(r30)
L17:
    fmadds f8, f22, f16, f13
    fmadds f9, f23, f17, f13
    stfsx f8, r4, r21
    addi r21, r21, 0x4
    stfsx f9, r5, r19
    lfsx f14, r4, r20
    addi r20, r20, 0x4
    lfsx f17, r5, r18
    cmpw r21, r25
    cmpw cr1, r20, r25
    addi r19, r19, 0x4
    addi r18, r18, 0x4
    fmr f16, f14
    cmpw cr5, r19, r24
    fadds f14, f14, f17
    cmpw cr6, r18, r24
    bne+ L18
    li r21, 0x0
L18:
    fmadds f8, f24, f18, f13
    bne+ cr1, L19
    li r20, 0x0
L19:
    stfsx f8, r6, r17
    addi r17, r17, 0x4
    bne+ cr5, L20
    li r19, 0x0
L20:
    lfsx f18, r6, r16
    addi r16, r16, 0x4
    cmpw r17, r23
    bne+ cr6, L21
    li r18, 0x0
L21:
    fadds f14, f14, f18
    cmpw cr1, r16, r23
    lwz r26, 0xc(r27)
    fmadds f9, f2, f19, f14
    bne+ L22
    li r17, 0x0
L22:
    bne+ cr1, L23
    li r16, 0x0
L23:
    stfsx f9, r26, r12
    fnmsubs f14, f2, f9, f19
    addi r12, r12, 0x4
    lfsx f19, r26, r11
    cmpw cr5, r12, r15
    addi r11, r11, 0x4
    lwz r26, 0x20(r27)
    cmpw cr6, r11, r15
    fmadds f8, f2, f20, f14
    bne+ cr5, L24
    li r12, 0x0
L24:
    stfsx f8, r26, r10
    fnmsubs f14, f2, f8, f20
    addi r10, r10, 0x4
    bne+ cr6, L25
    li r11, 0x0
L25:
    lfsx f20, r26, r9
    cmpw r10, r14
    fmuls f14, f14, f6
    addi r9, r9, 0x4
    cmpw cr1, r9, r14
    fmadds f14, f15, f25, f14
    bne+ L26
    li r10, 0x0
L26:
    lwz r26, 0x34(r27)
    lwz r5, 0x50(r1)
    lwz r4, 0x54(r1)
    fmadds f9, f2, f21, f14
    fmr f25, f14
    bne+ cr1, L27
    li r9, 0x0
L27:
    stfsx f9, r26, r8
    fnmsubs f14, f2, f9, f21
    lwz r29, 0x30(r27)
    fmuls f8, f4, f12
    lfsx f21, r26, r7
    addi r8, r8, 0x4
    addi r7, r7, 0x4
    fmadds f14, f3, f14, f8
    cmpw cr5, r8, r29
    cmpw cr6, r7, r29
    fctiwz f14, f14
    bne+ cr5, L28
    li r8, 0x0
L28:
    bne+ cr6, L29
    li r7, 0x0
L29:
    slwi r30, r5, 1
    add r30, r30, r5
    mulli r31, r30, 0x14
    stfiwx f14, r0, r3
    addi r29, r4, 0xf0
    add r29, r29, r31
    stw r21, 0x0(r29)
    stw r20, 0x4(r29)
    stw r19, 0x14(r29)
    stw r18, 0x18(r29)
    stw r17, 0x28(r29)
    stw r16, 0x2c(r29)
    stfs f16, 0x10(r29)
    stfs f17, 0x24(r29)
    stfs f18, 0x38(r29)
    stw r12, 0x0(r27)
    stw r11, 0x4(r27)
    stw r10, 0x14(r27)
    stw r9, 0x18(r27)
    stw r8, 0x28(r27)
    stw r7, 0x2c(r27)
    stfs f19, 0x10(r27)
    stfs f20, 0x24(r27)
    stfs f21, 0x38(r27)
    slwi r31, r5, 2
    add r31, r31, r4
    stfs f25, 0x214(r31)
    lfd f14, 0x60(r1)
    lfd f15, 0x68(r1)
    lfd f16, 0x70(r1)
    lfd f17, 0x78(r1)
    lfd f18, 0x80(r1)
    lfd f19, 0x88(r1)
    lfd f20, 0x90(r1)
    lfd f21, 0x98(r1)
    lfd f22, 0xa0(r1)
    lfd f23, 0xa8(r1)
    lfd f24, 0xb0(r1)
    lfd f25, 0xb8(r1)
    lmw r14, 0x8(r1)
    addi r1, r1, 0xc0
    blr
}

int AXFXReverbHiInitDpl2(AXFX_REVERBDPL2* rev) {
    BOOL ret;
    BOOL old = OSDisableInterrupts();

    rev->tempDisableFX = 0;
    ret = ReverbDPL2Create(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay);
    OSRestoreInterrupts(old);
    return ret;
}

int AXFXReverbHiShutdownDpl2(AXFX_REVERBDPL2* rev) {
    BOOL old = OSDisableInterrupts();

    DLdelete(&rev->rv.AP[0]);
    DLdelete(&rev->rv.AP[1]);
    DLdelete(&rev->rv.AP[2]);
    DLdelete(&rev->rv.AP[3]);
    DLdelete(&rev->rv.AP[4]);
    DLdelete(&rev->rv.AP[5]);
    DLdelete(&rev->rv.AP[6]);
    DLdelete(&rev->rv.AP[7]);
    DLdelete(&rev->rv.AP[8]);
    DLdelete(&rev->rv.AP[9]);
    DLdelete(&rev->rv.AP[10]);
    DLdelete(&rev->rv.AP[11]);
    DLdelete(&rev->rv.C[0]);
    DLdelete(&rev->rv.C[1]);
    DLdelete(&rev->rv.C[2]);
    DLdelete(&rev->rv.C[3]);
    DLdelete(&rev->rv.C[4]);
    DLdelete(&rev->rv.C[5]);
    DLdelete(&rev->rv.C[6]);
    DLdelete(&rev->rv.C[7]);
    DLdelete(&rev->rv.C[8]);
    DLdelete(&rev->rv.C[9]);
    DLdelete(&rev->rv.C[10]);
    DLdelete(&rev->rv.C[11]);
    if (rev->rv.preDelayTime != 0) {
        __AXFXFree(rev->rv.preDelayLine[0]);
        __AXFXFree(rev->rv.preDelayLine[1]);
        __AXFXFree(rev->rv.preDelayLine[2]);
        __AXFXFree(rev->rv.preDelayLine[3]);
    }
    OSRestoreInterrupts(old);
    return 1;
}

int AXFXReverbHiSettingsDpl2(AXFX_REVERBDPL2* rev) {
    BOOL old = OSDisableInterrupts();

    rev->tempDisableFX = 1;
    ReverbDPL2Modify(&rev->rv, rev->coloration, rev->time, rev->mix, rev->damping, rev->preDelay);
    rev->tempDisableFX = 0;
    OSRestoreInterrupts(old);
    return 1;
}

void AXFXReverbHiCallbackDpl2(AXFX_BUFFERUPDATE_DPL2* bufferUpdate, AXFX_REVERBDPL2* reverb) {
    if (!reverb->tempDisableFX) {
        HandleReverb(bufferUpdate->left, &reverb->rv, 0);
        HandleReverb(bufferUpdate->right, &reverb->rv, 1);
        HandleReverb(bufferUpdate->leftSurround, &reverb->rv, 2);
        HandleReverb(bufferUpdate->rightSurround, &reverb->rv, 3);
    }
}
