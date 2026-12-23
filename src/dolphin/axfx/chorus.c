/* The Dolphin SDK's AXFX library, chorus.c: a chorus for an auxiliary bus. The last three
   frames of each channel are kept and read back through a resampler whose pitch swings up
   and down. 0x801D80F8..0x801D8AE0.

   do_src1 and do_src2 are written in assembly in the original (stmw/lmw, mcrxr and branch
   hints are not things this compiler emits), so they are assembly here too. */
#include "dolphin/types.h"
#include "dolphin/os/OS.h"

typedef struct AXFX_BUFFERUPDATE {
    s32* left;
    s32* right;
    s32* surround;
} AXFX_BUFFERUPDATE;

typedef struct AXFX_CHORUS_SRCINFO {
    s32* dest;    /* 0x00 */
    s32* smpBase; /* 0x04 */
    s32* old;     /* 0x08 */
    u32 posLo;    /* 0x0C */
    u32 posHi;    /* 0x10 */
    u32 pitchLo;  /* 0x14 */
    u32 pitchHi;  /* 0x18 */
    u32 trigger;  /* 0x1C */
    u32 target;   /* 0x20 */
} AXFX_CHORUS_SRCINFO;

typedef struct AXFX_CHORUS_WORK {
    s32* lastLeft[3];           /* 0x00 */
    s32* lastRight[3];          /* 0x0C */
    s32* lastSur[3];            /* 0x18 */
    u8 currentLast;             /* 0x24 */
    s32 oldLeft[4];             /* 0x28 */
    s32 oldRight[4];            /* 0x38 */
    s32 oldSur[4];              /* 0x48 */
    u32 currentPosLo;           /* 0x58 */
    u32 currentPosHi;           /* 0x5C */
    s32 pitchOffset;            /* 0x60 */
    u32 pitchOffsetPeriodCount; /* 0x64 */
    u32 pitchOffsetPeriod;      /* 0x68 */
    AXFX_CHORUS_SRCINFO src;    /* 0x6C */
} AXFX_CHORUS_WORK;

typedef struct AXFX_CHORUS {
    AXFX_CHORUS_WORK work;
    u32 baseDelay; /* 0x90, milliseconds */
    u32 variation; /* 0x94 */
    u32 period;    /* 0x98 */
} AXFX_CHORUS;

extern void* (*__AXFXAlloc)(u32);
extern void (*__AXFXFree)(void*);

int AXFXChorusSettings(AXFX_CHORUS* c);

