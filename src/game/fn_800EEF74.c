#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern void (*lbl_8022562C[])(void *);
extern void (*lbl_8022563C[])(void *);

void fn_800EEF74(void *entity)
{
    switch (AT(u8, entity, 0x94)) {
    case 0x2D:
        lbl_8022563C[AT(u8, entity, 0x90)](entity);
        break;
    case 0x2E:
        lbl_8022563C[AT(u8, entity, 0x90)](entity);
        break;
    case 0x36:
        lbl_8022563C[AT(u8, entity, 0x90)](entity);
        break;
    case 0x37:
        lbl_8022563C[AT(u8, entity, 0x90)](entity);
        break;
    case 0x9C:
    case 0x9D:
        lbl_8022563C[AT(u8, entity, 0x90)](entity);
        break;
    case 0x9E:
    case 0x9F:
    case 0xA0:
    case 0xA1:
        lbl_8022563C[AT(u8, entity, 0x90)](entity);
        break;
    default:
        lbl_8022562C[AT(u8, entity, 0x90)](entity);
        break;
    }
}
