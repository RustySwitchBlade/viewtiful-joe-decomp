#include "game_entity.h"

#define PI 3.1415927f
#define TAU 6.2831855f

/* One entry of lbl_80215BB4: a start vector and a list of points */
typedef struct SpawnGroup {
    f32 x;
    f32 y;
    int count;
    GameVec3* points;
} SpawnGroup;

typedef struct EntityAngle {
    u8 pad0[0x1AC];
    f32 angle1AC;
} EntityAngle;

extern SpawnGroup lbl_80215BB4[];

GameEntity* fn_8009F4E8(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void PSVECAdd(const GameVec3* a, const GameVec3* b, GameVec3* ab);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, const GameVec3* in, GameVec3* out);
void fn_800EA3D0(GameVec3* input, GameVec3* output);
void fn_800A1B68(GameEntity* entity);

/* Spawns child entities at an offset from the entity. Mode 2 spawns one per point of the group `index`
   selects; the other modes spawn one child. */
void fn_800324C0(GameEntity* entity, int mode, int index) {
    GameEntity* child;
    GameVec3 offset;
    GameMatrix m;
    int i;

    switch (mode) {
    case 0:
        offset.x = 0.0f;
        offset.y = 50.0f;
        offset.z = entity->transform.rotation.y > 0.0f ? 140.0f : -140.0f;
        PSVECAdd(&offset, &entity->transform.position, &offset);
        child = fn_8009F4E8(-1, 0x9AB007, 0x91, 0, 0xFF, 0x202, entity->transform.rotation.y,
                            offset.x, offset.y, offset.z, entity->value831, entity->group794);
        if (child != NULL) {
            child->angle2EC = entity->transform.rotation.y + PI;
            while (child->angle2EC >= PI) {
                child->angle2EC -= TAU;
            }
            while (child->angle2EC <= -PI) {
                child->angle2EC += TAU;
            }
            child->value7EC = -0.0f;
            child->timer9D4 = entity->transform.rotation.y > 0.0f ? index + 20.0f : -(index + 20.0f);
            child->owner7A4 = entity;
            fn_80129E1C(entity, 0x23, 1);
        }
        break;
    case 1:
        offset.x = 0.0f;
        offset.y = 100.0f;
        offset.z = 100.0f;
        PSMTXRotRad(m, 'y', entity->transform.rotation.y);
        PSMTXMultVec(m, &offset, &offset);
        PSVECAdd(&offset, &entity->transform.position, &offset);
        child = fn_8009F4E8(-1, 0x96B007, 0x96, 1, 0xFF, 0x202, entity->transform.rotation.y,
                            offset.x, offset.y, offset.z, entity->value831, entity->group794);
        if (child != NULL) {
            child->transform.rotation.y = entity->transform.rotation.y - 1.5707964f;
            while (child->transform.rotation.y >= PI) {
                child->transform.rotation.y -= TAU;
            }
            while (child->transform.rotation.y <= -PI) {
                child->transform.rotation.y += TAU;
            }
            child->owner7A4 = entity;
        }
        break;
    case 2:
        for (i = 0; i < lbl_80215BB4[index].count; i++) {
            offset.x = -100.0f;
            offset.y = 100.0f;
            offset.z = 0.0f;
            PSMTXRotRad(m, 'y', entity->transform.rotation.y);
            PSMTXMultVec(m, &offset, &offset);
            PSVECAdd(&offset, &entity->transform.position, &offset);
            child = fn_8009F4E8(-1, 0x96B007, 0x91, 2, 0xFF, 0x202, entity->transform.rotation.y,
                                offset.x, offset.y, offset.z, entity->value831, entity->group794);
            if (child != NULL) {
                child->angle2EC = ((EntityAngle*)entity)->angle1AC + PI;
                child->value7AC = lbl_80215BB4[index].x;
                child->angle7B0 = lbl_80215BB4[index].y;
                child->value7B4 = 0.0f;
                fn_800EA3D0((GameVec3*)&child->value7AC, (GameVec3*)&child->value7AC);
                child->value7AC = 0.0f;
                child->value7B4 = 0.0f;
                child->value7C4 = lbl_80215BB4[index].points[i].x;
                child->value7C8 = lbl_80215BB4[index].points[i].y + 300.0f;
                child->value7CC = lbl_80215BB4[index].points[i].z;
                fn_800EA3D0((GameVec3*)&child->value7C4, (GameVec3*)&child->value7C4);
                child->transform.rotation.y = entity->transform.rotation.y - 1.5707964f;
                while (child->transform.rotation.y >= PI) {
                    child->transform.rotation.y -= TAU;
                }
                while (child->transform.rotation.y <= -PI) {
                    child->transform.rotation.y += TAU;
                }
                child->owner7A4 = entity;
            }
        }
        break;
    case 3:
    case 4:
    case 5:
        offset.x = 0.0f;
        offset.y = 50.0f;
        if (entity->transform.rotation.y > 0.0f) {
            offset.z = 140.0f;
        } else {
            offset.z = -140.0f;
        }
        PSVECAdd(&offset, &entity->transform.position, &offset);
        child = fn_8009F4E8(-1, 0x9AB007, 0x91, mode, 0xFF, 0x202, entity->transform.rotation.y,
                            offset.x, offset.y, offset.z, entity->value831, entity->group794);
        if (child != NULL) {
            child->angle2EC = entity->transform.rotation.y + PI;
            while (child->angle2EC >= PI) {
                child->angle2EC -= TAU;
            }
            while (child->angle2EC <= -PI) {
                child->angle2EC += TAU;
            }
            child->timer9D4 = entity->transform.rotation.y > 0.0f ? index + 20.0f : -(index + 20.0f);
            child->owner7A4 = entity;
            if (mode == 3) {
                if (entity->transform.rotation.y > 0.0f) {
                    if (index == 0) {
                        child->angle7B0 = 600.0f;
                    } else if (index == 1) {
                        child->angle7B0 = 900.0f;
                    } else if (index == 2) {
                        child->angle7B0 = 1200.0f;
                    }
                    offset.z = 140.0f;
                } else {
                    if (index == 0) {
                        child->angle7B0 = 650.0f;
                    } else if (index == 1) {
                        child->angle7B0 = 950.0f;
                    } else if (index == 2) {
                        child->angle7B0 = 1250.0f;
                    }
                    offset.z = -140.0f;
                }
            } else if (mode == 4) {
                if (index == 0) {
                    child->angle7B0 = 650.0f;
                } else if (index == 1) {
                    child->angle7B0 = 950.0f;
                } else if (index == 2) {
                    child->angle7B0 = 1250.0f;
                }
                if (entity->transform.rotation.y > 0.0f) {
                    offset.z = 140.0f;
                } else {
                    offset.z = -140.0f;
                }
            } else if (mode == 5) {
                if (index == 0) {
                    child->angle7B0 = 600.0f;
                } else if (index == 1) {
                    child->angle7B0 = 750.0f;
                } else if (index == 2) {
                    child->angle7B0 = 900.0f;
                } else if (index == 3) {
                    child->angle7B0 = 1050.0f;
                }
                if (entity->transform.rotation.y > 0.0f) {
                    offset.z = 140.0f;
                } else {
                    offset.z = -140.0f;
                }
            }
            fn_80129E1C(entity, 0x23, 0);
        }
        break;
    }
}

void fn_80032CB8(GameEntity* entity) {
    entity->timer7DC = 0.0f;
    entity->flags7A8 &= ~0x100;
    fn_800A1B68(entity);
}
