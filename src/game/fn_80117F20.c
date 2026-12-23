#include "types.h"

typedef struct {
    u8 pad0[0x18];
    const char *path;
    s32 index1C;
    s32 index20;
    u8 pad24[4];
    s32 index28;
} RecordSet;

typedef struct {
    u8 pad0[0x24];
    s32 value24;
} Object5AC;

typedef struct {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0x580 - 0x161];
    s32 address580;
    s32 address584;
    u8 pad588[0x5AC - 0x588];
    Object5AC *object5AC;
    u8 pad5B0[0xA50 - 0x5B0];
    s32 valueA50;
    s32 valueA54;
    s32 valueA58;
    s32 valueA5C;
    s32 valueA60;
    u8 padA64[0xC8C - 0xA64];
    s8 indexC8C;
    s8 indexC8D;
} Game;

extern Game *lbl_803381B0;
extern RecordSet *lbl_8023AEA4[][7];

char *strcpy(char *, const char *);
int sprintf(char *, const char *, ...);
s32 fn_8000AC3C(const char *path, s32 buffer, s32 flags);
s32 fn_8000ACA4(const char *path, s32 buffer, s32 address, s32 async);
s32 fn_8000ACF8(void);
s32 fn_8000AD08(void);
void fn_8011710C(void);
s32 fn_8011825C(s32 index);

/* Reads the data file of the current record set, one part to address580 and one to address584 in ARAM, moves both
 * addresses past what was read, and looks up the entries that the set names by index in the file. For some indices the
 * file name's character 7 is replaced by the digit value160. Then reads "core/st...mes.eff" after it. Returns early if
 * the set has no file. */
void fn_80117F20(void)
{
    char path[0x20];
    char name[0x20];
    RecordSet *set = lbl_8023AEA4[lbl_803381B0->indexC8C][lbl_803381B0->indexC8D];

    lbl_803381B0->valueA5C = lbl_803381B0->address580;
    lbl_803381B0->valueA60 = lbl_803381B0->address584;
    lbl_803381B0->valueA50 = 0;
    lbl_803381B0->valueA54 = 0;
    lbl_803381B0->valueA58 = 0;
    if (set != 0) {
        if (set->path == 0) return;
        if ((lbl_803381B0->indexC8C == 0 && lbl_803381B0->indexC8D == 0) ||
            (lbl_803381B0->indexC8C == 0 && lbl_803381B0->indexC8D == 4) ||
            (lbl_803381B0->indexC8C == 6 && lbl_803381B0->indexC8D == 0) ||
            (lbl_803381B0->indexC8C == 8 && lbl_803381B0->indexC8D == 0) ||
            (lbl_803381B0->indexC8C == 8 && lbl_803381B0->indexC8D == 1)) {
            strcpy(path, set->path);
            path[7] = lbl_803381B0->value160 + '0';
            fn_8000ACA4(path, lbl_803381B0->address580, lbl_803381B0->address584, 0);
        } else {
            fn_8000ACA4(set->path, lbl_803381B0->address580, lbl_803381B0->address584, 0);
        }
        lbl_803381B0->address580 += fn_8000ACF8();
        lbl_803381B0->address584 += fn_8000AD08();
        if (set->index1C != 0) lbl_803381B0->valueA50 = fn_8011825C(set->index1C);
        if (set->index20 != 0) lbl_803381B0->valueA54 = fn_8011825C(set->index20);
        if (set->index28 != 0) {
            lbl_803381B0->object5AC->value24 = fn_8011825C(set->index28);
            lbl_803381B0->valueA50 = fn_8011825C(set->index1C);
        }
    }
    if (lbl_803381B0->indexC8C == 6 && lbl_803381B0->indexC8D == 4) fn_8011710C();
    sprintf(name, "core/st%1d%1d%1dmes.eff", lbl_803381B0->value160, lbl_803381B0->indexC8C, lbl_803381B0->indexC8D);
    lbl_803381B0->valueA58 = lbl_803381B0->address580;
    lbl_803381B0->address580 += (fn_8000AC3C(name, lbl_803381B0->address580, 0) + 0x1F) & ~0x1F;
}
