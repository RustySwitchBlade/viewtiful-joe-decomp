#include "game.h"
#include "game_entity.h"

/* The part of the work area that holds one bit per item and area, and the numbers of the loaded stage and
   area. */
typedef struct Pickups {
    u8 pad0[0x9D8];
    u32 taken[8][4];
    u8 padA58[0xC8C - 0xA58];
    u8 stageC8C;
    s8 areaC8D;
} Pickups;

typedef struct ItemWork {
    u8 pad0[8];
    s32 kind;
    s16 id;
    u8 padE[2];
    u32 flags10;
} ItemWork;

typedef struct Item {
    u8 pad0[0x5C];
    f32 value5C;
    u8 pad60[0x70 - 0x60];
    f32 value70;
    u8 pad74[0xCA - 0x74];
    u8 mode;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    ItemWork work;
    GameVec3 start;
    u8 pad134[0x248 - 0x134];
    u32 flags248;
    u8 value24C;
    u8 pad24D[0x258 - 0x24D];
    u32 link258;
} Item;

void fn_8000783C(GameVec3 *position, void *);
Item *fn_800C513C(s32 type, s32, GameVec3 *position);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);

/* Creates item number `id` of the loaded area at (x, y, z), unless its bit in `taken` is set. */
Item *fn_800E2BD4(f32 x, f32 y, f32 z, s16 id, s32 value24C, s32 kind, s32 mode)
{
    GameVec3 position;
    s32 types[3] = { 0xDB, 0x54, 0x55 };
    Pickups *game = (Pickups *)lbl_803381B0;
    s32 area = game->areaC8D;
    Item *item;

    if (game->stageC8C == 3 && game->areaC8D == 3) {
        area = 0;
    }
    if (game->stageC8C == 2 && game->areaC8D == 0) {
        mode = 1;
    }
    if (game->taken[area][id >> 5] & (0x80000000 >> (id & 31))) {
        return NULL;
    }
    position.x = x;
    position.y = y;
    position.z = z;
    fn_8000783C(&position, NULL);
    item = fn_800C513C(types[kind], 0x25, &position);
    if (item != NULL) {
        ItemWork *work;

        item->mode = mode;
        item->flagsD0 |= 0x2000;
        fn_800EA618(&item->link258, NULL, -3);
        item->value24C = value24C;
        item->flags248 |= 0x40000;
        work = &item->work;
        work->id = id;
        work->kind = kind;
        item->start = position;
        if (item->mode == 2) {
            item->value5C = 30.0f;
            item->value70 = -1.8f;
            work->flags10 |= 0x40000000;
        }
    }
    return item;
}
