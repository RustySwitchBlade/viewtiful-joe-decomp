/* fn_80085854 (0x80085854, 2584 bytes): per-frame update of a lift that moves between five heights.
   state91 0/2/4/6/8 hold the lift at stop 4..0; 1/3/5/7 move it toward the next stop and then call
   fn_800FE8D8 with the next state; 9 is the ending sequence (spawns object 0x125, fades the colour
   bytes at 0x275/0x276, starts two sounds, sinks along z and resets). The table row is chosen by the
   area byte at Game+0xC8D. Plain C: no register bindings, barriers or volatile accesses.
   Local structs name only the offsets this function touches; names are neutral. The two
   stage/area tests compile to one masked word compare each (GCC merges the adjacent byte tests). */
#include "types.h"
#include "game_math.h"
#include "game_entity.h"

#define GAME lbl_803381B0
float fabsf(float);
double fabs(double);

typedef struct Actor Actor;
struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x84 - 0x6C];
    u32 value84;
    u8 pad88[4];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 pad93[0xA4 - 0x93];
    f32 timerA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x19C - 0x17C];
    GameVec3 vector19C;
    u8 pad1A8[0x274 - 0x1A8];
    u8 color274;
    u8 color275;
    u8 color276;
    u8 color277;
    u8 pad278[0x304 - 0x278];
    s32 id304;
    u8 pad308[0x795 - 0x308];
    s8 group795;
    u8 pad796[0x79A - 0x796];
    s16 handle79A;
    u8 pad79C[0xB34 - 0x79C];
    s32 soundB34;
    s32 soundB38;
    u8 padB3C[0xFE0 - 0xB3C];
    GameWorldObject *objectFE0;
    u8 padFE4[0x1060 - 0xFE4];
    Actor *child1060;
};

typedef struct Record44 {
    f32 value0;
    u8 pad4[0x40];
} Record44;

typedef struct Work {
    u8 pad0[0x124];
    u32 flags124;
    u8 pad128[0xAB0 - 0x128];
    u32 flagsAB0;
    u8 padAB4[0xC8C - 0xAB4];
    u8 stageC8C;
    u8 areaC8D;
    u8 padC8E[0x1CF0 - 0xC8E];
    Record44 records1CF0[0x100];
    u8 pad60F0[0x52478 - 0x60F0];
    f32 value52478;
} Work;

extern Work *lbl_803381B0;
extern u8 lbl_8021B638[];
extern u8 lbl_8021B280[];

int fn_80129E1C(Actor *entity, int sound, int b);
void fn_800FE8D8(Actor *entity, int a, int b, int c, int d);
void fn_800DDA94(Actor *entity, void *table, s32 count);
void fn_800DDAF0(Actor *entity, void *table, s32 count);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800EA618(void *link, Actor *entity, int mode);
s32 fn_80005378(s32, s32, f32);
void fn_8012A688(s32 *handle, s32 id, Actor *entity, s32, s32);
s32 fn_80126AC0(u16 group, s32 id);
void fn_8012A7CC(s32 *handle, GameVec3 *position, s32 volume, s16 pan);
void fn_8008626C(Actor *entity);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);

