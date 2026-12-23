/* Two checks on a row of the item table lbl_802D93B8, by the row's type: one against the work area's
 * counts and flags, one against valueF8. Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    u8 pad0[0xCC];
    u8 selection;
} Obj;

typedef struct {
    u8 type, value1;
    u16 value2, id, value6, value8, valueA, valueC, valueE;
} Item;

typedef struct {
    u8 pad0[0xE4];
    s16 valueE4, valueE6;
    u8 padE8[6];
    u8 levelEE, levelEF, modeF0, padF1;
    s16 valueF2;
    u32 flagsF4;
    s32 valueF8;
    s16 valueFC, valueFE;
} Work;

typedef struct {
    u8 pad0[0x28E8];
    s32 value28E8;
} Player;

extern Work *lbl_803381B0;
extern Player lbl_802C6280;
extern Item lbl_802D93B8[];
extern const u8 lbl_80204F88[], lbl_80204F94[];

#define W lbl_803381B0

/* Returns 1 if the count that belongs to the row's type is at its limit (type 6: always; type 11: if flag 0x4000
 * is set), 2 if the type's flag is already set (type 14: if modeF0 is above 1), 3 if a flag it needs is clear,
 * otherwise 0. */
s32 fn_8011F920(Obj *self, s32 row) {
    switch ((u32)lbl_802D93B8[row].type) {
    case 0:
        if (W->valueE6 <= W->valueE4) return 1;
        break;
    case 1:
        if (W->valueFE >= 99) return 1;
        break;
    case 2:
        if (W->valueFC >= 99) return 1;
        break;
    case 3:
        if (W->flagsF4 & 0x10) return 2;
        break;
    case 4:
        if (W->flagsF4 & 0x200) return 2;
        break;
    case 5:
        if (W->flagsF4 & 0x80) return 2;
        break;
    case 6:
        return 1;
    case 7:
        if (!(W->flagsF4 & 4)) return 3;
        if (W->flagsF4 & 0x400) return 2;
        break;
    case 8:
        if (!(W->flagsF4 & 4)) return 3;
        if (W->flagsF4 & 0x800) return 2;
        break;
    case 9:
        if (W->flagsF4 & 0x1000) return 2;
        break;
    case 10:
        if (W->valueE6 >= 15) return 1;
        break;
    case 11:
        if (W->flagsF4 & 0x4000) return 1;
        break;
    case 12:
        if (W->valueF2 >= 99) return 1;
        break;
    case 13:
        if (!(W->flagsF4 & 1)) return 3;
        break;
    case 14:
        if (!(W->flagsF4 & 1)) return 3;
        if (W->modeF0 > 1) return 2;
        break;
    }
    return 0;
}

/* If valueF8 is at least the cost of the selected row, stores the cost in value28E8, which fn_8011F584 takes
 * off valueF8, and returns 1; otherwise returns 0. Type 6 has no cost and returns 2. */
s32 fn_8011FADC(Obj *self) {
    Player *player = &lbl_802C6280;
    u32 cost;

    switch ((u32)lbl_802D93B8[self->selection].type) {
    case 0:
        if (W->valueF8 >= 1000) {
            player->value28E8 = 1000;
            return 1;
        }
        break;
    case 1:
        if (W->valueF8 >= 1500) {
            player->value28E8 = 1500;
            return 1;
        }
        break;
    case 2:
        if (W->valueF8 >= 2000) {
            player->value28E8 = 2000;
            return 1;
        }
        break;
    case 3:
        if (W->valueF8 >= 5000) {
            player->value28E8 = 5000;
            return 1;
        }
        break;
    case 4:
        if (W->valueF8 >= 5000) {
            player->value28E8 = 5000;
            return 1;
        }
        break;
    case 5:
        if (W->valueF8 >= 8000) {
            player->value28E8 = 8000;
            return 1;
        }
        break;
    case 6:
        return 2;
    case 7:
        if (W->valueF8 >= 20000) {
            player->value28E8 = 20000;
            return 1;
        }
        break;
    case 8:
        if (W->valueF8 >= 30000) {
            player->value28E8 = 30000;
            return 1;
        }
        break;
    case 9:
        if (W->valueF8 >= 30000) {
            player->value28E8 = 30000;
            return 1;
        }
        break;
    case 10:
        cost = lbl_80204F88[W->levelEE] * 1000;
        if (W->valueF8 >= cost) {
            player->value28E8 = cost;
            return 1;
        }
        break;
    case 11:
        if (W->valueF8 >= 10000) {
            player->value28E8 = 10000;
            return 1;
        }
        break;
    case 12:
        cost = lbl_80204F94[W->levelEF] * 100;
        if (W->valueF8 >= cost) {
            player->value28E8 = cost;
            return 1;
        }
        break;
    case 13:
        if (W->valueF8 >= 10000) {
            player->value28E8 = 10000;
            return 1;
        }
        break;
    case 14:
        if (W->valueF8 >= 30000) {
            player->value28E8 = 30000;
            return 1;
        }
        break;
    }
    return 0;
}
