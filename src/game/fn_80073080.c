#include "game.h"
#include "game_entity.h"

s32 fn_800DEAA8(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
int fn_80129E1C(GameEntity *, int, int);
u32 fn_8019D630(void);

/* The second point of the line through vector19C; game_entity.h does not name it. */
typedef struct {
    u8 pad0[0x1C0];
    GameVec3 vector1C0;
} SegmentEnd;

/* Spawns an object of type 0x12A: at vector19C when flags174 has 0x20, or where the line through vector19C and
   vector1C0 meets the horizontal plane at limit2E0 (when the entity has reached it, which also puts it there) or at
   referenceY (when that is above -32000). Then calls fn_80129E1C with 2 or 3 at random. */
void fn_80073080(GameEntity *e) {
    GameVec3 out;
    GameVec3 a;
    GameVec3 b;
    GameVec3 c;
    GameWorldObject *n;

    if (e->flags174 & 0x20) {
        n = fn_800C513C(0x12A, 1, &e->vector19C);
        if (n != NULL) {
            n->flagsD0 |= 0x2000;
            n->value9C = 0.1f;
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(e, 2, 0);
        } else {
            fn_80129E1C(e, 3, 0);
        }
    } else if (e->transform.position.y >= e->limit2E0) {
        e->value260 = e->limit2E0;
        e->transform.position.y = e->limit2E0;
        a.x = 0.0f;
        a.y = e->limit2E0;
        a.z = 0.0f;
        b.x = 1.0f;
        b.y = e->limit2E0;
        b.z = 0.0f;
        c.x = 0.0f;
        c.y = e->limit2E0;
        c.z = 1.0f;
        /* As in the original, out stays unset if the line is parallel to the plane or its two points coincide. */
        fn_800DEAA8(&e->vector19C, &((SegmentEnd *)e)->vector1C0, &a, &b, &c, &out, 1);
        n = fn_800C513C(0x12A, 1, &out);
        if (n != NULL) {
            n->flagsD0 |= 0x2000;
            n->value9C = 0.1f;
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(e, 2, 0);
        } else {
            fn_80129E1C(e, 3, 0);
        }
    } else if (e->referenceY > -32000.0f) {
        a.x = 0.0f;
        a.y = e->referenceY;
        a.z = 0.0f;
        b.x = 1.0f;
        b.y = e->referenceY;
        b.z = 0.0f;
        c.x = 0.0f;
        c.y = e->referenceY;
        c.z = 1.0f;
        /* As above, out can stay unset here. */
        fn_800DEAA8(&e->vector19C, &((SegmentEnd *)e)->vector1C0, &a, &b, &c, &out, 1);
        n = fn_800C513C(0x12A, 1, &out);
        if (n != NULL) {
            n->flagsD0 |= 0x2000;
            n->value9C = 0.1f;
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(e, 2, 0);
        } else {
            fn_80129E1C(e, 3, 0);
        }
    }
    e->flags8C &= ~0x1000;
    e->flags7A8 |= 0x80000000;
}