void fn_80085854(Actor *e)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 delta;
    GameVec3 old;
    GameVec3 table[2][5] = {
        {
            { 0.0f, -100.0f, 12900.0f },
            { 0.0f, 500.0f, 12900.0f },
            { 0.0f, 1100.0f, 12900.0f },
            { 0.0f, 1700.0f, 12900.0f },
            { 0.0f, 2300.0f, 12900.0f },
        },
        {
            { 0.0f, 100.0f, 12900.0f },
            { 0.0f, -500.0f, 12900.0f },
            { 0.0f, -1100.0f, 12900.0f },
            { 0.0f, -1700.0f, 12900.0f },
            { 0.0f, -2300.0f, 12900.0f },
        },
    };
    f32 speeds[2] = { 10.0f, -10.0f };
    s32 idx;
    s32 done;
    f32 scale;
    f32 ratio;
    Actor *child;
    GameWorldObject *obj;

    if (GAME->flags124 & 0x40) {
        return;
    }
    old = e->position;
    if (GAME->areaC8D == 0) {
        idx = 0;
    } else {
        idx = 1;
    }
    child = e->child1060;
    if (child != NULL) {
        switch (e->state91) {
        case 8:
        case 9:
            child->flags8C |= 4;
            child->position.z -= 20.0f;
            if (child->position.z < 0.0f) {
                child->position.z = 0.0f;
            }
            break;
        default:
            child->flags8C &= ~4;
            break;
        }
    }
    e->flags178 &= ~0x4000;
    switch (e->state91) {
    case 0:
        e->position.x = table[idx][4].x;
        e->position.y = table[idx][4].y;
        e->position.z = table[idx][4].z;
        break;
    case 1:
        switch (e->state92) {
        case 0:
            fn_80129E1C(e, 0, 0);
            e->state92++;
        case 1:
            e->position.y -= speeds[idx] * GAME->value52478;
            done = 0;
            if (idx == 0 && e->position.y <= table[idx][3].y) {
                done = 1;
            }
            if (idx == 1 && e->position.y >= table[idx][3].y) {
                done = 1;
            }
            if (done) {
                e->position.x = table[idx][3].x;
                e->position.y = table[idx][3].y;
                e->position.z = table[idx][3].z;
                fn_800FE8D8(e, e->kind90, 2, 0, 0);
            }
            break;
        }
        break;
    case 2:
        e->position.x = table[idx][3].x;
        e->position.y = table[idx][3].y;
        e->position.z = table[idx][3].z;
        break;
    case 3:
        switch (e->state92) {
        case 0:
            fn_80129E1C(e, 0, 0);
            e->state92++;
        case 1:
            e->position.y -= speeds[idx] * GAME->value52478;
            done = 0;
            if (idx == 0 && e->position.y <= table[idx][2].y) {
                done = 1;
            }
            if (idx == 1 && e->position.y >= table[idx][2].y) {
                done = 1;
            }
            if (done) {
                e->position.x = table[idx][2].x;
                e->position.y = table[idx][2].y;
                e->position.z = table[idx][2].z;
                fn_800FE8D8(e, e->kind90, 4, 0, 0);
            }
            break;
        }
        break;
    case 4:
        e->position.x = table[idx][2].x;
        e->position.y = table[idx][2].y;
        e->position.z = table[idx][2].z;
        break;
    case 5:
        switch (e->state92) {
        case 0:
            fn_80129E1C(e, 0, 0);
            e->state92++;
        case 1:
            e->position.y -= speeds[idx] * GAME->value52478;
            done = 0;
            if (idx == 0 && e->position.y <= table[idx][1].y) {
                done = 1;
            }
            if (idx == 1 && e->position.y >= table[idx][1].y) {
                done = 1;
            }
            if (done) {
                e->position.x = table[idx][1].x;
                e->position.y = table[idx][1].y;
                e->position.z = table[idx][1].z;
                fn_800FE8D8(e, e->kind90, 6, 0, 0);
            }
            break;
        }
        break;
    case 6:
        e->position.x = table[idx][1].x;
        e->position.y = table[idx][1].y;
        e->position.z = table[idx][1].z;
        break;
    case 7:
        switch (e->state92) {
        case 0:
            fn_80129E1C(e, 0, 0);
            e->state92++;
        case 1:
            e->position.y -= speeds[idx] * GAME->value52478;
            done = 0;
            if (idx == 0 && e->position.y <= table[idx][0].y) {
                done = 1;
            }
            if (idx == 1 && e->position.y >= table[idx][0].y) {
                done = 1;
            }
            if (done) {
                e->position.x = table[idx][0].x;
                e->position.y = table[idx][0].y;
                e->position.z = table[idx][0].z;
                fn_800FE8D8(e, e->kind90, 8, 0, 0);
                child = e->child1060;
                if (child != NULL) {
                    child->position.z = 1200.0f;
                    fn_80129E1C(e, 1, 0);
                }
            }
            break;
        }
        break;
    case 8:
        e->position.x = table[idx][0].x;
        e->position.y = table[idx][0].y;
        e->position.z = table[idx][0].z;
        break;
    case 9:
        fn_800DDA94(e, lbl_8021B638, 1);
        fn_800DDAF0(e, lbl_8021B638, 1);
        e->flags178 |= 0x4000;
        scale = 2.0f;
        if (GAME->stageC8C == 3 && GAME->areaC8D == 0 && (GAME->flagsAB0 & 0x0C000000)) {
            scale = 10.0f;
        }
        if (GAME->stageC8C == 3 && GAME->areaC8D == 3 && (GAME->flagsAB0 & 0x01800000)) {
            scale = 10.0f;
        }
        ratio = (2700.0f - fabsf(player->transform.position.z - e->position.z)) / 2700.0f;
        if (e->handle79A != -1) {
            GAME->records1CF0[e->handle79A].value0 = scale * ratio;
        }
        switch (e->state92) {
        case 0:
            obj = fn_800C503C(0x125, 0, e->value84, 0);
            if (obj != NULL) {
                e->objectFE0 = obj;
                obj->flagsD0 |= 0x4000;
                obj->position.z = 800.0f;
                obj->valueD4 = -1;
                obj->position90.z = 5.0f;
                obj->vector74.z = -1.5707964f;
                obj->flagsD0 |= 0x01000000;
                fn_800EA618(&obj->unk258, e, 0);
            }
            fn_80129E1C(e, 2, 0);
            e->handle79A = fn_80005378(2, -1, ratio * 10.0f);
            e->timerA4 = 0.0f;
            e->state92++;
            break;
        case 1:
            e->color276 = e->color275 = 255.0f - e->timerA4 * 191.0f / 30.0f;
            e->flags8C |= 0x10;
            e->timerA4 += GAME->value52478;
            if (e->timerA4 > 30.0f) {
                e->timerA4 = 0.0f;
                if (fabs(player->transform.position.z - e->position.z) < 2000.0) {
                    fn_80005378(2, 10, ratio * 40.0f);
                }
                e->state92++;
            }
            break;
        case 2:
            fn_8012A688(&e->soundB34, 3, e, 5, 0);
            fn_8012A7CC(&e->soundB34, &e->vector19C, 0x100, fn_80126AC0(e->group795, 3));
            fn_8012A688(&e->soundB38, 4, e, 5, 0);
            fn_8012A7CC(&e->soundB38, &e->vector19C, 0x100, fn_80126AC0(e->group795, 4));
            fn_800DDA94(e, lbl_8021B280, 0x11);
            fn_800DDAF0(e, lbl_8021B280, 0x11);
            e->flags8C |= 0x10;
            e->color274 = 0xFF;
            e->color275 = 0x40;
            e->color276 = 0x40;
            e->color277 = 0xFF;
            e->position.z -= GAME->value52478 * 10.0f;
            if (e->position.z <= 0.0f || e->position.z <= player->transform.position.z - 2700.0f) {
                e->position.x = table[idx][4].x;
                e->position.y = table[idx][4].y;
                e->position.z = table[idx][4].z;
                fn_800FE8D8(e, e->kind90, 0, 0, 0);
                fn_8008626C(e);
                return;
            }
            break;
        }
        break;
    }
    delta.x = e->position.x - old.x;
    delta.y = e->position.y - old.y;
    delta.z = e->position.z - old.z;
    fn_800E9730(e->id304, &delta, 0, 0);
}
