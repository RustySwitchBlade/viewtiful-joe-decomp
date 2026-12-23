#include "game.h"

typedef struct Face {
    u32 value0;
} Face;

typedef struct FaceObject FaceObject;
typedef struct Area Area;

/* The part of Game from 0x1988. */
typedef struct Camera {
    u8 pad0[0x250];
    f32 height250;
    u8 pad254[0x2EC - 0x254];
    u32 value2EC;
    FaceObject *object2F0;
    Face *face2F4;
} Camera;

typedef struct CameraGame {
    u8 pad0[0x1988];
    Camera camera;
} CameraGame;

typedef struct Body {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x97 - 0x6C];
    u8 state97;
    u8 pad98[0x25C - 0x98];
    GameVec3 position25C;
} Body;

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
s32 fn_800DC5D8(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *height, FaceObject **object,
                Face **face, u32 flags, f32 *highest);

/* Finds the height, the object (object2F0) and the face (face2F4) under lbl_802C6280 among the faces of mask
   0xFF0000, and keeps the face's value0. */
void fn_800DAD44(void)
{
    s16 count;
    Area *areas;
    f32 highest;
    Body *body = (Body *)&lbl_802C6280;
    Camera *camera = &((CameraGame *)lbl_803381B0)->camera;

    fn_800DDBAC(3, body, &areas, &count);
    fn_800DC5D8(body->state97, &body->position, &body->position25C, areas, 0xFF0000, &camera->height250,
                &camera->object2F0, &camera->face2F4, 1, &highest);
    if (camera->face2F4 != NULL) {
        camera->value2EC = camera->face2F4->value0;
    } else {
        camera->value2EC = 0;
    }
}
