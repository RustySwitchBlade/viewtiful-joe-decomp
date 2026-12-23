#include "game.h"
#include "game_entity.h"

/* The object fn_800C503C returns for type 0x12F. */
typedef struct Object12F {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x88 - 0x4C];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    u8 pad9C[0xB4 - 0x9C];
    f32 valueB4;
    u8 padB8[0xCA - 0xB8];
    u8 valueCA;
    u8 padCB[0xD4 - 0xCB];
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 flags10C;
} Object12F;

typedef struct Holder {
    u8 pad0[0x158];
    Object12F *object158;
    u8 pad15C[0x1C0 - 0x15C];
    s32 handle1C0;
    s32 handle1C4;
} Holder;

Object12F *fn_80192930(void);

GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_800C52FC(GameWorldObject *object, u32 flags, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w);
Object12F *fn_800C503C(s32 type, s32 a, u32 b, s32 c);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
s32 fn_800C5588(s32 type);
void fn_8012A710(s32 *out, s32 value, s32 arg2, s32 arg3, s32 flags);
void fn_8012A78C(s32 *handle);
f32 sqrtf(f32 x);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* Creates `count` objects of the listed types at `position` and gives each random vector58, value84 and value88;
   `mode` (0 or 1) selects value70. */
void fn_80192408(GameEntity *owner, s32 mode, GameVec3 *position, s32 *types, s32 count, f32 scale)
{
    s16 i;

    for (i = 0; i < count; i++) {
        GameVec3 v = *position;
        GameWorldObject *object = fn_800C513C(types[i], 0, &v);

        if (object != NULL) {
            fn_800C52FC(object, 0, 0xFE, 0x10, 0, 0.98f, scale * 1.5f, 0.0f, 60.0f);
            object->flags248 |= 0x40000;
            object->group24C = owner->group794;
            object->value88 = ((u8)(fn_8019D630() % 6) - 3) * 360.0f / 4096.0f;
            object->value84 = ((u8)(fn_8019D630() % 4) - 2) * 360.0f / 4096.0f;
            switch (mode) {
            case 0:
                object->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                object->vector58.z = fn_8019D704() * 10.0f;
                object->value70 = -1.0f;
                break;
            case 1:
                object->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                object->vector58.z = fn_8019D704() * 10.0f;
                object->value70 = -10.0f;
                break;
            }
        }
    }
}

void fn_80192638(void)
{
}

void fn_8019263C(void)
{
}

/* No function loads this constant; it lies between the pools of fn_80192408 and fn_80192640. */
const f32 lbl_8020D1F0 __attribute__((section(".rodata"))) = 0.0f;

/* Creates four objects of type 0x128 above `position`, one on each side along x and z. */
void fn_80192640(GameVec3 *position, f32 scale)
{
    GameVec3 v;
    GameWorldObject *object;
    f32 side = scale * 30.0f;
    f32 up = scale * 14.0f;

    v.x = position->x + side;
    v.y = position->y + up;
    v.z = position->z;
    object = fn_800C513C(0x128, 0, &v);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xF0, 0x10, 1, 0.94f, scale, 0.06f, 0.0f);
    }
    v.x = position->x - side;
    v.y = position->y + up;
    v.z = position->z;
    object = fn_800C513C(0x128, 0, &v);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xF0, 0x10, 1, 0.94f, scale, 0.06f, 0.0f);
    }
    v.x = position->x;
    v.y = position->y + up;
    v.z = position->z + side;
    object = fn_800C513C(0x128, 0, &v);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xF0, 0x10, 1, 0.94f, scale, 0.06f, 0.0f);
    }
    v.x = position->x;
    v.y = position->y + up;
    v.z = position->z - side;
    object = fn_800C513C(0x128, 0, &v);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xF0, 0x10, 1, 0.94f, scale, 0.06f, 0.0f);
    }
}

/* Creates the two type 0x12F objects once when `point` is within 300 of the player's position184 and the top bit
   of the Game word at 0xF4 is clear, and otherwise sets the Game flag 0x8000 while they exist. Forgets them when no object of that type is left. */
void fn_8019284C(Holder *holder, GameVec3 *point)
{
    GameEntity *player = &lbl_802C6280;

    if (sqrtf(fn_800E90A4(&player->position184, point)) < 300.0f && *(s32 *)((u8 *)lbl_803381B0 + 0xF4) >= 0) {
        if (holder->object158 == NULL) {
            holder->object158 = fn_80192930();
        }
        fn_8012A710(&holder->handle1C0, 0, 0x7D, 0, 0);
        fn_8012A710(&holder->handle1C4, 0, 0x7E, 0, 0);
    } else {
        if (holder->object158 != NULL) {
            lbl_803381B0->flagsA8C |= 0x8000;
        }
        fn_8012A78C(&holder->handle1C0);
        fn_8012A78C(&holder->handle1C4);
    }
    if (fn_800C5588(0x12F) == 0) {
        holder->object158 = NULL;
    }
}

/* Clears bit 0x8000 of the Game flags and creates two objects of type 0x12F for the player; returns the second. */
Object12F *fn_80192930(void)
{
    GameEntity *player = &lbl_802C6280;
    Object12F *object;

    lbl_803381B0->flagsA8C &= ~0x8000;
    object = fn_800C503C(0x12F, 0x30, player->value84, 6);
    if (object != NULL) {
        object->position.x = -19.0f;
        object->position.z = -4.0f;
        object->position.y = 3.0f;
        object->value88 = 0.01f;
        object->valueCA = 0;
        object->value98 = 0.5f;
        object->flags10C = 0x01040100;
        object->valueD4 = -1;
        object->valueB4 = 10.0f;
    }
    object = fn_800C503C(0x12F, 0x30, player->value84, 6);
    if (object != NULL) {
        object->position.x = -19.0f;
        object->position.z = -4.0f;
        object->position.y = 3.0f;
        object->value88 = -0.03f;
        object->valueCA = 1;
        object->value98 = 0.5f;
        object->flags10C = 0x01040100;
        object->valueD4 = -1;
        object->valueB4 = 10.0f;
    }
    return object;
}