/* The four-tap interpolation filter, 128 phases. */
static f32 rsmpTab12khz[512] = {
    0.097503662109375f, 0.802215576171875f, 0.101593017578125f, -0.0009765625f,
    0.093505859375f, 0.802032470703125f, 0.105804443359375f, -0.00103759765625f,
    0.089599609375f, 0.80169677734375f, 0.110107421875f, -0.00115966796875f,
    0.085784912109375f, 0.801177978515625f, 0.114471435546875f, -0.00128173828125f,
    0.08203125f, 0.80047607421875f, 0.118927001953125f, -0.00140380859375f,
    0.078369140625f, 0.79962158203125f, 0.12347412109375f, -0.00152587890625f,
    0.074798583984375f, 0.798614501953125f, 0.128143310546875f, -0.00164794921875f,
    0.07135009765625f, 0.79742431640625f, 0.13287353515625f, -0.00177001953125f,
    0.067962646484375f, 0.796051025390625f, 0.1376953125f, -0.001922607421875f,
    0.064697265625f, 0.794525146484375f, 0.142608642578125f, -0.002044677734375f,
    0.061492919921875f, 0.7928466796875f, 0.147613525390625f, -0.002197265625f,
    0.058349609375f, 0.790985107421875f, 0.1527099609375f, -0.0023193359375f,
    0.055328369140625f, 0.7889404296875f, 0.15789794921875f, -0.002471923828125f,
    0.0523681640625f, 0.7867431640625f, 0.163177490234375f, -0.002655029296875f,
    0.04949951171875f, 0.784423828125f, 0.16851806640625f, -0.0028076171875f,
    0.046722412109375f, 0.781890869140625f, 0.173980712890625f, -0.00299072265625f,
    0.04400634765625f, 0.779205322265625f, 0.17950439453125f, -0.003143310546875f,
    0.041412353515625f, 0.7763671875f, 0.18511962890625f, -0.003326416015625f,
    0.03887939453125f, 0.77337646484375f, 0.190826416015625f, -0.003509521484375f,
    0.036407470703125f, 0.770233154296875f, 0.19659423828125f, -0.003692626953125f,
    0.034027099609375f, 0.766937255859375f, 0.202484130859375f, -0.003875732421875f,
    0.03173828125f, 0.76348876953125f, 0.20843505859375f, -0.004058837890625f,
    0.029510498046875f, 0.759857177734375f, 0.214447021484375f, -0.0042724609375f,
    0.027374267578125f, 0.756103515625f, 0.220550537109375f, -0.00445556640625f,
    0.025299072265625f, 0.752197265625f, 0.22674560546875f, -0.004669189453125f,
    0.0233154296875f, 0.7481689453125f, 0.233001708984375f, -0.004852294921875f,
    0.021392822265625f, 0.743988037109375f, 0.23931884765625f, -0.00506591796875f,
    0.019561767578125f, 0.739654541015625f, 0.2457275390625f, -0.00531005859375f,
    0.017791748046875f, 0.735198974609375f, 0.252197265625f, -0.005523681640625f,
    0.01605224609375f, 0.7305908203125f, 0.25872802734375f, -0.005706787109375f,
    0.014404296875f, 0.725860595703125f, 0.265350341796875f, -0.00592041015625f,
    0.0128173828125f, 0.72100830078125f, 0.27203369140625f, -0.00616455078125f,
    0.011322021484375f, 0.71600341796875f, 0.278778076171875f, -0.006378173828125f,
    0.0098876953125f, 0.710906982421875f, 0.28558349609375f, -0.006561279296875f,
    0.008514404296875f, 0.705657958984375f, 0.292449951171875f, -0.00677490234375f,
    0.0072021484375f, 0.7003173828125f, 0.299346923828125f, -0.00701904296875f,
    0.00592041015625f, 0.694854736328125f, 0.30633544921875f, -0.007232666015625f,
    0.00469970703125f, 0.68927001953125f, 0.313385009765625f, -0.007415771484375f,
    0.003570556640625f, 0.683563232421875f, 0.320465087890625f, -0.00762939453125f,
    0.002471923828125f, 0.677734375f, 0.327606201171875f, -0.00787353515625f,
    0.001434326171875f, 0.671844482421875f, 0.33477783203125f, -0.008087158203125f,
    0.000457763671875f, 0.66583251953125f, 0.34197998046875f, -0.008270263671875f,
    -0.00048828125f, 0.65972900390625f, 0.3492431640625f, -0.008453369140625f,
    -0.0013427734375f, 0.653533935546875f, 0.3565673828125f, -0.008636474609375f,
    -0.002166748046875f, 0.647216796875f, 0.3638916015625f, -0.00885009765625f,
    -0.002960205078125f, 0.640838623046875f, 0.37127685546875f, -0.009033203125f,
    -0.003692626953125f, 0.63433837890625f, 0.378692626953125f, -0.00921630859375f,
    -0.004364013671875f, 0.627777099609375f, 0.386138916015625f, -0.00933837890625f,
    -0.004974365234375f, 0.62115478515625f, 0.39361572265625f, -0.009490966796875f,
    -0.005584716796875f, 0.61444091796875f, 0.401092529296875f, -0.0096435546875f,
    -0.006134033203125f, 0.607635498046875f, 0.408599853515625f, -0.009796142578125f,
    -0.00665283203125f, 0.60076904296875f, 0.416107177734375f, -0.009918212890625f,
    -0.00714111328125f, 0.593841552734375f, 0.42364501953125f, -0.010009765625f,
    -0.007568359375f, 0.58685302734375f, 0.43121337890625f, -0.0101318359375f,
    -0.007965087890625f, 0.57977294921875f, 0.438751220703125f, -0.010223388671875f,
    -0.008331298828125f, 0.572662353515625f, 0.446319580078125f, -0.010284423828125f,
    -0.0086669921875f, 0.565521240234375f, 0.453887939453125f, -0.010345458984375f,
    -0.00897216796875f, 0.558319091796875f, 0.461456298828125f, -0.010406494140625f,
    -0.00921630859375f, 0.551055908203125f, 0.469024658203125f, -0.010406494140625f,
    -0.00946044921875f, 0.543731689453125f, 0.476593017578125f, -0.010406494140625f,
    -0.009674072265625f, 0.536407470703125f, 0.484130859375f, -0.0103759765625f,
    -0.009857177734375f, 0.529022216796875f, 0.491668701171875f, -0.0103759765625f,
    -0.010009765625f, 0.5216064453125f, 0.499176025390625f, -0.01031494140625f,
    -0.0101318359375f, 0.51416015625f, 0.506683349609375f, -0.01025390625f,
    -0.01025390625f, 0.506683349609375f, 0.51416015625f, -0.0101318359375f,
    -0.01031494140625f, 0.499176025390625f, 0.5216064453125f, -0.010009765625f,
    -0.0103759765625f, 0.491668701171875f, 0.529022216796875f, -0.009857177734375f,
    -0.0103759765625f, 0.484130859375f, 0.536407470703125f, -0.009674072265625f,
    -0.010406494140625f, 0.476593017578125f, 0.543731689453125f, -0.00946044921875f,
    -0.010406494140625f, 0.469024658203125f, 0.551055908203125f, -0.00921630859375f,
    -0.010406494140625f, 0.461456298828125f, 0.558319091796875f, -0.00897216796875f,
    -0.010345458984375f, 0.453887939453125f, 0.565521240234375f, -0.0086669921875f,
    -0.010284423828125f, 0.446319580078125f, 0.572662353515625f, -0.008331298828125f,
    -0.010223388671875f, 0.438751220703125f, 0.57977294921875f, -0.007965087890625f,
    -0.0101318359375f, 0.43121337890625f, 0.58685302734375f, -0.007568359375f,
    -0.010009765625f, 0.42364501953125f, 0.593841552734375f, -0.00714111328125f,
    -0.009918212890625f, 0.416107177734375f, 0.60076904296875f, -0.00665283203125f,
    -0.009796142578125f, 0.408599853515625f, 0.607635498046875f, -0.006134033203125f,
    -0.0096435546875f, 0.401092529296875f, 0.61444091796875f, -0.005584716796875f,
    -0.009490966796875f, 0.39361572265625f, 0.62115478515625f, -0.004974365234375f,
    -0.00933837890625f, 0.386138916015625f, 0.627777099609375f, -0.004364013671875f,
    -0.00921630859375f, 0.378692626953125f, 0.63433837890625f, -0.003692626953125f,
    -0.009033203125f, 0.37127685546875f, 0.640838623046875f, -0.002960205078125f,
    -0.00885009765625f, 0.3638916015625f, 0.647216796875f, -0.002166748046875f,
    -0.008636474609375f, 0.3565673828125f, 0.653533935546875f, -0.0013427734375f,
    -0.008453369140625f, 0.3492431640625f, 0.65972900390625f, -0.00048828125f,
    -0.008270263671875f, 0.34197998046875f, 0.66583251953125f, 0.000457763671875f,
    -0.008087158203125f, 0.33477783203125f, 0.671844482421875f, 0.001434326171875f,
    -0.00787353515625f, 0.327606201171875f, 0.677734375f, 0.002471923828125f,
    -0.00762939453125f, 0.320465087890625f, 0.683563232421875f, 0.003570556640625f,
    -0.007415771484375f, 0.313385009765625f, 0.68927001953125f, 0.00469970703125f,
    -0.007232666015625f, 0.30633544921875f, 0.694854736328125f, 0.00592041015625f,
    -0.00701904296875f, 0.299346923828125f, 0.7003173828125f, 0.0072021484375f,
    -0.00677490234375f, 0.292449951171875f, 0.705657958984375f, 0.008514404296875f,
    -0.006561279296875f, 0.28558349609375f, 0.710906982421875f, 0.0098876953125f,
    -0.006378173828125f, 0.278778076171875f, 0.71600341796875f, 0.011322021484375f,
    -0.00616455078125f, 0.27203369140625f, 0.72100830078125f, 0.0128173828125f,
    -0.00592041015625f, 0.265350341796875f, 0.725860595703125f, 0.014404296875f,
    -0.005706787109375f, 0.25872802734375f, 0.7305908203125f, 0.01605224609375f,
    -0.005523681640625f, 0.252197265625f, 0.735198974609375f, 0.017791748046875f,
    -0.00531005859375f, 0.2457275390625f, 0.739654541015625f, 0.019561767578125f,
    -0.00506591796875f, 0.23931884765625f, 0.743988037109375f, 0.021392822265625f,
    -0.004852294921875f, 0.233001708984375f, 0.7481689453125f, 0.0233154296875f,
    -0.004669189453125f, 0.22674560546875f, 0.752197265625f, 0.025299072265625f,
    -0.00445556640625f, 0.220550537109375f, 0.756103515625f, 0.027374267578125f,
    -0.0042724609375f, 0.214447021484375f, 0.759857177734375f, 0.029510498046875f,
    -0.004058837890625f, 0.20843505859375f, 0.76348876953125f, 0.03173828125f,
    -0.003875732421875f, 0.202484130859375f, 0.766937255859375f, 0.034027099609375f,
    -0.003692626953125f, 0.19659423828125f, 0.770233154296875f, 0.036407470703125f,
    -0.003509521484375f, 0.190826416015625f, 0.77337646484375f, 0.03887939453125f,
    -0.003326416015625f, 0.18511962890625f, 0.7763671875f, 0.041412353515625f,
    -0.003143310546875f, 0.17950439453125f, 0.779205322265625f, 0.04400634765625f,
    -0.00299072265625f, 0.173980712890625f, 0.781890869140625f, 0.046722412109375f,
    -0.0028076171875f, 0.16851806640625f, 0.784423828125f, 0.04949951171875f,
    -0.002655029296875f, 0.163177490234375f, 0.7867431640625f, 0.0523681640625f,
    -0.002471923828125f, 0.15789794921875f, 0.7889404296875f, 0.055328369140625f,
    -0.0023193359375f, 0.1527099609375f, 0.790985107421875f, 0.058349609375f,
    -0.002197265625f, 0.147613525390625f, 0.7928466796875f, 0.061492919921875f,
    -0.002044677734375f, 0.142608642578125f, 0.794525146484375f, 0.064697265625f,
    -0.001922607421875f, 0.1376953125f, 0.796051025390625f, 0.067962646484375f,
    -0.00177001953125f, 0.13287353515625f, 0.79742431640625f, 0.07135009765625f,
    -0.00164794921875f, 0.128143310546875f, 0.798614501953125f, 0.074798583984375f,
    -0.00152587890625f, 0.12347412109375f, 0.79962158203125f, 0.078369140625f,
    -0.00140380859375f, 0.118927001953125f, 0.80047607421875f, 0.08203125f,
    -0.00128173828125f, 0.114471435546875f, 0.801177978515625f, 0.085784912109375f,
    -0.00115966796875f, 0.110107421875f, 0.80169677734375f, 0.089599609375f,
    -0.00103759765625f, 0.105804443359375f, 0.802032470703125f, 0.093505859375f,
    -0.0009765625f, 0.101593017578125f, 0.802215576171875f, 0.097503662109375f,
};


