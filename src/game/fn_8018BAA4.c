#include "game.h"

int fn_800E348C(GameEntity *entity, int, int, int, int);
int fn_8004D6D4(GameEntity *entity, u32, int, int, int);

/* Called by the first step of fn_8018BD1C: calls fn_800E348C or fn_8004D6D4 with a number chosen
   by state94 and by the entity's spot number (byte 0x105E). value9E is set to 1 for state94 0xB and
   0xD, and to 0 for every other value. */
void fn_8018BAA4(GameEntity *entity)
{
    switch (entity->state94) {
    case 0:
    case 8:
    case 9:
    case 10:
    case 0xF:
    case 0x4C:
    case 0x81:
    case 0xC2:
    case 0xC3:
        switch (*((u8 *)entity + 0x105E)) {
        case 0:
        case 1:
        case 0xB:
        case 0xC:
            fn_800E348C(entity, 0x16, 0, 1, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_800E348C(entity, 3, 0, 0, 0);
            break;
        }
        entity->value9E = 0;
        break;
    case 6:
    case 0xC:
        switch (*((u8 *)entity + 0x105E)) {
        case 0:
        case 1:
        case 0xB:
        case 0xC:
            fn_8004D6D4(entity, 4, 0, 0, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_8004D6D4(entity, 4, 0, 0, 0);
            break;
        }
        entity->value9E = 0;
        break;
    case 0xB:
        switch (*((u8 *)entity + 0x105E)) {
        case 0:
        case 1:
        case 0xB:
        case 0xC:
            fn_800E348C(entity, 3, 0, 0, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_800E348C(entity, 3, 0, 0, 0);
            break;
        }
        entity->value9E = 1;
        break;
    case 0xD:
        switch (*((u8 *)entity + 0x105E)) {
        case 0:
        case 1:
        case 0xB:
        case 0xC:
            fn_800E348C(entity, 2, 0, 0, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 9:
            fn_800E348C(entity, 2, 0, 0, 0);
            break;
        }
        entity->value9E = 1;
        break;
    default:
        entity->value9E = 0;
        break;
    }
}
