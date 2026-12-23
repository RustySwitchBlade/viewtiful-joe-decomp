#include "game.h"

/* A piece of the trail (what fn_800B0E1C returns) or the spark at its end (what
   fn_800C513C returns): the fields this file writes. */

typedef struct Piece {
    u8 pad0[0x40];
    GameVec3 pos40;
    u8 pad4C[0x7C - 0x4C];
    f32 angle7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    u8 pad9C[0xD0 - 0x9C];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    u8 value114;
    u8 pad115[0x228 - 0x115];
    f32 value228;
    u8 pad22C[0x238 - 0x22C];
    f32 value238;
    u8 pad23C[0x248 - 0x23C];
    u32 flags248;
    u8 side24C;
} Piece;

/* The object that lays the trail: it steps a head point towards an aim point 64 units
   at a time and drops a piece at each step. */
typedef struct Beam Beam;
struct Beam {
    u8 pad0[0x60];
    GameVec3 pos;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state;
    u8 pad93[0x95 - 0x93];
    u8 type;
    u8 pad96[0x9C - 0x96];
    s16 timer;
    s16 value9E;
    s16 count;
    u8 padA2[0xA4 - 0xA2];
    f32 time;
    f32 time2;
    u8 padAC[0x268 - 0xAC];
    GameVec3 prev;
    u8 pad274[0x794 - 0x274];
    s8 side;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    GameVec3 aim;
    GameVec3 head;
    GameVec3 start;
    u8 pad7D0[0x9B4 - 0x7D0];
    s16 flags9B4;
    u8 pad9B6[0x9D4 - 0x9B6];
    f32 limit9D4;
    u8 pad9D8[0xFAC - 0x9D8];
    s16 valueFAC;
    u8 padFAE[0xFE0 - 0xFAE];
    Piece *spark;
    u8 padFE4[0x1068 - 0xFE4];
    Beam *partner;
};

/* The start of what fn_800DD9A0 is given: an area index (`kind` here) and a center. */
typedef struct Marker { s32 kind; GameVec3 pos; } Marker;
extern Marker lbl_8021E564;

Beam *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8, u8);
int fn_80129E1C(Beam *, int, int);
void fn_800B0FD0(s32);
Piece *fn_800B0E1C(GameVec3 *, s32, f32);
f32 fn_8003307C(GameVec3 *, GameVec3 *);
f32 fn_8003320C(GameVec3 *, GameVec3 *);
f32 fn_80033188(GameVec3 *, GameVec3 *);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_8019D768(GameVec3 *, GameVec3 *); /* takes the first vector by value; see fn_800B1524 */
void fn_800E9D5C(GameVec3 *, GameVec3 *, GameVec3 *, f32);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
Piece *fn_800C513C(s32, s32, GameVec3 *);
void fn_800DD9A0(Beam *, void *);
void fn_8019C5C0(Beam *);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void PSMTXRotRad(GameMatrix, u8, f32);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
f32 sinf(f32);
f32 sqrtf(f32);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Creates a trail of type 12 at the given position, with the given aim and the time after
   which fn_800B1524 deletes it. */
void fn_800B1444(GameVec3 *pos, GameVec3 *aim, f32 limit)
{
    Beam *beam = fn_8009F3C4(-1, 0x92B007, 0xA9, 12, 0xFF, 0.0f, pos->x, pos->y, pos->z, 0x202, 0, 0xFF);

    if (beam != NULL) {
        beam->valueFAC = 1;
        beam->pos = *pos;
        beam->aim = *aim;
        beam->limit9D4 = limit;
        beam->time = 0.0f;
        beam->flags8C &= ~0x40000;
        beam->flags7A8 &= ~1;
    }
}

