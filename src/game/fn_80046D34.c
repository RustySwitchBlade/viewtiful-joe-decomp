#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

/* World object data at 0x114: a flag word, then a copy of the entity's 0x90..0x93 bytes. */
typedef struct {
    u32 flags;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
} ObjectOwnerData;

extern u8 lbl_80216FDC[];

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
f32 fn_800E93E8(f32, f32, f32);
int fn_800E36CC(void *);
int fn_800E95A8(const GameTransform *, const GameTransform *);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
void fn_800E9668(GameTransform *, const GameVec3 *);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800EA618(void *, GameEntity *, int);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800C5C38(void *);
void fn_800A26D0(GameEntity *);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_800FE8C0(GameEntity *, int, int);
void fn_80018CF0(GameEntity *, int, int);
GameEntity *fn_8009F3C4(int, int, int, int, int, int, f32, f32, f32, f32, int, int);
void fn_800F89C4(GameMatrix, GameVec3);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
f32 fn_800E9124(const GameVec3 *, const GameVec3 *);

/*
 * Per-frame handler that steps through state92: turns toward angle2EC, spawns a type-0x2D5 object into
 * objectFE0, shifts 80 along z, falls to referenceY, spawns two type-0x128 objects and picks the next state.
 */
void fn_80046D34(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *object;
    f32 turn;

    switch (e->state92) {
    case 0:
        if ((s8)lbl_803381B0->resetArea[0x11] > 1) {
            fn_800E348C(e, 0x23, 0, 0x14, 6);
        } else {
            fn_800E348C(e, 0x23, 0, 0x10, 6);
        }
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        fn_80129E1C(e, 0x16, 0);
        e->value7C4 = 0.0f;
        e->state830 = 0xF0;
        e->state92++;
    case 1: {
        GameVec3 *offset = &e->offset268;

        turn = fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.20943952f);
        e->transform.rotation.y += turn;
        while (e->transform.rotation.y >= PI) {
            e->transform.rotation.y -= TAU;
        }
        while (e->transform.rotation.y <= -PI) {
            e->transform.rotation.y += TAU;
        }
        if ((fn_800E36CC(e) != 0 && turn == 0.0f) ||
            (fn_800E95A8(&e->transform, &player->transform) != 0 &&
             fn_800E90A4(&e->transform.position, &player->transform.position) <= 52900.0f &&
             player->transform.position.y >= e->transform.position.y + 120.00001f && player->state7E7 != 0)) {
            e->state92++;
        }
        if (e->valueF4 == 17.0f || e->valueF4 == 28.0f || e->valueF4 == 39.0f || e->valueF4 == 48.0f ||
            e->valueF4 == 59.0f) {
            fn_80129E1C(e, 0x17, 0);
        } else if (e->valueF4 == 68.0f) {
            fn_80129E1C(e, 0x17, 0);
        }
        fn_800E9668(&e->transform, offset);
        break;
    }
    case 2:
        fn_800E348C(e, 0x26, 0, 0x10, 3);
        e->flags8C &= ~0x8000;
        object = fn_800C503C(0x2D5, 1, e->value84, 2);
        if (object != NULL) {
            ObjectOwnerData *data = (ObjectOwnerData *)&object->vector114;

            if (e->transform.rotation.y >= PI / 2) {
                object->flagsD0 |= 4;
            }
            object->flags10C = 0x1040100;
            object->valueD4 = -1;
            object->position90.z = 1.6f;
            fn_800EA618(&object->unk258, e, -1);
            data->flags |= 1;
            data->kind90 = e->kind90;
            data->state91 = e->state91;
            data->state92 = e->state92;
            data->state93 = e->state93;
        }
        e->objectFE0 = object;
        fn_80129E1C(e, 0x18, 0);
        fn_80129E1C(e, 0x19, 0);
        e->value796 = 0;
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        } else if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_80216FDC);
        }
        break;
    case 4:
        fn_800E348C(e, 0x24, 0, 0x405, 0);
        if (e->transform.rotation.y < PI / 2) {
            e->transform.rotation.y = 0.0f;
            e->transform.position.z += 80.0f;
        } else {
            e->transform.rotation.y = PI;
            e->transform.position.z -= 80.0f;
        }
        e->transform.position.y += 75.0f;
        e->state7E7 = 1;
        e->value7EC = 12.0f;
        e->speed7F0 = 7.2799997f;
        e->flags7E8 = 0x80000101;
        if (e->transform.rotation.y <= PI / 2) {
            e->flags7E8 |= 0x2000000;
        } else {
            e->flags7E8 |= 0x1000000;
        }
        fn_80129E1C(e, 0x19, 0);
        e->state92++;
    case 5:
        if (fn_800E36CC(e) != 0) {
            fn_80129E1C(e, 0x19, 0);
        }
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_80216FDC);
        }
        if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            object = e->objectFE0;
            if (object != NULL) {
                fn_800C5C38(object);
            }
            e->objectFE0 = NULL;
            e->state92++;
        }
        break;
    case 6:
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        e->flags8C |= 0x8000;
        e->value7EC = step * 1.8f;
        break;
    case 7:
        fn_800E348C(e, 0x25, 0, 0x10, 2);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        e->state830 = 0;
        e->value7EC = 0.0f;
        fn_80129E1C(e, 0x19, 0);
        e->state92++;
    case 8:
        fn_800E36CC(e);
        fn_800E9668(&e->transform, &e->offset268);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92++;
        } else if (e->value7EC > 0.0f) {
            e->value7EC += step * 1.4f;
        } else {
            e->value7EC += step * 0.7f;
        }
        break;
    case 9:
        fn_800E348C(e, 5, 0, 0, 4);
        object = fn_800C503C(0x128, 1, e->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.02f;
            object->valueD4 = 0x32;
        }
        object = fn_800C503C(0x128, 1, e->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.02f;
            object->valueD4 = 0x32;
        }
        fn_80129E1C(e, 0x1C, 0);
        e->value796 = 0;
        e->state92++;
    case 10:
        if (fn_800E36CC(e) != 0) {
            e->value7D6++;
            if (fn_800E95A8(&e->transform, &player->transform) != 0) {
                if (e->value7D6 > 5) {
                    fn_800FE8D8(e, 1, 1, 7, 0);
                } else {
                    fn_800FE8C0(e, 1, 1);
                }
            } else {
                fn_800FE8C0(e, 1, 10);
            }
        }
        break;
    }
}

