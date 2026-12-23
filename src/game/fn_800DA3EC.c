#include "game.h"

typedef struct Face {
    u32 value0;
} Face;

typedef struct FaceObject {
    u32 flags;
    u8 order4;
} FaceObject;

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 pad28[0x60 - 0x28];
} Area;

typedef struct Probe {
    GameVec3 offset;
    GameVec3 to;
    GameVec3 from;
    GameVec3 hit;
    u32 flags;
    f32 height34;
    f32 height38;
    u32 value3C;
    u32 value40;
} Probe;

typedef struct BodyPart {
    u8 pad0[0x80];
    s16 value80;
} BodyPart;

typedef struct Body {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x97 - 0x90];
    u8 state97;
    u16 value98;
    u8 pad9A[0x174 - 0x9A];
    u32 flags174;
    u8 pad178[0x250 - 0x178];
    u32 value250;
    f32 (*matrix)[4];
    u8 pad258[0x25C - 0x258];
    GameVec3 position25C;
    u8 pad268[0x2D4 - 0x268];
    f32 height2D4;
    f32 height2D8;
    f32 value2DC;
    f32 height2E0;
    f32 height2E4;
    u8 pad2E8[0x2F8 - 0x2E8];
    u32 value2F8;
    u32 value2FC;
    u32 value300;
    u8 pad304[0x308 - 0x304];
    FaceObject *object308;
    FaceObject *object30C;
    FaceObject *object310;
    FaceObject *object314;
    Face *face318;
    Face *face31C;
    Face *face320;
    u8 pad324[0x5E4 - 0x324];
    u32 value5E4;
    u8 pad5E8[0x6EC - 0x5E8];
    BodyPart part6EC;
    u8 pad76E[0xA18 - 0x76E];
    Probe probes[4];
} Body;

typedef struct WorldBody {
    u8 pad0[0x40];
    GameVec3 position;
    GameVec3 position4C;
    u8 pad58[0xD0 - 0x58];
    u32 flagsD0;
    u8 padD4[0x300 - 0xD4];
    Area area;
    u32 value360;
    f32 height364;
    f32 value368;
    f32 height36C;
    u8 pad370[0x374 - 0x370];
    FaceObject *object374;
    FaceObject *object378;
    u8 pad37C[0x380 - 0x37C];
    Face *face380;
    Face *face384;
} WorldBody;

s32 fn_800EA898(Body **list, u32 flags, s32 limit);
s32 fn_8018AFE0(void *entity);
s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
void fn_800DD574(s32 kind, void *entity);
void fn_800DD4F4(s32 kind, void *entity);
void fn_800DB794(Body *a, Body *b);
void fn_800DF928(void);
void fn_800DABA4(void);
void fn_800DB128(void);
void fn_800DD228(Body *entity, GameVec3 *from, GameVec3 *to);
s32 fn_800DBE2C(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, GameVec3 *hit, FaceObject **object,
                Face **face, u32 value);
void fn_800DC5D8(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *height, FaceObject **object,
                Face **face, u32 value, f32 *extra);
void fn_800DCA78(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, f32 *height, FaceObject **object,
                Face **face, u32 value, Area *other);
void fn_800DCFA8(Body *entity, GameVec3 *offset, f32 *height, u32 *value, s32 refresh, s32 mask);
void fn_800DD14C(Body *entity, GameVec3 *offset, f32 *height, u32 *value, s32 refresh);
s32 fn_800DCE58(GameVec3 *from, GameVec3 *to, GameVec3 *out, s32 refresh);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
void PSMTXMultVec(f32 (*matrix)[4], GameVec3 *in, GameVec3 *out);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void PSVECScale(const GameVec3 *in, f32 scale, GameVec3 *out);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);

/*
 * Entity queries, one entity list per pass: updates the kind 4 areas, tests every pair, then stores the hit of
 * fn_800DBE2C, the results of up to four probes, and the heights of fn_800DC5D8 and fn_800DCA78. The last loop stores
 * the same two heights for the active world objects.
 */
