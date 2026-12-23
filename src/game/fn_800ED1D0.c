/* Sets up an entity for state94 0x1C or 0x23. Both cases make three objects with fn_800F4758 and two with
   fn_8009F350 from the records in a, b and c, call fn_800EA618 on each one's link at 0x250 and store
   the objects at 0x80C..0x81C. Several values depend on whether the entity's id95 bit is set in the
   work area's flags at 0x144. */
#include "game.h"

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

typedef struct Pair {
    f32 a, b;
} Pair;

typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 state94;
    u8 id95;
    u8 pad96[0xA2 - 0x96];
    s16 valueA2;
    u8 padA4[0x17C - 0xA4];
    u32 flags17C;
    u8 pad180[0x250 - 0x180];
    u8 link250[0x790 - 0x250];
    u32 flags790;
    u8 pad794[0x7AC - 0x794];
    GameVec3 value7AC;
    u8 pad7B8[0x80C - 0x7B8];
    struct Actor *object80C;
    struct Actor *object810;
    struct Actor *object814;
    struct Actor *object818;
    struct Actor *object81C;
    u8 pad820[0x1060 - 0x820];
    struct Actor *owner1060;
} Actor;

typedef struct ListItem {
    s32 value0;
    GameVec3 position;
    u8 pad10[0x28 - 0x10];
    u8 link28[0x60 - 0x28];
} ListItem;

typedef struct {
    u8 pad0[0x144];
    u32 flags144[8];
    u8 pad164[0x1DDC - 0x164];
    ListItem *items;
} WorkArea;

#define GAME ((WorkArea *)lbl_803381B0)
#define FLAG144(id) (GAME->flags144[(id) >> 5] & (0x80000000 >> ((id) & 0x1F)))

Actor *fn_800F4758(SpawnDef *);
Actor *fn_8009F350(SpawnDef *);
void fn_800EA618(void *, Actor *, s32);

void fn_800ED1D0(Actor *self)
{
    SpawnDef a[2] = {
        {-1, 0x47, 0x1B, self->id95, 0, 0xFF, {0.0f, 0.0f, 0.0f}, 0x01000202, 0xFF},
        {-1, 0x47, 0x24, self->id95, 0, 0xFF, {0.0f, 0.0f, 0.0f}, 0x01000202, 0xFF},
    };
    SpawnDef b[2] = {
        {-1, 0x47, 0x2C, self->id95, 0, 0xFF, {0.0f, 0.0f, 0.0f}, 0x01000202, 0xFF},
        {-1, 0x47, 0x5B, self->id95, 0, 0xFF, {0.0f, 0.0f, 0.0f}, 0x01000202, 0xFF},
    };
    SpawnDef c[2] = {
        {-1, 0x47, 0x30, self->id95, 0, 0xFF, {0.0f, 145.0f, 0.0f}, 0x4202, 0xFF},
        {-1, 0x47, 0x31, self->id95, 0, 0xFF, {0.0f, 145.0f, 0.0f}, 0x202, 0xFF},
    };
    GameVec3 pos = {0.0f, 300.0f, 0.0f};
    Pair p = {56.0f, 108.0f};
    Pair q = {-29.0f, -81.0f};
    Actor *obj;
    ListItem *item;
    s32 id;

    self->flags8C |= 0x40;
    self->value7AC = self->position;
    if (FLAG144(self->id95)) {
        self->flags17C &= 0x87B7FFFF;
    } else {
        self->flags17C &= 0xF85BFFFF;
    }
    switch (self->state94) {
    case 0x1C:
        self->position.x -= 11.0f;
        self->position.y -= 0.0f;
        self->position.z -= 4.0f;
        obj = fn_800F4758(&b[0]);
        if (obj != NULL) {
            fn_800EA618(obj->link250, self, 0);
            self->object80C = obj;
        }
        obj = fn_800F4758(&a[0]);
        if (obj != NULL) {
            fn_800EA618(obj->link250, self, 0);
            self->object810 = obj;
        }
        a[0].position.y = 1250.0f;
        obj = fn_800F4758(&a[0]);
        if (obj != NULL) {
            fn_800EA618(obj->link250, self, 0);
            self->object814 = obj;
        }
        id = self->id95;
        self->valueA2 = id;
        pos.z = -100.0f;
        item = &GAME->items[id];
        item->position = pos;
        fn_800EA618(item->link28, self, 0);
        if (FLAG144(self->id95)) {
            c[0].position.x = p.b;
        } else {
            c[0].position.x = p.a;
        }
        c[0].position.z = 340.0f;
        obj = fn_8009F350(&c[0]);
        if (obj != NULL) {
            obj->value7AC.x = p.a;
            fn_800EA618(obj->link250, self, 0);
            if (FLAG144(self->id95)) {
                obj->flags790 &= ~0x4000;
            }
            obj->owner1060 = self;
            self->object818 = obj;
        }
        if (FLAG144(self->id95)) {
            c[1].position.x = q.b;
        } else {
            c[1].position.x = q.a;
        }
        c[1].position.z = 340.0f;
        obj = fn_8009F350(&c[1]);
        if (obj != NULL) {
            obj->value7AC.x = q.a;
            fn_800EA618(obj->link250, self, 0);
            self->object81C = obj;
        }
        break;
    case 0x23:
        self->position.x = 0.0f;
        self->position.y = 0.0f;
        self->position.z = 0.0f;
        obj = fn_800F4758(&b[1]);
        if (obj != NULL) {
            fn_800EA618(obj->link250, self, 0);
            self->object80C = obj;
        }
        obj = fn_800F4758(&a[1]);
        if (obj != NULL) {
            fn_800EA618(obj->link250, self, 0);
            self->object810 = obj;
        }
        a[1].position.y = 1250.0f;
        obj = fn_800F4758(&a[1]);
        if (obj != NULL) {
            fn_800EA618(obj->link250, self, 0);
            self->object814 = obj;
        }
        id = self->id95;
        self->valueA2 = id;
        pos.z = 100.0f;
        item = &GAME->items[id];
        item->position = pos;
        fn_800EA618(item->link28, self, 0);
        if (FLAG144(self->id95)) {
            c[0].position.x = p.b;
        } else {
            c[0].position.x = p.a;
        }
        c[0].position.z = -340.0f;
        obj = fn_8009F350(&c[0]);
        if (obj != NULL) {
            obj->value7AC.x = p.a;
            fn_800EA618(obj->link250, self, 0);
            if (FLAG144(self->id95)) {
                obj->flags790 &= ~0x4000;
            }
            obj->owner1060 = self;
            self->object818 = obj;
        }
        if (FLAG144(self->id95)) {
            c[1].position.x = q.b;
        } else {
            c[1].position.x = q.a;
        }
        c[1].position.z = -340.0f;
        obj = fn_8009F350(&c[1]);
        if (obj != NULL) {
            obj->value7AC.x = q.a;
            fn_800EA618(obj->link250, self, 0);
            self->object81C = obj;
        }
        break;
    }
    self->kind90 = 1;
    if (FLAG144(self->id95)) {
        self->state92 = 2;
    }
}
