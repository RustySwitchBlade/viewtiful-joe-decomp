#include "game.h"

/* The entity fields used here; game_entity.h does not name all of them. */
typedef struct LinkOwner {
    u8 pad0[0x834];
    void *links834[32];
    void *links8B4[32];
    u8 pad934[0xFB8 - 0x934];
    void *objectsFB8[32];
} LinkOwner;

s32 fn_800C3358(void *, s32);
void fn_8019CAC0(void *);

/* Destroys (fn_8019CAC0) the objects the entity points to and clears the pointers. Entries 0-3 of objectsFB8 are
   first destroyed only if they are of type 0x58-0x5B, entries 6-9 only if of type 0x13A or 0x13B; then whatever
   is left in objectsFB8, links834 and links8B4 goes without a check. */
void fn_800A39E0(LinkOwner *entity)
{
    void *object;
    u32 i;

    if (entity->objectsFB8[0] != NULL) {
        if (fn_800C3358(entity->objectsFB8[0], 0x58)) {
            fn_8019CAC0(entity->objectsFB8[0]);
        }
        entity->objectsFB8[0] = NULL;
    }
    if (entity->objectsFB8[1] != NULL) {
        if (fn_800C3358(entity->objectsFB8[1], 0x59)) {
            fn_8019CAC0(entity->objectsFB8[1]);
        }
        entity->objectsFB8[1] = NULL;
    }
    if (entity->objectsFB8[2] != NULL) {
        if (fn_800C3358(entity->objectsFB8[2], 0x5A)) {
            fn_8019CAC0(entity->objectsFB8[2]);
        }
        entity->objectsFB8[2] = NULL;
    }
    if (entity->objectsFB8[3] != NULL) {
        if (fn_800C3358(entity->objectsFB8[3], 0x5B)) {
            fn_8019CAC0(entity->objectsFB8[3]);
        }
        entity->objectsFB8[3] = NULL;
    }
    for (i = 0; i < 4; i++) {
        object = entity->objectsFB8[i + 6];
        if (object != NULL) {
            if (fn_800C3358(object, 0x13A)) {
                fn_8019CAC0(entity->objectsFB8[i + 6]);
            }
            if (fn_800C3358(object, 0x13B)) {
                fn_8019CAC0(entity->objectsFB8[i + 6]);
            }
        }
        entity->objectsFB8[i + 6] = NULL;
    }
    for (i = 0; i < 32; i++) {
        if (entity->objectsFB8[i] != NULL) {
            fn_8019CAC0(entity->objectsFB8[i]);
            entity->objectsFB8[i] = NULL;
        }
        if (entity->links834[i] != NULL) {
            fn_8019CAC0(entity->links834[i]);
            entity->links834[i] = NULL;
        }
        if (entity->links8B4[i] != NULL) {
            fn_8019CAC0(entity->links8B4[i]);
            entity->links8B4[i] = NULL;
        }
    }
}
