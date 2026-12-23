#include "game.h"

/* flags17C as an array of bits, numbered from the top bit of the first word. */
typedef struct {
    u32 words[2];
} EntityBits;
#define BITS17C(e) ((EntityBits *)&(e)->flags17C)

s32 fn_80005378(s32, s32, f32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);

/* state91 0 clears countA2. state91 1 moves the entity 10 units along x and makes an object with fn_800C513C every
   fifth frame; state91 2 makes one and sets bit 0x80000000 of flags7A8. Every call then clears the bit of flags17C
   that countA2 names, steps countA2 through 1, 2 and 3 and sets the new bit. */
void fn_8008E2EC(GameEntity *e) {
    GameWorldObject *object;

    switch (e->state91) {
    case 0:
        e->countA2 = 0;
        break;
    case 1:
        e->transform.position.x += 10.0f;
        if (lbl_803381B0->frameCount % 5 == 0) {
            object = fn_800C513C(0x126, 0, &e->transform.position);
            if (object != NULL) {
                fn_800C52FC(object, 0x8000, 0xFD, 6, 2, 1.0f, 1.0f, 0.0f, 0.0f);
            }
        }
        break;
    case 2:
        fn_80005378(2, 0x1E, 60.0f);
        object = fn_800C513C(0x126, 0, &e->transform.position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 4, 0, 1.0f, 10.0f, 0.0f, 0.0f);
        }
        e->flags7A8 |= 0x80000000;
        break;
    }

    BITS17C(e)->words[e->countA2 >> 5] &= ~(0x80000000 >> (e->countA2 & 31));
    e->countA2 = (e->countA2 + 1) & 3;
    if (e->countA2 == 0) {
        e->countA2++;
    }
    BITS17C(e)->words[e->countA2 >> 5] |= 0x80000000 >> (e->countA2 & 31);
    BITS17C(e)->words[0] |= 0x80000000;
}
