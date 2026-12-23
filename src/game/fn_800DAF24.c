#include "game.h"

typedef struct Face Face;
typedef struct FaceObject FaceObject;

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 link[0x60 - 0x28];
} Area;

/* The part of Game from 0x1988. */
typedef struct Camera {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x13C - 0x6C];
    GameVec3 position13C;
    u8 pad148[0x258 - 0x148];
    f32 height258;
    f32 height25C;
    u8 pad260[0x2E8 - 0x260];
    s16 horizontal;
    s16 vertical;
    u8 pad2EC[0x300 - 0x2EC];
    FaceObject *object300;
    Face *face304;
    FaceObject *object308;
    Face *face30C;
    FaceObject *object310;
    Face *face314;
} Camera;

typedef struct CameraGame {
    u8 pad0[0x1988];
    Camera camera;
} CameraGame;

s32 fn_800DADDC(s32 axis, f32 limit);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
s32 fn_800DBE2C(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, GameVec3 *hit, FaceObject **object,
                Face **face, u32 flags);
s32 fn_800DC5D8(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *height, FaceObject **object,
                Face **face, u32 flags, f32 *highest);
s32 fn_800DCA78(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *height, FaceObject **object,
                Face **face, u32 flags, Area *other);
void fn_800041B8(void);

/*
 * Counts down the two locks of fn_800DADDC, then limits the position at 0x60 by the faces of mask 0xFF0000: x and z to
 * the hit of fn_800DBE2C, y to at least 60 above the height of fn_800DC5D8 and at most 60 below that of fn_800DCA78.
 * Returns as soon as fn_800DADDC returns 1; otherwise ends with fn_800041B8.
 */
void fn_800DAF24(void)
{
    Area area;
    GameVec3 hit;
    f32 highest;
    Camera *camera = &((CameraGame *)lbl_803381B0)->camera;
    f32 low;
    f32 high;

    camera->horizontal--;
    if (camera->horizontal < 0) {
        camera->horizontal = 0;
    }
    camera->vertical--;
    if (camera->vertical < 0) {
        camera->vertical = 0;
    }
    if (fn_800DADDC(0, 700.0f)) {
        return;
    }
    area.center.x = 0.0f;
    area.center.y = 0.0f;
    area.center.z = 0.0f;
    area.extent.x = 60.0f;
    area.extent.y = 60.0f;
    area.extent.z = 0.0f;
    fn_800EA618(area.link, NULL, 0);
    if (!(lbl_803381B0->flagsA78 & 0x80000)) {
        if (fn_800DBE2C(6, &camera->position, &camera->position13C, &area, 0xFF0000, &hit,
                        &camera->object300, &camera->face304, 0)) {
            camera->position.x = hit.x;
            camera->position.z = hit.z;
            if (fn_800DADDC(1, 200.0f)) {
                return;
            }
        }
    }
    if (!(lbl_803381B0->flagsA78 & 0x40000)) {
        fn_800DC5D8(6, &camera->position, &camera->position13C, &area, 0xFF0000, &camera->height258,
                    &camera->object308, &camera->face30C, 0, &highest);
        fn_800DCA78(6, &camera->position, &camera->position13C, &area, 0xFF0000, &camera->height25C,
                    &camera->object310, &camera->face314, 0, NULL);
        low = camera->height258 + 60.0f;
        high = camera->height25C - 60.0f;
        if (camera->position.y < low) {
            camera->position.y = low;
            if (fn_800DADDC(2, 100.0f)) {
                return;
            }
        }
        if (camera->position.y > high) {
            camera->position.y = high;
            if (fn_800DADDC(2, 100.0f)) {
                return;
            }
        }
    }
    fn_800041B8();
}