const double i2fMagic = 4503601774854144.0;

static asm void do_src1(AXFX_CHORUS_SRCINFO* src) {
    nofralloc
    stwu r1, -0x40(r1)
    stmw r26, 0x28(r1)
    lwz r4, 0xc(r3)
    lwz r5, 0x10(r3)
    lwz r6, 0x14(r3)
    lwz r8, 0x1c(r3)
    lwz r7, 0x20(r3)
    lwz r31, 0x4(r3)
    lwz r30, 0x0(r3)
    lwz r9, 0x8(r3)
    lis r10, 0x4330
    stw r10, 0x8(r1)
    stw r10, 0x10(r1)
    stw r10, 0x18(r1)
    stw r10, 0x20(r1)
    lis r10, i2fMagic@ha
    lfd f9, i2fMagic@l(r10)
    slwi r10, r5, 2
    lwz r11, 0x0(r9)
    lwz r29, 0x4(r9)
    lwz r28, 0x8(r9)
    lwzx r27, r31, r10
    xoris r11, r11, 0x8000
    xoris r29, r29, 0x8000
    stw r11, 0xc(r1)
    xoris r28, r28, 0x8000
    stw r29, 0x14(r1)
    xoris r27, r27, 0x8000
    stw r28, 0x1c(r1)
    lfd f1, 0x8(r1)
    stw r27, 0x24(r1)
    lfd f2, 0x10(r1)
    fsubs f1, f1, f9
    lfd f3, 0x18(r1)
    fsubs f2, f2, f9
    lfd f4, 0x20(r1)
    fsubs f3, f3, f9
    fsubs f4, f4, f9
    li r26, -0x4
    lis r12, rsmpTab12khz@ha
    addi r12, r12, rsmpTab12khz@l
    li r9, 0xa0
    mtctr r9
L1:
    rlwinm r10, r4, 7, 21, 27
    addc r4, r4, r6
    add r10, r10, r12
    mcrxr cr0
    lfs f5, 0x0(r10)
    beq L2
    lfs f6, 0x4(r10)
    fmuls f10, f1, f5
    lfs f7, 0x8(r10)
    fmadds f10, f2, f6, f10
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    addi r30, r30, 0x4
    fmadds f10, f4, f8, f10
    fctiwz f10, f10
    stfiwx f10, r26, r30
    bdnz L1
    b L5
L2:
    addi r5, r5, 0x1
    lfs f6, 0x4(r10)
    fmuls f10, f1, f5
    cmpw r5, r8
    fmr f1, f2
    lfs f7, 0x8(r10)
    fmadds f10, f2, f6, f10
    fmr f2, f3
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    addi r30, r30, 0x4
    fmr f3, f4
    bne+ L3
    mr r5, r7
L3:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz L4
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b L1
L4:
    fctiwz f10, f10
    stfiwx f10, r26, r30
L5:
    lwz r9, 0x8(r3)
    fctiwz f1, f1
    fctiwz f2, f2
    fctiwz f3, f3
    stfiwx f1, r0, r9
    addi r10, r9, 0x4
    stfiwx f2, r0, r10
    addi r10, r9, 0x8
    stfiwx f3, r0, r10
    stw r4, 0xc(r3)
    stw r5, 0x10(r3)
    lmw r26, 0x28(r1)
    addi r1, r1, 0x40
    blr
}

