#include "game.h"

void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void GXSetProjection(f32 (*proj)[4], s32 type);
void GXLoadPosMtxImm(f32 (*mtx)[4], u32 id);
void GXSetCurrentMtx(u32 id);
void GXGetProjectionv(f32 *p);
void GXGetViewportv(f32 *p);
void GXProject(f32 x, f32 y, f32 z, f32 (*mtx)[4], f32 *proj, f32 *viewport, f32 *sx, f32 *sy, f32 *sz);

void fn_8019D768(GameVec3 pos, GameVec3 *out)
{
    f32 proj[7];
    f32 viewport[6];

    GXSetViewport(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth,
                  lbl_803381B0->viewportHeight, 0.0f, 1.0f);
    GXSetScissor(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth,
                 lbl_803381B0->viewportHeight);
    GXSetProjection((f32 (*)[4])((u8 *)lbl_803381B0 + 0x1A18), 0);
    GXLoadPosMtxImm((f32 (*)[4])((u8 *)lbl_803381B0 + 0x1A58), 0);
    GXSetCurrentMtx(0);
    GXGetProjectionv(proj);
    GXGetViewportv(viewport);
    GXProject(pos.x, pos.y, pos.z, (f32 (*)[4])((u8 *)lbl_803381B0 + 0x1A58), proj, viewport,
              &out->x, &out->y, &out->z);
}
