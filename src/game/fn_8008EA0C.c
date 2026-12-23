/* Boss-defeat effects: the owner's burst, and the splash of hits, sparks and smoke
   that fn_8008EE4C spawns. One source file by the shared vector initializer. */
#include "game.h"

/* Entity fields game_entity.h does not name, seen as a second view. */
typedef struct {
    u8 pad0[0x1B4];
    GameVec3 vector1B4;
    GameVec3 vector1C0;
    u8 pad1CC[0x25C - 0x1CC];
    GameVec3 vector25C;
    u8 pad268[0x2D0 - 0x268];
    u32 value2D0;
    u8 pad2D4[0x7F4 - 0x2D4];
    s16 value7F4;
    s16 value7F6;
} EffectEntity;
#define EFFECT(e) ((EffectEntity *)(e))

extern GameEntity lbl_802C6280;
extern u8 lbl_8021BF40[];
extern u8 lbl_8021BF78[];
extern u8 lbl_8021BFB0[];
extern u8 lbl_8021BFE8[];

int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void *, GameEntity *, int);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800900E8(GameEntity *);
void fn_800DD9A0(GameEntity *, void *table);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FA450(GameEntity *, s32);
GameEntity *fn_8019D610(u32 id, int a);
void PSMTXMultVec(GameEntity *owner, GameVec3 *pos, GameVec3 *out);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
void fn_800F947C(s32, GameVec3 *, u8);

void fn_8008EA0C(GameEntity *e) {
    GameVec3 pos = {0.0f, 200.0f, -40.0f};
    GameEntity *child = NULL;

    e->state830 = 0;
    e->flags8C &= ~0xB700;
    child = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xB8, 0, EFFECT(e)->value2D0, 0.0f, e->transform.position.x, e->transform.position.y, e->transform.position.z, e->flags790, e->group794);
    if (child != NULL) {
        e->vector19C = pos;
        e->position184 = e->vector19C;
        e->transform.position = e->position184;
        EFFECT(e)->vector1C0 = e->transform.position;
        EFFECT(e)->vector1B4 = EFFECT(e)->vector1C0;
        EFFECT(e)->vector25C = EFFECT(e)->vector1B4;
        e->flags8C &= ~0x40000;
        fn_800EA618(&e->unk250, child, 0);
        e->owner1060 = child;
    } else {
        e->flags7A8 |= 0x80000000;
    }
    e->valueFAC = 0x1F4;
    EFFECT(e)->value7F6 = 0;
    EFFECT(e)->value7F4 = 0;
    e->index9C = e->state95 * 10;
    e->kind90 = 1;
}

void fn_8008EB8C(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 pos = {0.0f, 200.0f, -40.0f};

    e->transform.position = pos;
    e->flags7A8 |= 0x100;
    switch (e->state91) {
    case 0:
        if (--e->index9C < 0) {
            e->state91++;
        }
        break;
    case 1:
        e->offset268.z += step * 1.6f;
        if (e->offset268.z > 20.0f) {
            e->offset268.z = 20.0f;
        }
        e->transform.rotation.z += e->offset268.z * step * 3.14159274f / 180.0f;
        if (e->transform.rotation.z > 2.32f) {
            e->transform.rotation.z = 2.32f;
            if ((lbl_803381B0->flagsAB0 & 0x300) && !(e->flags8C & 0x80)) {
                fn_80129E1C(e, 2, 0);
            }
            fn_800900E8(e);
            e->state91++;
            e->offset268.z = 0.0f;
        }
        break;
    case 2:
        if (--e->index9C < 0) {
            e->state91++;
        }
        break;
    case 3:
        e->transform.rotation.z -= step * 6.0f * 3.14159274f / 180.0f;
        if (e->transform.rotation.z < 0.0f) {
            e->transform.rotation.z = 0.0f;
            e->index9C = 60;
            e->state91++;
        }
        break;
    case 4:
        if (--e->index9C < 0) {
            e->state91 = 1;
        }
        break;
    }
    if (e->state91 >= 1 && e->state91 <= 3) {
        fn_800DD9A0(e, lbl_8021BF40);
        fn_800DD9A0(e, lbl_8021BF78);
        fn_800DD9A0(e, lbl_8021BFE8);
    }
    fn_800DD9A0(e, lbl_8021BFB0);
}

