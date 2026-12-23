#include "dolphin/gx/GXPerf.h"
#include "dolphin/gx/GX.h"

void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1) {
    switch (gx->perf0) {
    case GX_PERF0_VERTICES:
    case GX_PERF0_CLIP_VTX:
    case GX_PERF0_CLIP_CLKS:
    case GX_PERF0_XF_WAIT_IN:
    case GX_PERF0_XF_WAIT_OUT:
    case GX_PERF0_XF_XFRM_CLKS:
    case GX_PERF0_XF_LIT_CLKS:
    case GX_PERF0_XF_BOT_CLKS:
    case GX_PERF0_XF_REGLD_CLKS:
    case GX_PERF0_XF_REGRD_CLKS:
    case GX_PERF0_CLIP_RATIO:
    case GX_PERF0_CLOCKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0;
        break;

    case GX_PERF0_TRIANGLES:
    case GX_PERF0_TRIANGLES_CULLED:
    case GX_PERF0_TRIANGLES_PASSED:
    case GX_PERF0_TRIANGLES_SCISSORED:
    case GX_PERF0_TRIANGLES_0TEX:
    case GX_PERF0_TRIANGLES_1TEX:
    case GX_PERF0_TRIANGLES_2TEX:
    case GX_PERF0_TRIANGLES_3TEX:
    case GX_PERF0_TRIANGLES_4TEX:
    case GX_PERF0_TRIANGLES_5TEX:
    case GX_PERF0_TRIANGLES_6TEX:
    case GX_PERF0_TRIANGLES_7TEX:
    case GX_PERF0_TRIANGLES_8TEX:
    case GX_PERF0_TRIANGLES_0CLR:
    case GX_PERF0_TRIANGLES_1CLR:
    case GX_PERF0_TRIANGLES_2CLR:
        GX_WRITE_RAS_REG(0x23000000);
        break;

    case GX_PERF0_QUAD_0CVG:
    case GX_PERF0_QUAD_NON0CVG:
    case GX_PERF0_QUAD_1CVG:
    case GX_PERF0_QUAD_2CVG:
    case GX_PERF0_QUAD_3CVG:
    case GX_PERF0_QUAD_4CVG:
    case GX_PERF0_AVG_QUAD_CNT:
        GX_WRITE_RAS_REG(0x24000000);
        break;

    case GX_PERF0_NONE:
        break;
    }

    switch (gx->perf1) {
    case GX_PERF1_TEXELS:
    case GX_PERF1_TX_IDLE:
    case GX_PERF1_TX_REGS:
    case GX_PERF1_TX_MEMSTALL:
    case GX_PERF1_TC_CHECK1_2:
    case GX_PERF1_TC_CHECK3_4:
    case GX_PERF1_TC_CHECK5_6:
    case GX_PERF1_TC_CHECK7_8:
    case GX_PERF1_TC_MISS:
    case GX_PERF1_CLOCKS:
        GX_WRITE_RAS_REG(0x67000000);
        break;

    case GX_PERF1_VC_ELEMQ_FULL:
    case GX_PERF1_VC_MISSQ_FULL:
    case GX_PERF1_VC_MEMREQ_FULL:
    case GX_PERF1_VC_STATUS7:
    case GX_PERF1_VC_MISSREP_FULL:
    case GX_PERF1_VC_STREAMBUF_LOW:
    case GX_PERF1_VC_ALL_STALLS:
    case GX_PERF1_VERTICES:
        SET_REG_FIELD(gx->perfSel, 4, 4, 0);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;

    case GX_PERF1_FIFO_REQ:
    case GX_PERF1_CALL_REQ:
    case GX_PERF1_VC_MISS_REQ:
    case GX_PERF1_CP_ALL_REQ:
        GX_SET_CP_REG(3, 0);
        break;

    case GX_PERF1_NONE:
        break;
    }

    gx->perf0 = perf0;

    switch (gx->perf0) {
    case GX_PERF0_VERTICES:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x273;
        break;
    case GX_PERF0_CLIP_VTX:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x14A;
        break;
    case GX_PERF0_CLIP_CLKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x16B;
        break;
    case GX_PERF0_XF_WAIT_IN:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x84;
        break;
    case GX_PERF0_XF_WAIT_OUT:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0xC6;
        break;
    case GX_PERF0_XF_XFRM_CLKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x210;
        break;
    case GX_PERF0_XF_LIT_CLKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x252;
        break;
    case GX_PERF0_XF_BOT_CLKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x231;
        break;
    case GX_PERF0_XF_REGLD_CLKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x1AD;
        break;
    case GX_PERF0_XF_REGRD_CLKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x1CE;
        break;
    case GX_PERF0_CLOCKS:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x21;
        break;
    case GX_PERF0_CLIP_RATIO:
        GXFIFO.u8 = 0x10;
        GXFIFO.u32 = 0x1006;
        GXFIFO.u32 = 0x153;
        break;

    case GX_PERF0_TRIANGLES:
        GX_WRITE_RAS_REG(0x2300AE7F);
        break;
    case GX_PERF0_TRIANGLES_CULLED:
        GX_WRITE_RAS_REG(0x23008E7F);
        break;
    case GX_PERF0_TRIANGLES_PASSED:
        GX_WRITE_RAS_REG(0x23009E7F);
        break;
    case GX_PERF0_TRIANGLES_SCISSORED:
        GX_WRITE_RAS_REG(0x23001E7F);
        break;
    case GX_PERF0_TRIANGLES_0TEX:
        GX_WRITE_RAS_REG(0x2300AC3F);
        break;
    case GX_PERF0_TRIANGLES_1TEX:
        GX_WRITE_RAS_REG(0x2300AC7F);
        break;
    case GX_PERF0_TRIANGLES_2TEX:
        GX_WRITE_RAS_REG(0x2300ACBF);
        break;
    case GX_PERF0_TRIANGLES_3TEX:
        GX_WRITE_RAS_REG(0x2300ACFF);
        break;
    case GX_PERF0_TRIANGLES_4TEX:
        GX_WRITE_RAS_REG(0x2300AD3F);
        break;
    case GX_PERF0_TRIANGLES_5TEX:
        GX_WRITE_RAS_REG(0x2300AD7F);
        break;
    case GX_PERF0_TRIANGLES_6TEX:
        GX_WRITE_RAS_REG(0x2300ADBF);
        break;
    case GX_PERF0_TRIANGLES_7TEX:
        GX_WRITE_RAS_REG(0x2300ADFF);
        break;
    case GX_PERF0_TRIANGLES_8TEX:
        GX_WRITE_RAS_REG(0x2300AE3F);
        break;
    case GX_PERF0_TRIANGLES_0CLR:
        GX_WRITE_RAS_REG(0x2300A27F);
        break;
    case GX_PERF0_TRIANGLES_1CLR:
        GX_WRITE_RAS_REG(0x2300A67F);
        break;
    case GX_PERF0_TRIANGLES_2CLR:
        GX_WRITE_RAS_REG(0x2300AA7F);
        break;

    case GX_PERF0_QUAD_0CVG:
        GX_WRITE_RAS_REG(0x2402C0C6);
        break;
    case GX_PERF0_QUAD_NON0CVG:
        GX_WRITE_RAS_REG(0x2402C16B);
        break;
    case GX_PERF0_QUAD_1CVG:
        GX_WRITE_RAS_REG(0x2402C0E7);
        break;
    case GX_PERF0_QUAD_2CVG:
        GX_WRITE_RAS_REG(0x2402C108);
        break;
    case GX_PERF0_QUAD_3CVG:
        GX_WRITE_RAS_REG(0x2402C129);
        break;
    case GX_PERF0_QUAD_4CVG:
        GX_WRITE_RAS_REG(0x2402C14A);
        break;
    case GX_PERF0_AVG_QUAD_CNT:
        GX_WRITE_RAS_REG(0x2402C1AD);
        break;

    case GX_PERF0_NONE:
        break;
    }

    gx->perf1 = perf1;

    switch (gx->perf1) {
    case GX_PERF1_TEXELS:
        GX_WRITE_RAS_REG(0x67000042);
        break;
    case GX_PERF1_TX_IDLE:
        GX_WRITE_RAS_REG(0x67000084);
        break;
    case GX_PERF1_TX_REGS:
        GX_WRITE_RAS_REG(0x67000063);
        break;
    case GX_PERF1_TX_MEMSTALL:
        GX_WRITE_RAS_REG(0x67000129);
        break;
    case GX_PERF1_TC_MISS:
        GX_WRITE_RAS_REG(0x67000252);
        break;
    case GX_PERF1_CLOCKS:
        GX_WRITE_RAS_REG(0x67000021);
        break;
    case GX_PERF1_TC_CHECK1_2:
        GX_WRITE_RAS_REG(0x6700014B);
        break;
    case GX_PERF1_TC_CHECK3_4:
        GX_WRITE_RAS_REG(0x6700018D);
        break;
    case GX_PERF1_TC_CHECK5_6:
        GX_WRITE_RAS_REG(0x670001CF);
        break;
    case GX_PERF1_TC_CHECK7_8:
        GX_WRITE_RAS_REG(0x67000211);
        break;

    case GX_PERF1_VC_ELEMQ_FULL:
        SET_REG_FIELD(gx->perfSel, 4, 4, 2);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;
    case GX_PERF1_VC_MISSQ_FULL:
        SET_REG_FIELD(gx->perfSel, 4, 4, 3);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;
    case GX_PERF1_VC_MEMREQ_FULL:
        SET_REG_FIELD(gx->perfSel, 4, 4, 4);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;
    case GX_PERF1_VC_STATUS7:
        SET_REG_FIELD(gx->perfSel, 4, 4, 5);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;
    case GX_PERF1_VC_MISSREP_FULL:
        SET_REG_FIELD(gx->perfSel, 4, 4, 6);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;
    case GX_PERF1_VC_STREAMBUF_LOW:
        SET_REG_FIELD(gx->perfSel, 4, 4, 7);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;
    case GX_PERF1_VC_ALL_STALLS:
        SET_REG_FIELD(gx->perfSel, 4, 4, 9);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;
    case GX_PERF1_VERTICES:
        SET_REG_FIELD(gx->perfSel, 4, 4, 8);
        GXFIFO.u8 = 8;
        GXFIFO.u8 = 32;
        GXFIFO.u32 = gx->perfSel;
        break;

    case GX_PERF1_FIFO_REQ:
        GX_SET_CP_REG(3, 2);
        break;
    case GX_PERF1_CALL_REQ:
        GX_SET_CP_REG(3, 3);
        break;
    case GX_PERF1_VC_MISS_REQ:
        GX_SET_CP_REG(3, 4);
        break;
    case GX_PERF1_CP_ALL_REQ:
        GX_SET_CP_REG(3, 5);
        break;

    case GX_PERF1_NONE:
        break;
    }

    gx->bpSentNot = GX_FALSE;
}