static asm void do_src2(AXFX_CHORUS_SRCINFO* src) {
    nofralloc
    stwu r1, -0x40(r1)
    stmw r26, 0x28(r1)
    lwz r4, 0xc(r3)
    lwz r5, 0x10(r3)
    lwz r6, 0x14(r3)
    lwz r8, 0x1c(r3)
    lwz r7, 0x20(r3)
    lwz r31, 0x4(r3)
    lwz r30, 0x0(r3)
    lwz r9, 0x8(r3)
    lis r10, 0x4330
    stw r10, 0x8(r1)
    stw r10, 0x10(r1)
    stw r10, 0x18(r1)
    stw r10, 0x20(r1)
    lis r10, i2fMagic@ha
    lfd f9, i2fMagic@l(r10)
    slwi r10, r5, 2
    lwz r11, 0x0(r9)
    lwz r29, 0x4(r9)
    lwz r28, 0x8(r9)
    lwzx r27, r31, r10
    xoris r11, r11, 0x8000
    xoris r29, r29, 0x8000
    stw r11, 0xc(r1)
    xoris r28, r28, 0x8000
    stw r29, 0x14(r1)
    xoris r27, r27, 0x8000
    stw r28, 0x1c(r1)
    lfd f1, 0x8(r1)
    stw r27, 0x24(r1)
    lfd f2, 0x10(r1)
    fsubs f1, f1, f9
    lfd f3, 0x18(r1)
    fsubs f2, f2, f9
    lfd f4, 0x20(r1)
    fsubs f3, f3, f9
    fsubs f4, f4, f9
    li r26, -0x4
    lis r12, rsmpTab12khz@ha
    addi r12, r12, rsmpTab12khz@l
    li r9, 0xa0
    mtctr r9
L1:
    rlwinm r10, r4, 7, 21, 27
    addc r4, r4, r6
    add r10, r10, r12
    mcrxr cr0
    addi r5, r5, 0x1
    lfs f5, 0x0(r10)
    beq L3
    lfs f6, 0x4(r10)
    fmuls f10, f1, f5
    cmpw r5, r8
    fmr f1, f2
    lfs f7, 0x8(r10)
    fmadds f10, f2, f6, f10
    fmr f2, f3
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    addi r30, r30, 0x4
    fmr f3, f4
    bne+ L2
    mr r5, r7
L2:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz L6
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b L1
L3:
    cmpw r5, r8
    lfs f6, 0x4(r10)
    bne+ L4
    mr r5, r7
L4:
    slwi r11, r5, 2
    addi r5, r5, 0x1
    lwzx r29, r11, r31
    fmuls f10, f1, f5
    cmpw r5, r8
    xoris r29, r29, 0x8000
    fmr f1, f3
    lfs f7, 0x8(r10)
    stw r29, 0xc(r1)
    fmadds f10, f2, f6, f10
    lfs f8, 0xc(r10)
    fmadds f10, f3, f7, f10
    lfd f3, 0x8(r1)
    fmr f2, f4
    addi r30, r30, 0x4
    fsubs f3, f3, f9
    bne+ L5
    mr r5, r7
L5:
    fmadds f10, f4, f8, f10
    slwi r9, r5, 2
    bdz L6
    lwzx r10, r9, r31
    fctiwz f10, f10
    xoris r10, r10, 0x8000
    stw r10, 0xc(r1)
    stfiwx f10, r26, r30
    lfd f4, 0x8(r1)
    fsubs f4, f4, f9
    b L1
L6:
    fctiwz f10, f10
    stfiwx f10, r26, r30
    lwz r9, 0x8(r3)
    fctiwz f1, f1
    fctiwz f2, f2
    fctiwz f3, f3
    stfiwx f1, r0, r9
    addi r10, r9, 0x4
    stfiwx f2, r0, r10
    addi r10, r9, 0x8
    stfiwx f3, r0, r10
    stw r4, 0xc(r3)
    stw r5, 0x10(r3)
    lmw r26, 0x28(r1)
    addi r1, r1, 0x40
    blr
}