/* Updates a trail by its state: 0 sets it up by type, 1 and 5 lay one piece per call
   until the head is within 65 units of the aim, 3, 7 and 9 re-lay the whole trail from
   its start every call (moving the aim by type first) and keep a spark at its end,
   2 and 6 unlink it from its partner, 4 and 8 unlink and delete it.

   Matching aids, not claims about the original source: the ten scratch objects are
   function-scope because the original's frame has exactly these ten slots, shared
   between states; four of them hold the copies fn_8019D768 is given, made by hand here
   although it takes its first vector by value; one of two identical calls to
   fn_800B0E1C goes through a prototype that takes a double, which keeps the compiler
   from merging the two calls as the original did not. */
void fn_800B1524(Beam *self)
{
    static const GameVec3 forward = { 0.0f, 0.0f, 64.0f };
    f32 dt = *(f32 *)((u8 *)lbl_803381B0 + 0x52484);
    f32 speed;
    GameVec3 v0;
    GameMatrix m0;
    GameVec3 v1, v2, v3;
    GameMatrix m1;
    GameVec3 v4, v5, v6, v7;

    self->time += dt;
    self->time2 += dt;
    self->count++;
    if (self->type != 0xc) {
        if (lbl_803381B0->flagsA70 & 0x08000000) return;
        if ((s16)(self->count % 6)) fn_80129E1C(self, 0x33, 0);
        if ((s16)(self->count % 7)) fn_80129E1C(self, 0x34, 0);
    }
    switch (self->state) {
    case 0:
        switch (self->type) {
        default:
            fn_80129E1C(self, 0x36, 0);
            self->head = self->pos;
            self->start = self->pos;
            self->timer = 0;
            self->state = 3;
            break;
        case 1:
            self->head = self->pos;
            self->start = self->pos;
            self->timer = 0;
            self->state++;
            break;
        case 6:
            fn_80129E1C(self, 0x42, 0);
            self->head = self->pos;
            self->start = self->aim;
            self->timer = 0;
            self->state = 3;
            break;
        case 7:
            self->head = self->pos;
            self->start = self->pos;
            self->timer = 0;
            self->state = 5;
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            fn_80129E1C(self, 0x36, 0);
            self->head = self->pos;
            self->start = self->pos;
            self->timer = 0;
            self->value9E = 0;
            self->state = 7;
            break;
        case 12:
            self->head = self->pos;
            self->start = self->pos;
            self->timer = 0;
            self->value9E = 0;
            self->state = 9;
            break;
        }
    case 1:
        if (self->time > 1.0f) {
            Piece *piece;
            v0 = forward;
            PSMTXRotRad(m0, 'x', -fn_8003307C(&self->aim, &self->head));
            PSMTXMultVec(m0, &v0, &v0);
            self->prev = self->head;
            PSVECAdd(&self->head, &v0, &self->head);
            piece = fn_800B0E1C(&self->head, 0, 1.0f);
            if (piece == 0) return;
            fn_800067D0(self->side, 0x80000, &self->prev, 0, 0, &v1, 0, 0);
            fn_800067D0(self->side, 0x80000, &self->head, 0, 0, &v2, 0, 0);
            v3 = v1;
            fn_8019D768(&v3, &v1);
            v3 = v2;
            fn_8019D768(&v3, &v2);
            piece->angle7C = -fn_800E9254(&v1, &v2);
            piece->flags248 |= 0x40000;
            piece->side24C = self->side;
            if (fn_8003320C(&self->aim, &self->head) < 65.0f) {
                piece->value10C = 0x01040100;
                self->time = 0.0f;
                self->state++;
            }
        }
        break;
    case 2:
    case 6:
        fn_800B0FD0(0);
        self->partner->flags9B4 &= ~4;
        self->partner->partner = 0;
        self->flags7A8 |= 0x80000000;
        break;
    case 3:
        if (!(self->partner->flags9B4 & 4)) {
            self->state++;
            break;
        }
        self->head = self->start;
        switch (self->type) {
        case 2:
            break;
        case 3: {
            f32 d = fn_80033188(&self->aim, &self->partner->pos);
            if (ABS(d) < 10.0f) {
                self->type = 2;
                self->state++;
                return;
            }
            self->aim.z += dt * (d > 0.0f ? 5.0f : -5.0f);
            break;
        }
        case 4: {
            f32 d = fn_80033188(&self->aim, &self->partner->pos);
            f32 limit = *(f32 *)((u8 *)lbl_803381B0 + 0xc9c) * 0.5f - 200.0f;
            if (ABS(d) > limit) {
                self->type = 2;
                self->state++;
                return;
            }
            self->aim.z += dt * (d < 0.0f ? 9.0f : -9.0f);
            break;
        }
        case 5:
            if (self->aim.y > self->partner->pos.y + 200.0f) {
                self->type = 2;
                self->state++;
                return;
            }
            self->aim.y += dt * 10.0f;
            break;
        case 6:
            self->head = self->partner->pos;
            PSVECSubtract(&self->head, &self->start, &v1);
            PSVECAdd(&self->aim, &v1, &self->aim);
            self->aim.y = -20.0f;
            self->start = self->aim;
            if (self->time2 < 60.0f) self->aim.z += dt * 2.0f;
            else if (self->time2 < 180.0f) self->aim.z -= dt * 2.0f;
            else if (self->time2 < 240.0f) self->aim.z += dt * 2.0f;
            else self->time2 = 0.0f;
            break;
        }
        lbl_8021E564.pos.y = 0.0f;
        lbl_8021E564.pos.z = 0.0f;
        speed = 1.0f;
        if (self->type == 2) fn_800B0FD0(1);
        for (;;) {
            Piece *piece;
            f32 dist, angle;
            v1 = forward;
            dist = fn_8003320C(&self->aim, &self->head);
            PSMTXRotRad(m1, 'x', -fn_8003307C(&self->aim, &self->head));
            PSMTXMultVec(m1, &v1, &v1);
            self->prev = self->head;
            PSVECAdd(&self->head, &v1, &self->head);
            if (dist < 65.0f) {
                if (self->type == 6) return;
                if (self->timer == 0) {
                    piece = fn_800C513C(0x82b7, 0, &self->head);
                    if (piece != 0) {
                        piece->flagsD0 |= 0xa000;
                        piece->value238 = 10.0f;
                        piece->flags248 |= 0x40000;
                        piece->side24C = self->side;
                        piece->value98 = 0.4f;
                        self->timer = 3;
                        self->spark = piece;
                    } else {
                        self->spark = piece;
                    }
                } else {
                    if (self->spark != 0) self->spark->pos40 = self->head;
                    self->timer--;
                }
                return;
            }
            fn_800067D0(self->side, 0x80000, &self->prev, 0, 0, &v2, 0, 0);
            fn_800067D0(self->side, 0x80000, &self->head, 0, 0, &v4, 0, 0);
            v5 = v2;
            fn_8019D768(&v5, &v2);
            v5 = v4;
            fn_8019D768(&v5, &v4);
            angle = fn_800E9254(&v2, &v4);
            piece = fn_800B0E1C(&self->head, 1, speed);
            if (piece != 0) {
                piece->angle7C = -angle;
                piece->flags248 |= 0x40000;
                piece->side24C = self->side;
                if (self->type != 2) {
                    piece->value228 = 2.0f;
                    piece->value114 = 2;
                }
            }
            speed = speed < 2.6f ? speed + 0.4f : 3.0f;
            fn_800067D0(self->side, 0x80000, &self->head, 0, 0, &lbl_8021E564.pos, 0, 0);
            fn_800DD9A0(self, &lbl_8021E564);
        }
    case 4:
    case 8:
        self->partner->flags9B4 &= ~4;
        self->partner->partner = 0;
        fn_800B0FD0(0);
        fn_8019C5C0(self);
        break;
    case 5:
        if (self->time > 1.0f) {
            Piece *piece;
            v2 = self->head;
            fn_800E9D5C(&self->head, &self->aim, &self->head, 64.0f);
            piece = fn_800B0E1C(&self->head, 0, 1.0f);
            if (piece == 0) return;
            v7 = v2;
            fn_8019D768(&v7, &v4);
            v7 = self->head;
            fn_8019D768(&v7, &v6);
            piece->angle7C = -fn_800E9254(&v4, &v6);
            piece->side24C = self->side;
            if (sqrtf(fn_800E90A4(&self->aim, &self->head)) < 65.0f) {
                piece->value10C = 0x01040100;
                self->time = 0.0f;
                self->state++;
            }
        }
        break;
    case 7:
        if (!(self->partner->flags9B4 & 4)) {
            self->state++;
            break;
        }
    case 9:
        if (self->type == 0xc) {
            if (self->time > self->limit9D4) {
                fn_8019C5C0(self);
                break;
            }
        }
        self->head = self->start;
        switch (self->type) {
        case 8:
        default:
            fn_800067D0(0, 0x80000, &self->prev, 0, 0, &self->aim, 0, 0);
            self->prev.y = sinf(self->time2 * 0.06981317f) * 600.0f + 300.0f;
            self->prev.z += dt * 18.0f;
            break;
        case 9:
            fn_800067D0(0, 0x80000, &self->prev, 0, 0, &self->aim, 0, 0);
            self->prev.y = sinf(self->time2 * 0.06981317f) * 600.0f + 300.0f;
            self->prev.z -= dt * 18.0f;
            break;
        case 10:
            fn_800067D0(0, 0x80000, &self->prev, 0, 0, &self->aim, 0, 0);
            if (*(s8 *)((u8 *)lbl_803381B0 + 0xf1) <= 1) self->prev.z += dt * 17.0f;
            else self->prev.z += dt * 34.0f;
            break;
        case 11:
            fn_800067D0(0, 0x80000, &self->prev, 0, 0, &self->aim, 0, 0);
            if (*(s8 *)((u8 *)lbl_803381B0 + 0xf1) <= 1) self->prev.z -= dt * 17.0f;
            else self->prev.z -= dt * 34.0f;
            break;
        case 12:
            break;
        }
        speed = 1.0f;
        lbl_8021E564.pos.y = 0.0f;
        lbl_8021E564.pos.z = 0.0f;
        for (;;) {
            Piece *piece;
            f32 angle;
            v2 = self->head;
            fn_800E9D5C(&self->head, &self->aim, &self->head, 64.0f);
            if (sqrtf(fn_800E90A4(&self->aim, &self->head)) < 65.0f) {
                if (self->timer == 0) {
                    piece = fn_800C513C(0x82b7, 0, &self->head);
                    if (piece != 0) {
                        piece->flagsD0 |= 0xa000;
                        piece->value238 = 10.0f;
                        piece->side24C = self->side;
                        piece->value98 = 0.4f;
                        self->timer = 3;
                        self->spark = piece;
                    } else {
                        self->spark = piece;
                    }
                } else {
                    if (self->spark != 0) self->spark->pos40 = self->head;
                    self->timer--;
                }
                return;
            }
            v6 = v2;
            fn_8019D768(&v6, &v4);
            v6 = self->head;
            fn_8019D768(&v6, &v5);
            angle = fn_800E9254(&v4, &v5);
            if (self->type == 0xc) piece = fn_800B0E1C(&self->head, 1, speed);
            else piece = ((Piece *(*)(GameVec3 *, s32, double))fn_800B0E1C)(&self->head, 1, speed);
            if (piece != 0) {
                piece->angle7C = -angle;
                piece->side24C = self->side;
                piece->value114 = 2;
                piece->value228 = 2.0f;
            }
            speed = speed < 2.6f ? speed + 0.4f : 3.0f;
            if (self->type != 0xc) {
                lbl_8021E564.pos = self->head;
                fn_800DD9A0(self, &lbl_8021E564);
            }
        }
    }
}
