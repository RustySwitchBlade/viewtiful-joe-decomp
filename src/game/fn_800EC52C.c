#include "game.h"

GameWorldObject *fn_800A1FE0(GameEntity *entity, GameVec3 *position);
s32 fn_800A1DF8(GameEntity *entity, GameWorldObject *object, s32 a);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
s32 fn_80129D10(s32 a, s32 b);
void fn_8019BF80(s32 a);
void fn_8019C7CC(GameEntity *entity);

/* The bit array at 0xAA8 of Game. */
typedef struct GameBits {
    u8 pad0[0xAA8];
    u32 bitsAA8[4];
} GameBits;
#define BITS ((GameBits *)lbl_803381B0)

/* The entity's word 0x7E4 holds an object here. */
typedef struct ObjectEntity {
    u8 pad0[0x7E4];
    GameWorldObject *object7E4;
} ObjectEntity;
#define OBJECT7E4(e) (((ObjectEntity *)(e))->object7E4)

/* state92 0: creates an object (state91 0) and either waits for it in state92 1 or ends. Ending clears the entity's
   bit countA0 in the game's bit array at 0xAA8 and calls fn_8019C7CC. */
void fn_800EC52C(GameEntity *e) {
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->flags8C &= ~0x9000;
        e->flags8C &= ~4;
        if (e->state91 == 0) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                OBJECT7E4(e) = fn_800A1FE0(e, NULL);
                if (OBJECT7E4(e) == NULL) {
                    BITS->bitsAA8[e->countA0 >> 5] &= ~(0x80000000 >> (e->countA0 & 31));
                    fn_8019C7CC(e);
                } else {
                    e->state92++;
                }
                fn_80129D10(0, 0xB3);
                break;
            }
            object = fn_800C513C(0x126, 1, &e->vector19C);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->value9C = 0.1f;
            }
            e->flags8C &= ~0x9000;
            fn_80129D10(0, 0x70);
            fn_8019BF80(10);
            BITS->bitsAA8[e->countA0 >> 5] &= ~(0x80000000 >> (e->countA0 & 31));
            fn_8019C7CC(e);
        } else {
            BITS->bitsAA8[e->countA0 >> 5] &= ~(0x80000000 >> (e->countA0 & 31));
            fn_8019C7CC(e);
        }
        break;
    case 1:
        if (fn_800A1DF8(e, OBJECT7E4(e), 1)) {
            OBJECT7E4(e) = NULL;
            BITS->bitsAA8[e->countA0 >> 5] &= ~(0x80000000 >> (e->countA0 & 31));
            fn_8019C7CC(e);
        }
        break;
    }
}
