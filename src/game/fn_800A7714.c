#include "game.h"
#include "game_entity.h"

/* position offsets of the spawned objects; this function reads the first three */
const struct {
    f32 y;
    f32 z;
} lbl_801FF058[8] = {
    { 95.0f, 0.0f }, { 55.0f, -30.0f }, { 35.0f, 30.0f }, { 15.0f, 0.0f },
    { 70.0f, -30.0f }, { 70.0f, 30.0f }, { 40.0f, 0.0f }, { 10.0f, 0.0f },
};

void fn_800A1198(GameEntity *);
void fn_800A402C(GameEntity *);
int fn_80129E1C(GameEntity *, int, int);
u32 fn_8019D630(void);
f32 fn_8019D704(void);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);

/* Lowers link1070's count and lets go of objectFE0, then creates objects 0x2C3..0x2C5 at
   the entity's position; their vector58 depends on where lbl_802C6280 is relative to it. */
void fn_800A7714(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *obj;
    u32 side;
    u32 i;

    fn_80129E1C(e, 3, 0);
    e->mode9B4 &= ~4;
    if (e->mode9B4 & 1) {
        e->mode9B4 &= ~1;
        e->link1070->count9BC--;
    }
    if (e->objectFE0 != NULL) {
        e->objectFE0->valueC4 = 0.2f;
        e->objectFE0 = NULL;
    }
    side = 1;
    if (e->transform.position.z - 26.0f <= player->transform.position.z &&
        player->transform.position.z <= e->transform.position.z + 26.0f) {
        if (player->transform.position.y >= e->transform.position.y) {
            side = 0;
        }
    } else {
        side = 3;
        if (player->transform.position.z >= e->transform.position.z) {
            side = 2;
        }
    }
    for (i = 0; i <= 2; i++) {
        obj = fn_800C513C(i + 0x2C3, 2, &e->transform.position);
        if (obj != NULL) {
            obj->flags248 |= 0x40000;
            obj->group24C = e->group794;
            obj->valueC4 = 0.97f;
            obj->value70 = -1.3f;
            obj->position90.z = 1.5f;
            switch (side) {
            case 0:
                obj->vector58.y = -10.0f - (f32)(i * (fn_8019D630() & 3));
                obj->vector58.z = fn_8019D704() * (f32)i;
                break;
            case 1:
                obj->vector58.y = (f32)(i * (fn_8019D630() & 3)) + 15.0f;
                obj->vector58.z = fn_8019D704() * (f32)i;
                break;
            case 2:
                obj->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                obj->vector58.z = -3.0f - (f32)(i * (fn_8019D630() & 3));
                break;
            case 3:
                obj->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                obj->vector58.z = (f32)(i * (fn_8019D630() & 3)) + 3.0f;
                break;
            }
            obj->vector58.z *= 1.5f;
            obj->position.y += lbl_801FF058[i].y;
            obj->position.z += lbl_801FF058[i].z;
            obj->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
        }
    }
    fn_800A1198(e);
    fn_800A402C(e);
}
