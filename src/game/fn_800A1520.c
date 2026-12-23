#include "game.h"

extern GameEntity* lbl_802C60A4[0x38];
extern GameEntity* lbl_802C6184[];
void fn_8019D768(GameVec3 position, GameVec3* out);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);

/* fn_800A1240 without its limits on the y and z distance: fills lbl_802C60A4 with the listed entities other than self
   that have all of flags8C & 7 set and 0x10000000 clear, are put by fn_8019D768 within (-20, -30) to (532, 478) and are
   not in lbl_802C6184 yet; sorts them by their distance from self in the y-z plane and returns their number less one. */
s16 fn_800A1520(GameEntity* self) {
    GameVec3 screen;
    GameVec3 a;
    GameVec3 b;
    GameEntity* entity;
    s16 count;
    s16 i;
    s16 j;

    for (i = 0; i < 0x38; i++) lbl_802C60A4[i] = NULL;
    count = 0;
    for (entity = lbl_803381B0->entityListC78; entity != NULL; entity = entity->next784) {
        if ((entity->flags8C & 7) == 7 && self != entity && !(entity->flags8C & 0x10000000)) {
            fn_8019D768(entity->vector19C, &screen);
            if (!(screen.x > 532.0f || screen.x < -20.0f || screen.y > 478.0f || screen.y < -30.0f)) {
                for (i = 0; lbl_802C6184[i] != NULL; i++) {
                    if (lbl_802C6184[i] == entity) goto next;
                }
                a = self->transform.position;
                a.x = 0.0f;
                b = entity->transform.position;
                b.x = 0.0f;
                entity->value1038 = fn_800E90A4(&a, &b);
                lbl_802C60A4[count] = entity;
                count++;
            }
        }
    next:;
    }
    count--;
    for (i = count; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (lbl_802C60A4[j]->value1038 > lbl_802C60A4[j + 1]->value1038) {
                GameEntity* swap = lbl_802C60A4[j];
                lbl_802C60A4[j] = lbl_802C60A4[j + 1];
                lbl_802C60A4[j + 1] = swap;
            }
        }
    }
    return count;
}
