#include "game.h"
#include "game_entity.h"

/* The 0x2C-byte record fn_800F4758 and fn_8009F350 spawn from. */
typedef struct SpawnDef {
    s32 value0;
    s32 type4;
    s32 value8;
    s32 valueC;
    f32 value10;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 pad29[3];
} SpawnDef;

typedef struct SpawnDefs {
    SpawnDef items[4];
} SpawnDefs;

/* The object fn_8006DE00 sets up and the ones it spawns; only the fields used here. */
typedef struct LinkedObject {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 state90;
    u8 pad91[0x9C - 0x91];
    s16 index9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 vector19C;
    u8 pad1A8[0x250 - 0x1A8];
    u8 link250[0x2E8 - 0x250];
    f32 value2E8;
    u8 pad2EC[0x304 - 0x2EC];
    u32 *flags304;
    u8 pad308[0x7AC - 0x308];
    GameVec3 vector7AC;
    u8 pad7B8[0x808 - 0x7B8];
    struct LinkedObject *owner808;
    u8 pad80C[0x831 - 0x80C];
    u8 value831;
    u8 pad832[0x1060 - 0x832];
    struct LinkedObject *links1060[6]; /* links1060[5] is at 0x1074 */
} LinkedObject;

/* What fn_8019D610 returns; only the field used here. */
typedef struct Joint {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} Joint;

typedef struct ListItem {
    u32 flags0;
    u8 pad4[0x28 - 0x4];
    u8 link28[0x60 - 0x28];
} ListItem;

/* The game fields used here. */
typedef struct GameView {
    u8 pad0[0xF4];
    u32 flagsF4;
    u8 padF8[0xA78 - 0xF8];
    u32 flagsA78;
    u8 padA7C[0x1DDC - 0xA7C];
    ListItem *items1DDC;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

extern u8 lbl_80219448[];

LinkedObject *fn_8009F350(SpawnDef *def);
LinkedObject *fn_800F4758(SpawnDef *def);
Joint *fn_8019D610(u32 id, s32 index);
void fn_800DD9A0(LinkedObject *entity, const void *table);
void fn_800EA618(void *link, LinkedObject *entity, s32 mode);

/* fn_8006DE00's initial values. fn_8006F758 loads the last one by its name, so all four are named to keep them in this
   order. */
const SpawnDefs lbl_801FC074 __attribute__((section(".rodata"))) = { {
    { -1, 0x47, 0x25, 0, GAME_PI, 0xFF, { 140.0f, 90.0f, 215.0f }, 0x202, 0xFF },
    { -1, 0x47, 0x25, 0, GAME_PI, 0xFF, { -140.0f, 90.0f, 215.0f }, 0x202, 0xFF },
    { -1, 0x47, 0x25, 0, GAME_PI, 0xFF, { 140.0f, 90.0f, -200.0f }, 0x202, 0xFF },
    { -1, 0x47, 0x25, 0, GAME_PI, 0xFF, { -140.0f, 90.0f, -200.0f }, 0x202, 0xFF },
} };
const SpawnDef lbl_801FC124 __attribute__((section(".rodata"))) = {
    -1, 0x40007, 0x2F, 0, 0.0f, 0xFF, { 0.0f, 0.0f, 0.0f }, 0x202, 0xFF
};
const SpawnDef lbl_801FC150 __attribute__((section(".rodata"))) = {
    -1, 0x40003, 0x26, 0, GAME_PI, 0xFF, { 0.0f, 100.0f, 0.0f }, 0x202, 0xFF
};
const GameVec3 lbl_801FC17C __attribute__((section(".rodata"))) = { 0.0f, 10.0f, 0.0f };

/* Moves the object to (0, 10, 0) and spawns an owner at its old position184. If that succeeds, links the two, spawns four
   objects at the positions of joints 1 to 4 (links1060[1] to [4]) and one more (links1060[5]), attaches list items 5 and
   12 to the owner when their bit 0 is set, and advances state90. */
void fn_8006DE00(LinkedObject *e)
{
    SpawnDefs defs = lbl_801FC074;
    SpawnDef ownerDef = lbl_801FC124;
    SpawnDef lastDef = lbl_801FC150;
    GameVec3 start = lbl_801FC17C;
    ListItem *item5 = &GAME->items1DDC[5];
    ListItem *item12 = &GAME->items1DDC[12];
    LinkedObject *owner;
    LinkedObject *child;
    s16 i;

    e->flags8C = (e->flags8C & ~0x700) | 0x40;
    e->value2E8 = 10000.0f;
    e->transform.rotation.y = 0.0f;
    ownerDef.position = e->position184;
    e->position184 = start;
    e->transform.position = e->position184;
    e->vector19C = e->transform.position;
    e->flags8C &= ~0x40000;
    owner = fn_800F4758(&ownerDef);
    if (owner == NULL) {
        return;
    }
    fn_800EA618(e->link250, owner, 0);
    e->links1060[0] = owner;
    owner->owner808 = e;
    for (i = 0; i < 4; i++) {
        defs.items[i].value28 = e->value831;
        defs.items[i].position = fn_8019D610(e->value84, i + 1)->positionA0;
        child = fn_8009F350(&defs.items[i]);
        if (child != NULL) {
            e->links1060[i + 1] = child;
            child->vector7AC = defs.items[i].position;
            child->links1060[0] = owner;
            child->links1060[1] = e;
            child->index9C = i + 1;
        }
    }
    lastDef.value28 = e->value831;
    child = fn_8009F350(&lastDef);
    if (child != NULL) {
        child->links1060[0] = e;
        *child->flags304 &= ~0x04000000;
        e->links1060[5] = child;
    }
    if (item5->flags0 & 1) {
        fn_800EA618(item5->link28, owner, 0);
    }
    if (item12->flags0 & 1) {
        fn_800EA618(item12->link28, owner, 0);
    }
    e->state90++;
    e->valueA4 = 8.0f;
    GAME->flagsA78 |= 0x00800000;
    if (!(GAME->flagsF4 & 0x10)) {
        fn_800DD9A0(e, lbl_80219448);
        e->flags8C |= 0x10000;
    }
}
