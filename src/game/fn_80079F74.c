#include "game.h"
#include "game_entity.h"

/* The 0x38-byte table fn_800DD9A0 takes; fn_8003984C.c uses the same layout */
typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u32 value2C;
    u32 value30;
    u32 value34;
} HitTable;

extern HitTable lbl_8021A650;
extern HitTable lbl_8021A688;
extern HitTable lbl_8021A6C0;
extern HitTable lbl_8021A6F8;

s32 fn_800DD9A0(GameEntity *entity, const void *table);

/* Passes copies of the table selected by `kind` (2 to 5) to fn_800DD9A0, with one scale for the
   whole set and a different y or z offset for each copy. */
void fn_80079F74(GameEntity *entity, s32 kind)
{
    HitTable table;

    if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
        if (!(entity->value7CC < 4.6f)) {
            if (kind == 2) {
                table = lbl_8021A650;
                table.scale.x = 40.0f;
                table.scale.y = 40.0f;
                table.scale.z = 40.0f;
                table.offset.y = -20.0f;
                fn_800DD9A0(entity, &table);
                table.offset.y = 70.0f;
                fn_800DD9A0(entity, &table);
                table.offset.y = 160.0f;
                fn_800DD9A0(entity, &table);
            } else if (kind == 3) {
                table = lbl_8021A688;
                table.scale.x = 40.0f;
                table.scale.y = 40.0f;
                table.scale.z = 40.0f;
                table.offset.y = 20.0f;
                fn_800DD9A0(entity, &table);
                table.offset.y = -70.0f;
                fn_800DD9A0(entity, &table);
                table.offset.y = -160.0f;
                fn_800DD9A0(entity, &table);
            } else if (kind == 4) {
                table = lbl_8021A6C0;
                table.scale.x = 40.0f;
                table.scale.y = 40.0f;
                table.scale.z = 40.0f;
                table.offset.z = -20.0f;
                fn_800DD9A0(entity, &table);
                table.offset.z = 70.0f;
                fn_800DD9A0(entity, &table);
                table.offset.z = 160.0f;
                fn_800DD9A0(entity, &table);
            } else if (kind == 5) {
                table = lbl_8021A6F8;
                table.scale.x = 40.0f;
                table.scale.y = 40.0f;
                table.scale.z = 40.0f;
                table.offset.z = 20.0f;
                fn_800DD9A0(entity, &table);
                table.offset.z = -70.0f;
                fn_800DD9A0(entity, &table);
                table.offset.z = -160.0f;
                fn_800DD9A0(entity, &table);
            }
            return;
        }
    } else if (entity->valueA4 <= 300.0f && entity->value7CC < 2.7f) {
        return;
    }
    if (entity->value7CC < 2.7f) {
        return;
    }
    if (kind == 2) {
        table = lbl_8021A650;
        table.scale.x = 25.0f;
        table.scale.y = 25.0f;
        table.scale.z = 25.0f;
        table.offset.y = -20.0f;
        fn_800DD9A0(entity, &table);
        table.offset.y = 70.0f;
        fn_800DD9A0(entity, &table);
    } else if (kind == 3) {
        table = lbl_8021A688;
        table.scale.x = 25.0f;
        table.scale.y = 25.0f;
        table.scale.z = 25.0f;
        table.offset.y = 20.0f;
        fn_800DD9A0(entity, &table);
        table.offset.y = -70.0f;
        fn_800DD9A0(entity, &table);
    } else if (kind == 4) {
        table = lbl_8021A6C0;
        table.scale.x = 25.0f;
        table.scale.y = 25.0f;
        table.scale.z = 25.0f;
        table.offset.z = -20.0f;
        fn_800DD9A0(entity, &table);
        table.offset.z = 70.0f;
        fn_800DD9A0(entity, &table);
    } else if (kind == 5) {
        table = lbl_8021A6F8;
        table.scale.x = 25.0f;
        table.scale.y = 25.0f;
        table.scale.z = 25.0f;
        table.offset.z = 20.0f;
        fn_800DD9A0(entity, &table);
        table.offset.z = -70.0f;
        fn_800DD9A0(entity, &table);
    }
}
