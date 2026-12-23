#include "game.h"
#include "game_entity.h"

GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
s32 fn_80129D10(s32, s32);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);

/* If state1041 is 1: takes the object out of each slot of links8B4, or creates one where the slot is
   empty, and sets its vector58 to a vector of length 20 whose angle about x is the entity's
   rotation.y less an eighth of a turn per slot. Then clears the same three fields as
   fn_800B3608. */
void fn_800B33B8(GameEntity *self)
{
    GameVec3 v;
    GameMatrix m;
    GameWorldObject *object;
    u32 i;

    if (self->state1041 == 1) {
        for (i = 0; i < 32; i++) {
            if (self->links8B4[i] != NULL) {
                object = (GameWorldObject *)self->links8B4[i];
                object->valueD4 = 1;
                object->valueA4 = 2;
                object->valueB4 = 255.0f;
                self->links8B4[i] = NULL;
            } else {
                object = fn_800C503C(0x34F, 4, self->value84, 0);
                if (object == NULL) {
                    continue;
                }
                object->value120 = 1;
            }
            v.x = self->transform.rotation.y - (i & 7) * 0.7853982f;
            v.y = 0.0f;
            v.z = 0.0f;
            while (v.x >= GAME_PI) {
                v.x -= GAME_TAU;
            }
            while (v.x <= -GAME_PI) {
                v.x += GAME_TAU;
            }
            fn_800F89C4(m, v);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 20.0f;
            PSMTXMultVec(m, &v, &object->vector58);
            object->value68 = -(object->vector58.y / 20.0f);
            object->value6C = -(object->vector58.z / 20.0f);
            object->position90.z *= 0.8f;
            object->value9C = 0.02f;
        }
        fn_80129D10(0, 0x40);
        self->value1050 = 0;
        self->state830 = 0;
        self->state1041 = 0;
    }
}