int AXFXChorusInit(AXFX_CHORUS* c) {
    s32* left;
    s32* right;
    s32* sur;
    u32 i;
    BOOL old;

    old = OSDisableInterrupts();
    c->work.lastLeft[0] = __AXFXAlloc(0x1680);
    if (c->work.lastLeft[0]) {
        c->work.lastRight[0] = c->work.lastLeft[0] + 480;
        c->work.lastSur[0] = c->work.lastRight[0] + 480;
        for (i = 1; i < 3; i++) {
            c->work.lastLeft[i] = c->work.lastLeft[0] + i * 160;
            c->work.lastRight[i] = c->work.lastRight[0] + i * 160;
            c->work.lastSur[i] = c->work.lastSur[0] + i * 160;
        }
        left = c->work.lastLeft[0];
        right = c->work.lastRight[0];
        sur = c->work.lastSur[0];
        for (i = 0; i < 320; i++) {
            *left++ = 0;
            *right++ = 0;
            *sur++ = 0;
        }
        c->work.currentLast = 1;
        c->work.oldLeft[0] = c->work.oldLeft[1] = c->work.oldLeft[2] = c->work.oldLeft[3] = 0;
        c->work.oldRight[0] = c->work.oldRight[1] = c->work.oldRight[2] = c->work.oldRight[3] = 0;
        c->work.oldSur[0] = c->work.oldSur[1] = c->work.oldSur[2] = c->work.oldSur[3] = 0;
        c->work.src.trigger = 480;
        c->work.src.target = 0;
        OSRestoreInterrupts(old);
        return AXFXChorusSettings(c);
    }
    OSRestoreInterrupts(old);
    return 0;
}

