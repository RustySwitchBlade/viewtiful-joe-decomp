#include "game.h"

typedef struct Entry { u8 pad0[0x64]; u16 flags; u16 id; } Entry;

typedef struct Tables {
    u8 pad0[0xA0];
    Entry *entries;
    u8 padA4[0x4D708 - 0xA4];
    u16 slots[0x500];
    u16 next;
} Tables;

#define T ((Tables *)lbl_803381B0)

void fn_800C35F4(void *, s32);
s32 fn_800C429C(s32 value, s32 index);

void fn_800C490C(void *object, s32 value, s32 index, s32 flag)
{
    Tables *t = T;
    u16 *slots = t->slots;
    u16 *slot = &slots[index];
    if (flag == 1) {
        *slot = t->next;
        t->next++;
    }
    T->entries[T->slots[index]].id = index;
    if (object != 0) fn_800C35F4(object, index);
    if (value != 0) fn_800C429C(value, index);
    T->entries[T->slots[index]].flags |= flag;
}