void fn_800DA3EC(void)
{
    Body *list[256];
    GameVec3 hit;
    GameVec3 from;
    GameVec3 to;
    GameVec3 ahead;
    GameVec3 direction;
    s16 count;
    s16 otherCount;
    Area *area;
    Area *other;
    f32 height;
    FaceObject *faceObject;
    Face *face;
    f32 extra;
    u32 *active = (u32 *)((u8 *)lbl_803381B0 + 0x4C2E0);
    Body *body;
    s32 total;
    s16 i;
    s16 j;

    total = fn_800EA898(list, 0x8003, 0x80);
    for (i = 0; i < total; i++) {
        BodyPart *part;

        body = list[i];
        fn_800DD574(4, body);
        fn_800DD4F4(4, body);
        part = &body->part6EC;
        part->value80 = 0;
    }
    for (i = 0; i < total; i++) {
        for (j = 0; j < total; j++) {
            if (list[i] != list[j] && (!(list[i]->flags8C & 0x2000000) || !(list[j]->flags8C & 0x2000000))) {
                fn_800DB794(list[i], list[j]);
            }
        }
    }
    fn_800DF928();

    total = fn_800EA898(list, 0x1003, 0);
    for (i = 0; i < total; i++) {
        body = list[i];
        if (fn_8018AFE0(body) == 0) {
            body->value2F8 = 0;
            fn_800DDBAC(3, body, &area, &count);
            if ((area->flags & 1) && body->value250 == 0 &&
                fn_800DBE2C(body->state97, &body->position, &body->position25C, area, 0xFF000000, &hit,
                            &body->object308, &body->face318, body->value5E4) != 0) {
                if (body->face318 != 0) {
                    body->value2F8 = body->face318->value0;
                } else {
                    body->value2F8 = 0;
                }
                body->flags174 |= 0x20;
                fn_800DD228(body, &hit, &body->position);
            }
        }
    }

    total = fn_800EA898(list, 0x1000003, 0x80);
    for (i = 0; i < total; i++) {
        body = list[i];
        if (body->state97 == 3 || body->state97 == 1) {
            s32 always = 0;

            if (body->state97 == 3) {
                always = body->value98 == *((u8 *)lbl_803381B0 + 0x52451);
            }
            if (body->state97 == 1) {
                always = 1;
            }
            fn_800DDBAC(3, body, &area, &count);
            if (area->flags & 1) {
                for (j = 0; j < 4; j++) {
                    Probe *probe = &body->probes[j];

                    if ((probe->flags & 8) || always) {
                        if (probe->flags & 1) {
                            fn_800DCFA8(body, &probe->offset, &probe->height34, &probe->value3C, 1, 4);
                        }
                        if (probe->flags & 2) {
                            fn_800DD14C(body, &probe->offset, &probe->height38, &probe->value40, 1);
                        }
                        if (probe->flags & 4) {
                            fn_800DCE58(&probe->from, &probe->to, &probe->hit, 1);
                        }
                    }
                }
            }
        }
    }

    total = fn_800EA898(list, 0x2003, 0);
    for (i = 0; i < total; i++) {
        body = list[i];
        if (fn_8018AFE0(body) == 0) {
            body->value2FC = 0;
            body->value300 = 0;
            fn_800DDBAC(3, body, &area, &count);
            if (area->flags & 1) {
                fn_800DDBAC(4, body, &other, &otherCount);
                if (!(other->flags & 1)) {
                    other = 0;
                }
                PSMTXMultVec(body->matrix, &body->position, &from);
                PSMTXMultVec(body->matrix, &body->position25C, &to);
                body->object310 = body->object30C;
                body->height2D8 = body->height2D4;
                fn_800DC5D8(body->state97, &from, &to, area, 0xFF000000, &body->height2D4, &body->object30C,
                            &body->face31C, body->value5E4, &body->value2DC);
                if ((body->state97 == 1 || body->state97 == 3) && body->position.y <= body->height2D8 &&
                    body->height2D8 > body->height2D4 && (from.x != to.x || from.z != to.z)) {
                    PSVECSubtract(&from, &to, &direction);
                    direction.y = 0.0f;
                    fn_800EA3D0(&direction, &direction);
                    PSVECScale(&direction, area->extent.x, &direction);
                    PSVECAdd(&from, &direction, &ahead);
                    fn_800DC5D8(body->state97, &ahead, &to, area, 0xFF000000, &height, &faceObject, &face,
                                body->value5E4, &extra);
                    if (height > body->height2D8) {
                        body->height2D4 = height;
                        body->object30C = faceObject;
                        body->face31C = face;
                        body->value2DC = extra;
                    }
                }
                if (body->face31C != 0) {
                    body->value2FC = body->face31C->value0;
                } else {
                    body->value2FC = 0;
                }
                if (body->value250 != 0) {
                    body->height2E0 = 32000.0f;
                    body->object314 = 0;
                    body->face320 = 0;
                    body->value5E4 = 0;
                } else {
                    body->height2E4 = body->height2E0;
                    fn_800DCA78(body->state97, &from, &to, area, 0xFF000000, &body->height2E0, &body->object314,
                                &body->face320, body->value5E4, other);
                    if (body->face320 != 0) {
                        body->value300 = body->face320->value0;
                    } else {
                        body->value300 = 0;
                    }
                    if (body->height2D4 >= body->height2E0) {
                        if (from.y > to.y) {
                            body->height2D4 = body->height2D8;
                        } else {
                            body->height2E0 = body->height2E4;
                        }
                        if (body->object314 != 0 && body->object314->order4 != 0) {
                            body->height2E0 = body->height2E4;
                        }
                        if (body->object30C != 0 && body->object30C->order4 != 0) {
                            body->height2D4 = body->height2D8;
                        }
                    }
                }
            }
        }
    }
    fn_800DABA4();

    for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            WorldBody *object = (WorldBody *)&lbl_803381B0->worldObjects[i];

            area = &object->area;
            if (object->area.flags & 1) {
                if (object->flagsD0 & 0x20000) {
                    fn_800DC5D8(7, &object->position, &object->position4C, area, 0xFF000000, &object->height364,
                                &object->object374, &object->face380, object->value360, &object->value368);
                }
                if (object->flagsD0 & 0x40000) {
                    fn_800DCA78(7, &object->position, &object->position4C, area, 0xFF000000, &object->height36C,
                                &object->object378, &object->face384, object->value360, 0);
                }
            }
        }
    }
    fn_800DB128();
}
