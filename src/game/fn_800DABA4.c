#include "game.h"

typedef struct Face {
    u8 pad0[0x18];
    f32 value18;
} Face;

typedef struct FaceObject FaceObject;

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 link[0x60 - 0x28];
} Area;

/* A node of the list that starts at Body::first. */
typedef struct Node {
    u8 pad0[0x84];
    struct Node *next;
    u8 pad88[0xA0 - 0x88];
    GameVec3 positionA0;
    u8 padAC[0xC4 - 0xAC];
    u32 flagsC4;
    u8 padC8[0xFC - 0xC8];
    f32 heightFC;
} Node;

typedef struct Body {
    u8 pad0[0x84];
    Node *first;
    u8 pad88[0x2D4 - 0x88];
    f32 height2D4;
    u8 pad2D8[0x31C - 0x2D8];
    Face *face31C;
} Body;

s32 fn_800EA898(Body **list, u32 flags, s32 limit);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
s32 fn_800DC5D8(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *height, FaceObject **object,
                Face **face, u32 flags, f32 *highest);

/*
 * For every node with bit 4 of flagsC4 in the list of each entity, sets heightFC of the node two further on: to the
 * entity's height2D4 when value18 of its face is below 10 degrees (in radians) or it has no face, else to the height
 * fn_800DC5D8 finds at that node's position, limited to height2D4 when value18 of the face found is above 30 degrees.
 */
void fn_800DABA4(void)
{
    Body *list[256];
    GameVec3 to;
    Area area;
    FaceObject *object;
    Face *face;
    f32 highest;
    Body *body;
    Node *node;
    Node *target;
    f32 slope;
    s32 count;
    s16 i;

    count = fn_800EA898(list, 0x2003, 0x80);
    for (i = 0; i < count; i++) {
        body = list[i];
        slope = body->face31C != NULL ? body->face31C->value18 : 0.0f;
        for (node = body->first; node != NULL; node = node->next) {
            if (node->flagsC4 & 4) {
                target = node->next->next;
                if (slope < 0.17453294f) {
                    target->heightFC = body->height2D4;
                } else {
                    area.center.x = 0.0f;
                    area.center.y = 0.0f;
                    area.center.z = 0.0f;
                    area.extent.x = 0.0f;
                    area.extent.y = 0.0f;
                    area.extent.z = 0.0f;
                    fn_800EA618(area.link, NULL, 0);
                    to.x = target->positionA0.x;
                    to.y = -32000.0f;
                    to.z = target->positionA0.z;
                    fn_800DC5D8(3, &target->positionA0, &to, &area, 0xFF000000, &target->heightFC, &object, &face,
                                0, &highest);
                    if (face != NULL && target->heightFC > body->height2D4 && face->value18 > 0.5235988f) {
                        target->heightFC = body->height2D4;
                    }
                }
            }
        }
    }
}
