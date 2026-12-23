#include "game.h"
#include "game_entity.h"

typedef struct DirectionEntry {
    u32 animation;
    f32 y;
    f32 z;
    f32 angle;
} DirectionEntry;

int fn_800A42C4(GameEntity *entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity *entity, int sound, int b);
int fn_800E36CC(GameEntity *entity);
f32 fn_8003307C(GameVec3 *, GameVec3 *);
s32 fn_800B0438(f32 angle);
GameEntity *fn_800B5A04(GameEntity *entity, u8 kind);
void fn_800332C4(const GameVec3 *base, const GameVec3 *direction, GameVec3 *out, f32 scale);
void fn_8018DD1C(GameEntity *entity);
void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE8C0(GameEntity *entity, int a, int b);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
extern const u8 lbl_8021E59C[];
extern const u8 lbl_8021E67C[];

/* State handler: 0 and 1 set a point at 0x7AC and pick the one of eight directions towards it (0 instead of
   repeating the one kept in index9C, or 1 if that was 0), 2 moves that way until valueA4 passes 42, 3 (reached
   while mode9BA is not 0) starts another animation and 4 goes back to 1 once valueA4 passes 60. */
void fn_800AFF0C(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    DirectionEntry directions[8] = {
        { 0x80000005, 1.0f, -0.0f, 0.0f },
        { 0x80000006, 0.70710677f, 0.70710677f, 0.0f },
        { 0x80000007, -0.0f, 1.0f, 0.0f },
        { 0x80000008, -0.70710677f, 0.70710677f, 0.0f },
        { 0x80000009, -1.0f, -0.0f, 0.0f },
        { 0x80000008, -0.70710677f, -0.70710677f, 3.1415927f },
        { 0x80000007, -0.0f, -1.0f, 3.1415927f },
        { 0x80000006, 0.70710677f, -0.70710677f, 3.1415927f },
    };
    s32 sector;

    if (e->state91 == 4) {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->flags7A8 &= ~0x10;
        } else {
            e->flags7A8 |= 0x10;
        }
    } else {
        e->state830 = 0xFF;
        e->flags7A8 |= 0x10;
    }
    e->valueA4 += step;
    switch (e->state92) {
    case 0:
        *(GameVec3 *)&e->value7AC = lbl_802C6280.transform.position;
        e->state92++;
    case 1:
        if (e->state91 == 4) {
            if (e->transform.position.y > 150.0f) {
                *(GameVec3 *)&e->value7AC = lbl_802C6280.transform.position;
            } else {
                *(GameVec3 *)&e->value7AC = e->transform.position;
                e->angle7B0 += 500.0f;
            }
        } else {
            *(GameVec3 *)&e->value7AC = e->transform.position;
            e->mode9BA = 0;
            e->angle7B0 += 500.0f;
        }
        e->state7E7 = 1;
        e->flags7A8 |= 0x20;
        sector = fn_800B0438(fn_8003307C((GameVec3 *)&e->value7AC, &e->transform.position));
        if ((e->index9C & 7) == sector) {
            sector = sector == 0;
            if (e->index9C & 0x10) {
                e->mode9BA = 0;
            }
            e->index9C |= 0x10;
        }
        e->index9C = (e->index9C & 0xF0) + sector;
        fn_800A42C4(e, directions[sector].animation, 0, 1, 0);
        fn_80129E1C(e, 0x16, 0);
        fn_80129E1C(e, 0x3C, 0);
        e->mode9B4 |= 2;
        fn_800B5A04(e, sector + 2);
        e->offset268.x = 0.0f;
        e->offset268.y = directions[sector].y * 20.0f;
        e->offset268.z = directions[sector].z * 20.0f;
        e->transform.rotation.y = directions[sector].angle;
        e->valueA4 = 0.0f;
        e->state92++;
    case 2:
        fn_800E36CC(e);
        if (e->flags174 & 0x10000) {
            fn_80129E1C(e, 0x3C, 0);
        }
        if (e->state91 == 4) {
            GameVec3 next;

            fn_800332C4(&e->transform.position, &e->offset268, &next, step);
            if (next.y > 100.0f) {
                e->transform.position = next;
            } else {
                e->valueA4 = 142.0f;
            }
        } else {
            fn_800332C4(&e->transform.position, &e->offset268, &e->transform.position, step);
        }
        if (e->valueA4 > 42.0f) {
            if (e->mode9BA == 0) {
                e->mode9B4 &= ~2;
                e->flags7A8 &= ~0x10;
                e->state830 = 0;
                if (e->state91 == 0x20) {
                    fn_8018DD1C(e);
                }
                fn_800FE8C0(e, 1, 0x1E);
            } else {
                e->mode9BA--;
                e->valueA4 = 0.0f;
                e->state92++;
            }
        } else if (e->state91 == 4) {
            fn_800DD9A0(e, lbl_8021E59C);
        } else {
            fn_800DD9A0(e, lbl_8021E67C);
        }
        break;
    case 3:
        fn_800A42C4(e, 0x80000000, 0, 0x80000001, 0);
        e->mode9B4 &= ~2;
        e->valueA4 = 0.0f;
        *(GameVec3 *)&e->value7AC = lbl_802C6280.transform.position;
        e->state92++;
    case 4:
        fn_800E36CC(e);
        if (e->valueA4 > 60.0f) {
            fn_800FE8D8(e, 1, 4, 1, 0);
        }
        break;
    }
}
