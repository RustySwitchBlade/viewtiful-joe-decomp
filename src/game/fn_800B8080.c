#include "game.h"
#include "game_entity.h"
#include "game_math.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800DEAA8(void *, void *, void *, void *, void *, void *, int);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);

void fn_800B8080(GameEntity *e)
{
    GameVec3 out;
    GameVec3 a;
    GameVec3 b;
    GameVec3 c;
    GameWorldObject *n;

    if (e->flags174 & 0x20) {
        n = fn_800C513C(0x12A, 1, &e->vector19C);
        if (n) {
            n->flagsD0 |= 0x2000;
            n->value9C = 0.1f;
        }
    } else if (AT(f32, e, 0x64) >= e->limit2E0) {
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
        fn_800DEAA8(&e->vector19C, &AT(GameVec3, e, 0x1C0), &a, &b, &c, &out, 1);
        n = fn_800C513C(0x12A, 1, &out);
        if (n) {
            n->flagsD0 |= 0x2000;
            n->value9C = 0.1f;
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
        fn_800DEAA8(&e->vector19C, &AT(GameVec3, e, 0x1C0), &a, &b, &c, &out, 1);
        n = fn_800C513C(0x12A, 1, &out);
        if (n) {
            n->flagsD0 |= 0x2000;
            n->value9C = 0.1f;
        }
    }
    e->flags8C &= ~0x1000;
    e->flags7A8 |= 0x80000000;
}
