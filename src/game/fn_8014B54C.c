#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8018A744(void *, s32);
void fn_8014B8EC(void *);
void fn_8019CF9C(void *);

void fn_8014B54C(u8 *entity)
{
    u8 *left = AT(u8 *, entity, 0xE0);
    u8 *right = AT(u8 *, entity, 0xE4);
    switch (entity[0x91]) {
    case 0:
        *AT(u32 *, left, 0x304) |= 0x04000000;
        *AT(u32 *, right, 0x304) |= 0x04000000;
        fn_8018A744(entity, 1);
        entity[0x91]++;
        break;
    case 1:
        fn_8014B8EC(left);
        fn_8014B8EC(AT(u8 *, entity, 0xE4));
        if ((AT(u32, lbl_803381B0, 0xA90) & 0x30000000) == 0x30000000) entity[0x91]++;
        break;
    case 2:
        fn_8019CF9C(entity);
        break;
    }
}