int AXFXChorusShutdown(AXFX_CHORUS* c) {
    BOOL old = OSDisableInterrupts();

    __AXFXFree(c->work.lastLeft[0]);
    OSRestoreInterrupts(old);
    return 1;
}

int AXFXChorusSettings(AXFX_CHORUS* c) {
    BOOL old = OSDisableInterrupts();

    c->work.currentPosHi = 320 - ((c->baseDelay - 5) << 5);
    c->work.currentPosLo = 0;
    c->work.currentPosHi = (c->work.currentPosHi + (c->work.currentLast - 1) * 160) % 480;
    c->work.pitchOffsetPeriod = ((c->period / 5) + 1) & ~1;
    c->work.pitchOffsetPeriodCount = c->work.pitchOffsetPeriod >> 1;
    c->work.pitchOffset = (c->variation << 16) / (c->work.pitchOffsetPeriod * 5);
    OSRestoreInterrupts(old);
    return 1;
}

void AXFXChorusCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_CHORUS* chorus) {
    u32 i;
    u8 nextCurrentLast;
    s32* leftD;
    s32* rightD;
    s32* surD;
    s32* leftS;
    s32* rightS;
    s32* surS;

    leftS = bufferUpdate->left;
    rightS = bufferUpdate->right;
    surS = bufferUpdate->surround;
    nextCurrentLast = (chorus->work.currentLast + 1) % 3;
    leftD = chorus->work.lastLeft[nextCurrentLast];
    rightD = chorus->work.lastRight[nextCurrentLast];
    surD = chorus->work.lastSur[nextCurrentLast];
    for (i = 0; i < 160; i++) {
        *leftD++ = *leftS++;
        *rightD++ = *rightS++;
        *surD++ = *surS++;
    }

    chorus->work.src.pitchHi = (chorus->work.pitchOffset >> 16) + 1;
    chorus->work.src.pitchLo = (chorus->work.pitchOffset & 0xFFFF) << 16;
    if (--chorus->work.pitchOffsetPeriodCount == 0) {
        chorus->work.pitchOffsetPeriodCount = chorus->work.pitchOffsetPeriod;
        chorus->work.pitchOffset = -chorus->work.pitchOffset;
    }

    for (i = 0; i < 3; i++) {
        chorus->work.src.posHi = chorus->work.currentPosHi;
        chorus->work.src.posLo = chorus->work.currentPosLo;
        switch (i) {
        case 0:
            chorus->work.src.smpBase = chorus->work.lastLeft[0];
            chorus->work.src.dest = bufferUpdate->left;
            chorus->work.src.old = chorus->work.oldLeft;
            break;
        case 1:
            chorus->work.src.smpBase = chorus->work.lastRight[0];
            chorus->work.src.dest = bufferUpdate->right;
            chorus->work.src.old = chorus->work.oldRight;
            break;
        case 2:
            chorus->work.src.smpBase = chorus->work.lastSur[0];
            chorus->work.src.dest = bufferUpdate->surround;
            chorus->work.src.old = chorus->work.oldSur;
            break;
        }
        switch (chorus->work.src.pitchHi) {
        case 0:
            do_src1(&chorus->work.src);
            break;
        case 1:
            do_src2(&chorus->work.src);
            break;
        }
    }

    chorus->work.currentPosHi = chorus->work.src.posHi % 480;
    chorus->work.currentPosLo = chorus->work.src.posLo;
    chorus->work.currentLast = nextCurrentLast;
}

/* The original object ends with the constants of two sqrt inlines from math.h that nothing in
   it calls (0x80339810..0x80339830), as reverb_hi.c does. Kept by hand so .sdata2 is whole;
   they could equally belong to delay.c, which has no constants of its own. */
#pragma push
#pragma force_active on
const double __chorus_sqrt_half_0 = 0.5;
const double __chorus_sqrt_three_0 = 3.0;
const double __chorus_sqrt_half_1 = 0.5;
const double __chorus_sqrt_three_1 = 3.0;
#pragma pop
