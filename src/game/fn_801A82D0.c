#include "game.h"

typedef f32 (*Matrix)[4];

/* Partial layouts: the entities fn_800EA708 lists, and the entries of two arrays in the game state. */
typedef struct Entity {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x254 - 0x90];
    Matrix matrix254;
    u8 pad258[0x33C - 0x258];
    f32 radius33C;
    u8 pad340[0x790 - 0x340];
    u32 flags790;
} Entity;

typedef struct EntryC {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x254 - 0x90];
    Matrix matrix254;
    u8 pad258[0x33C - 0x258];
    f32 radius33C;
    u8 pad340[0x7C8 - 0x340];
} EntryC;

typedef struct Entry10 {
    u8 pad0[0x40];
    GameVec3 position40;
    u8 pad4C[0x8C - 0x4C];
    Matrix matrix8C;
    GameVec3 vector90;
    u8 pad9C[0xD0 - 0x9C];
    u32 flagsD0;
    u8 padD4[0xEC - 0xD4];
    f32 valueEC;
    f32 valueF0;
    u8 padF4[0x25C - 0xF4];
    Matrix matrix25C;
    u8 pad260[0x388 - 0x260];
} Entry10;

typedef struct GameArrays {
    u8 pad0[0xC];
    EntryC *entriesC;
    Entry10 *entries10;
    u8 pad14[0x40 - 0x14];
    u32 countC;
    u32 count10;
    u8 pad48[0xB4 - 0x48];
    u32 frameCount;
    u8 padB8[0x4C2E0 - 0xB8];
    u32 active10[1]; /* one bit for each of entries10 */
} GameArrays;

#define GAME ((GameArrays *)lbl_803381B0)

void PSMTXMultVec(Matrix m, GameVec3 *in, GameVec3 *out);
f32 sqrtf(f32);
s32 fn_801A8614(GameVec3 *point);
s32 fn_800058E8(GameVec3 *point, f32 radius);
s32 fn_801A47E4(GameVec3 *point, f32 radius);
s32 fn_800EAC14(GameVec3 *position, f32 distance);

/* Tests a point of each entity and each entry of two arrays against up to four checks and keeps the
 * result in a flag. Even and odd indices take turns, one half per frame. */
void fn_801A82D0(void)
{
    Entity *entities[256];
    GameVec3 point;
    s32 i;
    s32 count;
    s32 parity = GAME->frameCount & 1;
    u32 *active = GAME->active10;

    count = fn_800EA708((GameEntity **)entities, 1, 0);
    for (i = 0; i < count; i++) {
        if ((i & 1) != parity) {
            Entity *entity = entities[i];

            PSMTXMultVec(entity->matrix254, &entity->position60, &point);
            entity->flags8C &= ~0x80;
            if (!(entity->flags8C & 0x40)) {
                if (fn_801A8614(&point)) {
                    entity->flags8C |= 0x80;
                } else if (fn_800058E8(&point, entity->radius33C)) {
                    entity->flags8C |= 0x80;
                } else if (fn_801A47E4(&point, entity->radius33C)) {
                    entity->flags8C |= 0x80;
                } else if ((entity->flags790 & 0x1000400) && fn_800EAC14(&point, 1200.0f)) {
                    entity->flags8C |= 0x80;
                }
            }
        }
    }
    for (i = 0; i < GAME->countC; i++) {
        if ((i & 1) != parity) {
            EntryC *entry = &GAME->entriesC[i];

            if (entry->flags8C & 1) {
                PSMTXMultVec(entry->matrix254, &entry->position60, &point);
                entry->flags8C &= ~0x80;
                if (!(entry->flags8C & 0x40)) {
                    if (fn_801A8614(&point)) {
                        entry->flags8C |= 0x80;
                    } else if (fn_800058E8(&point, entry->radius33C)) {
                        entry->flags8C |= 0x80;
                    } else if (fn_801A47E4(&point, entry->radius33C)) {
                        entry->flags8C |= 0x80;
                    }
                }
            }
        }
    }
    for (i = 0; i < GAME->count10; i++) {
        if ((i & 1) != parity && ((active[i >> 5] >> (i & 31)) & 1)) {
            Entry10 *entry = &GAME->entries10[i];
            f32 x, y, radius;

            point = entry->position40;
            if (entry->flagsD0 & 0x10) {
                PSMTXMultVec(entry->matrix8C, &entry->position40, &point);
            }
            if (entry->flagsD0 & 0x40) {
                PSMTXMultVec(entry->matrix25C, &entry->position40, &point);
            }
            x = entry->valueEC * entry->vector90.x * entry->vector90.z;
            y = entry->valueF0 * entry->vector90.y * entry->vector90.z;
            radius = sqrtf(x * x + y * y);
            entry->flagsD0 &= ~0x200000;
            if (!(entry->flagsD0 & 0x100000)) {
                entry->flagsD0 |= 0x200000;
                if (!fn_801A8614(&point) && !fn_800058E8(&point, radius)
                    && !fn_801A47E4(&point, radius) && !fn_800EAC14(&point, 1200.0f)) {
                    entry->flagsD0 &= ~0x200000;
                }
            }
        }
    }
}