void fn_8008EDF4(GameEntity *e) {
    fn_800FE8C0(e, 1, 3);
    e->state830 = 0;
    if (e->valueFAC < 0) {
        fn_800FE8C0(e, 3, 0);
    }
}

#define RAND_ANGLE(x) ((f32)(x) * 360.0f * (1.0f / 4096.0f))
#define RAND() fn_8019D630()

void fn_8008EE4C(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 pos;
    GameVec3 base = ((GameEntity *)e->unk250)->transform.position;
    GameVec3 offsets[3] = {{0.0f, 100.0f, 0.0f}, {0.0f, 100.0f, 20.0f}, {0.0f, 70.0f, -20.0f}};
    GameEntity *owner;
    GameWorldObject *o;
    s32 side;
    s16 i;

    fn_800FA450(player, 1);
    fn_80129E1C(e, 1, 0);
    if (base.z - 80.0f <= player->transform.position.z && player->transform.position.z <= base.z + 80.0f) {
        if (player->transform.position.y >= base.y) {
            side = (player->transform.position.z >= base.z) ? 0 : 1;
        } else {
            side = (player->transform.position.z >= base.z) ? 0 : 1;
        }
    } else {
        side = (player->transform.position.z >= base.z) ? 0 : 1;
    }
    owner = fn_8019D610(e->value84, 0);

    pos.x = owner->transform.position.x;
    pos.y = owner->transform.position.y + 20.0f;
    pos.z = owner->transform.position.z;
    PSMTXMultVec(owner, &pos, &pos);
    o = fn_800C513C(0x293, 2, &pos);
    if (o != NULL) {
        o->flagsD0 |= 0x80;
        o->valueC4 = 0.94f;
        o->position90.z = 1.4f;
        o->value70 = -1.0f;
        o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
        o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        switch (side) {
        case 0:
            o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
            o->vector58.z = -(fn_8019D6A4() * 10.0f);
            o->vector58.x = -(fn_8019D6A4() * 10.0f);
            break;
        case 1:
            o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
            o->vector58.z = fn_8019D6A4() * 10.0f;
            o->vector58.x = fn_8019D6A4() * 10.0f;
            break;
        }
        o->position90.z = 1.5f;
    }

    pos.x = owner->transform.position.x;
    pos.y = owner->transform.position.y + 80.0f;
    pos.z = owner->transform.position.z;
    PSMTXMultVec(owner, &pos, &pos);
    o = fn_800C513C(0x292, 2, &pos);
    if (o != NULL) {
        o->flagsD0 |= 0x80;
        o->valueC4 = 0.94f;
        o->position90.z = 1.4f;
        o->value70 = -1.0f;
        o->value88 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        switch (side) {
        case 0:
            o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
            o->vector58.z = -(fn_8019D6A4() * 10.0f);
            o->vector58.x = -(fn_8019D6A4() * 10.0f);
            break;
        case 1:
            o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
            o->vector58.z = fn_8019D6A4() * 10.0f;
            o->vector58.x = fn_8019D6A4() * 10.0f;
            break;
        }
        o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
        o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        o->position90.z = 1.5f;
    }

    for (i = 0; i <= 2; i++) {
        pos.x = owner->transform.position.x;
        pos.y = owner->transform.position.y + 80.0f;
        pos.z = owner->transform.position.z + (f32)((u8)(RAND() % 50) - 25);
        PSMTXMultVec(owner, &pos, &pos);
        o = fn_800C513C(0x294, 2, &pos);
        if (o != NULL) {
            o->flagsD0 |= 0x80;
            o->valueC4 = 0.94f;
            o->position90.z = 1.4f;
            o->value70 = -1.0f;
            o->value88 = RAND_ANGLE((s32)(RAND() & 3) - 2);
            switch (side) {
            case 0:
                o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                o->vector58.z = -(fn_8019D6A4() * 10.0f);
                o->vector58.x = -(fn_8019D6A4() * 10.0f);
                break;
            case 1:
                o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                o->vector58.z = fn_8019D6A4() * 10.0f;
                o->vector58.x = fn_8019D6A4() * 10.0f;
                break;
            }
            o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
            o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
            o->position90.z = 1.5f;
        }
    }

    fn_8019D610(((GameEntity *)e->unk250)->value84, 0);
    pos.x = base.x;
    pos.y = base.y + 40.0f;
    pos.z = base.z;
    o = fn_800C513C(0x290, 2, &pos);
    if (o != NULL) {
        o->group24C = e->group794;
        o->flags248 |= 0x40000;
        o->valueC4 = 0.94f;
        o->value70 = -1.0f;
        o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
        o->vector58.y = (f32)((u8)(RAND() % 20) + 5);
        o->vector58.z = (f32)((s32)(RAND() & 3) + 6);
        if (RAND() & 1) {
            o->vector58.z = -o->vector58.z;
        }
        o->vector58.x = (f32)(-13 - (s32)(RAND() & 3));
        o->value88 = RAND_ANGLE((u8)(RAND() % 10) - 3);
        o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        o->position90.z = 1.8f;
    }

    for (i = 0; i <= 2; i++) {
        pos.x = base.x + offsets[i].x;
        pos.y = base.y + offsets[i].y;
        pos.z = base.z + offsets[i].z;
        o = fn_800C513C(0x291, 2, &pos);
        if (o != NULL) {
            o->group24C = e->group794;
            o->flags248 |= 0x40000;
            o->valueC4 = 0.94f;
            o->value70 = -1.0f;
            o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
            o->vector58.y = (f32)((u8)(RAND() % 20) + 5);
            o->vector58.z = (f32)((s32)(RAND() & 3) + 6);
            if (RAND() & 1) {
                o->vector58.z = -o->vector58.z;
            }
            o->vector58.x = (f32)(-6 - (s32)(RAND() & 3));
            o->value88 = RAND_ANGLE((u8)(RAND() % 10) - 3);
            o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
            o->position90.z = 1.3f;
        }
    }

    pos.x = base.x;
    pos.y = base.y + 100.0f;
    pos.z = base.z - 20.0f;
    o = fn_800C513C(0x291, 2, &pos);
    if (o != NULL) {
        o->group24C = e->group794;
        o->flags248 |= 0x40000;
        o->valueC4 = 0.94f;
        o->value70 = -1.0f;
        o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
        o->vector58.y = (f32)((u8)(RAND() % 20) + 5);
        o->vector58.z = (f32)((s32)(RAND() & 3) + 6);
        if (RAND() & 1) {
            o->vector58.z = -o->vector58.z;
        }
        o->vector58.x = (f32)(-6 - (s32)(RAND() & 3));
        o->value88 = RAND_ANGLE((s32)(RAND() & 7) - 3);
        o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        o->flagsD0 |= 4;
        o->position90.z = 1.5f;
    }

    pos.x = base.x;
    pos.y = base.y + 250.0f;
    pos.z = base.z;
    o = fn_800C513C(0x28E, 2, &pos);
    if (o != NULL) {
        o->group24C = e->group794;
        o->flags248 |= 0x40000;
        o->valueC4 = 0.94f;
        o->position90.z = 1.4f;
        o->value70 = -1.0f;
        o->value88 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        o->vector58.y = (f32)((u8)(RAND() % 20) + 5);
        o->vector58.z = (f32)((s32)(RAND() & 3) + 6);
        if (RAND() & 1) {
            o->vector58.z = -o->vector58.z;
        }
        o->vector58.x = (f32)(-6 - (s32)(RAND() & 3));
        o->value88 = RAND_ANGLE((u8)(RAND() % 10) - 3);
        o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        o->position90.z = 1.5f;
    }

    pos.x = base.x;
    pos.y = base.y + 170.0f;
    pos.z = base.z;
    o = fn_800C513C(0x28F, 2, &pos);
    if (o != NULL) {
        o->group24C = e->group794;
        o->flags248 |= 0x40000;
        o->valueC4 = 0.94f;
        o->position90.z = 1.4f;
        o->value70 = -1.0f;
        o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
        o->vector58.y = (f32)((u8)(RAND() % 20) + 5);
        o->vector58.z = (f32)((s32)(RAND() & 3) + 6);
        if (RAND() & 1) {
            o->vector58.z = -o->vector58.z;
        }
        o->vector58.x = (f32)(-6 - (s32)(RAND() & 3));
        o->value88 = RAND_ANGLE((u8)(RAND() % 12) - 3);
        o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
        o->position90.z = 1.8f;
    }

    e->flags7A8 = 0x80000000;
    pos = ((GameEntity *)e->unk250)->transform.position;
    pos.x = 0.0f;
    fn_800F947C(0, &pos, e->value831);
}
