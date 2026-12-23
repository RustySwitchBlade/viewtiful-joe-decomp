#include "game.h"
void* fn_80125A48(void);
int fn_8012426C(void) {
    u8* p = fn_80125A48();
    return p ? *(s16*)p : -1;
}
