#include "game_entity.h"

/* Walks the 0x84 link `count` times and returns the final object */
void* fn_8019D610(void* object, int count) {
    while (count-- != 0) {
        object = *(void**)((u8*)object + 0x84);
    }
    return object;
}