/*
 * Per-frame handler with two states: plays sounds and spawns type-0x128 objects at set frames of valueF4; at frame 78
 * creates an entity at an offset turned by this one's rotation and sets its value7AC..value7B4, from the angle to the
 * player unless its state95 is set.
 */
void fn_80047580(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x27, 0, 0x10, 6);
        e->transform.rotation.y = e->angle2EC;
        e->valueA4 = 0.0f;
        fn_80018CF0(e, 1, 0);
        e->value7C4 = 0.0f;
        fn_80129E1C(e, 0x10, 0);
        fn_80129E1C(e, 0x13, 0);
        e->state92++;
    case 1: {
        f32 frame;

        if (fn_800E36CC(e) != 0) {
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
            fn_80018CF0(e, 0, 0);
            if (e->state95 == 0) {
                fn_800FE8C0(e, 1, 0);
            } else {
                fn_800FE8C0(e, 1, 13);
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        e->valueA4 += step;
        frame = e->valueF4;
        if (frame == 30.0f) {
            fn_80129E1C(e, 0x11, 0);
        }
        if (frame > 30.0f && frame < 40.0f && e->valueA4 >= 2.0f) {
            GameWorldObject *object = fn_800C503C(0x128, 1, e->value84, 0x10);

            if (object != NULL) {
                object->flagsD0 |= 0x2000;
            }
            e->valueA4 = 0.0f;
        }
        if (frame == 78.0f) {
            GameEntity *o = fn_8009F3C4(-1, 0x6B707, 0xA7, 0, 0xFF, 0x202, e->transform.rotation.y, e->transform.position.x,
                                        e->transform.position.y, e->transform.position.z, 0xFF, e->group794);

            if (o != NULL) {
                GameMatrix m;
                GameVec3 offset;

                fn_80129E1C(e, 0x12, 0);
                fn_80129E1C(e, 0x14, 0);
                if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
                    offset.x = 0.0f;
                    offset.y = 205.0f;
                    offset.z = 85.0f;
                } else {
                    offset.x = 0.0f;
                    offset.y = 205.0f;
                    offset.z = 125.0f;
                }
                fn_800F89C4(m, e->transform.rotation);
                PSMTXMultVec(m, &offset, &offset);
                PSVECAdd(&o->transform.position, &offset, &o->transform.position);
                if (o->state95 == 0) {
                    f32 speed;
                    f32 angle = PI - fn_800E9124(&o->transform.position, &player->transform.position);

                    while (angle >= PI) {
                        angle -= TAU;
                    }
                    while (angle <= -PI) {
                        angle += TAU;
                    }
                    angle = angle * 180.0f / PI;
                    if (angle >= 60.0f) {
                        angle = 60.0f;
                    }
                    if (angle <= -60.0f) {
                        angle = -60.0f;
                    }
                    speed = 10.0f;
                    if (angle < 0.0f) {
                        if (angle > -5.0f) {
                            o->value7B4 = angle;
                            if (angle < 0.0f) {
                                o->value7B4 = -angle;
                            }
                        } else if (angle < -20.0f) {
                            o->value7B4 = 1.0f;
                        } else if (angle < -13.0f) {
                            o->value7B4 = 1.5f;
                            speed = 8.0f;
                        } else if (angle < -10.0f) {
                            if (angle < 0.0f) {
                                o->value7B4 = -angle / 9.0f;
                            } else {
                                o->value7B4 = angle / 9.0f;
                            }
                        } else {
                            o->value7B4 = -angle / 5.0f;
                        }
                    } else {
                        o->value7B4 = angle + 18.0f;
                    }
                    if (o->value7B4 < 0.0f) {
                        o->value7B4 = 0.0f;
                    }
                    if (o->value7B4 >= 20.0f) {
                        o->value7B4 = 0.0f;
                    }
                    angle /= 10.0f;
                    o->value7AC = angle * 12.0f;
                    o->angle7B0 = speed * 5.6f;
                } else {
                    o->value7B4 = 25.0f;
                    o->value7AC = 12.0f;
                    o->angle7B0 = 56.0f;
                }
                o->owner7A4 = e;
                o->referenceY = e->referenceY;
                o->value78 = 0.45f;
                o->value7C = 0.45f;
                o->scale80 = 0.45f;
            }
            fn_80018CF0(e, 0, 1);
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
        }
        break;
    }
    }
}