/* Nothing in the game's binary calls GXReadGPMetric, yet the original contains it
   (0x801EECF4). Our link drops it unless it is forced. */
#pragma push
#pragma force_active on
#pragma scheduling off
void GXReadGPMetric(u32* cnt0, u32* cnt1) {
    u32 cpPerf0;
    u32 cpPerf1;
    u32 cpPerf2;
    u32 cpPerf3;

    cpPerf0 = __GXReadCPCounterU32(32, 33);
    cpPerf1 = __GXReadCPCounterU32(34, 35);
    cpPerf2 = __GXReadCPCounterU32(36, 37);
    cpPerf3 = __GXReadCPCounterU32(38, 39);
    switch (gx->perf0) {
    case GX_PERF0_CLIP_RATIO:
        *cnt0 = cpPerf1 * 1000 / cpPerf0;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        *cnt0 = cpPerf0;
        break;
    case GX_PERF0_NONE:
        *cnt0 = 0;
        break;
    default:
        *cnt0 = 0;
        break;
    }
    switch (gx->perf1) {
    case GX_PERF1_TEXELS:
        *cnt1 = cpPerf3 * 4;
        break;
    case GX_PERF1_TC_CHECK1_2:
        *cnt1 = cpPerf2 + cpPerf3 * 2;
        break;
    case GX_PERF1_TC_CHECK3_4:
        *cnt1 = cpPerf2 * 3 + cpPerf3 * 4;
        break;
    case GX_PERF1_TC_CHECK5_6:
        *cnt1 = cpPerf2 * 5 + cpPerf3 * 6;
        break;
    case GX_PERF1_TC_CHECK7_8:
        *cnt1 = cpPerf2 * 7 + cpPerf3 * 8;
        break;
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 21:
        *cnt1 = cpPerf3;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
        *cnt1 = cpPerf2;
        break;
    case GX_PERF1_NONE:
        *cnt1 = 0;
        break;
    default:
        *cnt1 = 0;
        break;
    }
}
#pragma scheduling reset
#pragma pop

void GXClearGPMetric(void) {
    GX_SET_CP_REG(2, 4);
}
