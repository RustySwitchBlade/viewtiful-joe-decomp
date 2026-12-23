#include "game.h"

void fn_800E0794(int index, f32 a, f32 b, f32 c, f32 d, f32 e);

void fn_800E06F8(void) {
    fn_800E0794(-1, -45.0f, 97.0f, 117.99999f, 400.0f, 0.0f);
}

void fn_800E0744(int index) {
    GameRecord2C* record = &lbl_803381B0->records18[index];

    record->value4 = -45.0f;
    record->value8 = 97.0f;
    record->valueC = 117.99999f;
    record->value10 = 400.0f;
    record->value18 = 0.0f;
}
