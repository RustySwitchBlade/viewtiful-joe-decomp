#include "game.h"
#include "game_entity.h"

typedef struct HitSource {
    u8 pad0[0x28];
    GameEntity* owner;
    u8 pad2C[0x38 - 0x2C];
    u32 flags38;
} HitSource;

typedef struct HitInfo {
    HitSource* hits[16];
    HitSource* sources[16];
    u8 pad80[0x100 - 0x80];
    s16 hitCount;
    s16 damageCount;
} HitInfo;

void fn_8019D610(u32 id, int a);
void fn_800A270C(GameEntity* entity, int amount);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_801A8D30(GameEntity* entity, f32 value);
void fn_80027DAC(GameEntity* entity);
void fn_800A3118(GameEntity* entity);
int fn_800A214C(GameEntity* entity, int value);
void fn_800280D0(GameEntity* entity);
extern void (*lbl_80214F98[])(GameEntity* entity);
int fn_80027DD4(GameEntity* entity);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
void fn_800FE8C0(GameEntity* entity, int a, int b);

extern u8 lbl_80215170[];
extern u8 lbl_802151A8[];
extern u8 lbl_802151E0[];

/* Picks the entity's next kind and state from the hit lists at entity + 0x5E8 */
void fn_80023AC4(GameEntity* entity) {
    HitInfo* hit = (HitInfo*)((u8*)entity + 0x5E8);
    f32 step = lbl_803381B0->value52484;
    u32 i;
    HitSource* src;

    fn_8019D610(entity->value84, 1);
    if (hit->damageCount == 0) {
        if (hit->hitCount != 0) {
            for (i = 0; i < hit->hitCount; i++) {
                src = hit->hits[i];
                if (src->flags38 & 0x800000) {
                    fn_800FE8C0(entity, 1, 5);
                    return;
                }
            }
            for (i = 0; i < hit->hitCount; i++) {
                GameEntity* owner = hit->sources[i]->owner;

                if (owner != NULL && owner->state94 == 0x76 && owner->state97 == 3) {
                    fn_800FE8C0(entity, 1, 2);
                    entity->flag7D0 |= 1;
                    return;
                }
            }
        }
        if (entity->value7CC > 0.0f) {
            if ((entity->value7CC -= step) <= 0.0f) {
                fn_800FE8C0(entity, 1, 8);
            }
        }
        if ((entity->flags7A8 & 0x200) && entity->kind90 != 2) {
            if (entity->kind90 == 1) {
                entity->state91 = 9;
            } else {
                fn_800FE8C0(entity, 1, 9);
            }
        }
    } else {
        if (entity->flag7D0 & 1) {
            fn_800A270C(entity, 100);
        } else if (entity->flags174 & 0x80) {
            fn_800A270C(entity, 10);
        } else {
            fn_800A270C(entity, 20);
        }
        for (i = 0; i < hit->hitCount; i++) {
            src = hit->hits[i];
            if (src->flags38 & 0x800000) {
                fn_800FE8C0(entity, 1, 5);
                return;
            }
        }
        if (entity->flag7D0 & 1) {
            fn_800FE8C0(entity, 2, 7);
        } else if (entity->timer7DC > 0.0f) {
            fn_800FE8C0(entity, 1, 6);
        }
        entity->flags7A8 &= ~0x10;
        entity->value7D1++;
        entity->value7D7++;
        if (entity->valueFAC <= 0) {
            fn_800FE8C0(entity, 6, 0);
        }
    }
}

/* Initialization with health scaled by the difficulty setting at Game+0xF1 */
void fn_80023D60(GameEntity* entity) {
    entity->value2E8 = 300.0f;
    if (entity->state94 == 0xB4) {
        entity->valueFAC = 7000;
        entity->maxFAE = 7000;
    } else {
        entity->valueFAC = 5000;
        entity->maxFAE = 5000;
    }
    if (lbl_803381B0->resetArea[0x11] == 2) {
        entity->valueFAC += entity->valueFAC / 2;
    }
    if (lbl_803381B0->resetArea[0x11] == 3) {
        entity->valueFAC = (u16)entity->valueFAC * 2;
    }
    entity->maxFAE = entity->valueFAC;
    entity->value2CA = 2;
    entity->value1266 = 100;
    entity->value1267 = 0;
    fn_800DD9A0(entity, lbl_80215170);
    fn_800DD9A0(entity, lbl_802151A8);
    fn_800DD9A0(entity, lbl_802151E0);
    entity->flags17C &= ~0x60000;
    fn_800E348C(entity, 0, 0, 1, 0);
    fn_801A8D30(entity, 2.5f);
    fn_80027DAC(entity);
    entity->flags7A8 |= 1;
    fn_800A3118(entity);
}

void fn_80023E98(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    if (fn_800A214C(entity, 5) <= 0) {
        fn_800280D0(entity);
    }
    if (entity->flags174 & 0x80) {
        if ((entity->timerAC += step) >= 60.0f) {
            entity->valueFAC += 5;
            entity->timerAC = 0.0f;
        }
        if (entity->valueFAC > (s16)entity->maxFAE) {
            entity->valueFAC = entity->maxFAE;
        }
    }
    if ((entity->flags7A8 & 0x200) && (entity->flags174 & 0x80)) {
        fn_800280D0(entity);
    }
    lbl_80214F98[entity->state91](entity);
}

extern s16 lbl_802153D8[];

/* Turns toward the player, or toward a fixed point when they stand in different areas */
void fn_80023F88(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    int playerArea;
    int area;

    switch (entity->state92) {
    case 0:
        if (entity->flags174 & 0x80) {
            fn_800E348C(entity, 1, 0, 1, 4);
        } else {
            fn_800E348C(entity, 0, 0, 1, 4);
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 0, 0);
        } else {
            fn_80129E1C(entity, 1, 0);
        }
        playerArea = fn_80027DD4(player);
        area = fn_80027DD4(entity);
        if (area == playerArea) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else if (area != 3) {
            entity->value7AC = player->transform.position.x;
            entity->angle7B0 = player->transform.position.y;
            entity->value7B4 = player->transform.position.z;
        } else if (playerArea == 0) {
            entity->value7AC = 0.0f;
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = 1900.0f;
        } else if (playerArea == 2) {
            entity->value7AC = 0.0f;
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = 3000.0f;
        } else {
            entity->value7AC = 0.0f;
            entity->angle7B0 = lbl_802153D8[2];
            entity->value7B4 = lbl_802153D8[3];
        }
        entity->valueA4 = 60.0f;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->value7EC = step * 0.45f;
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3*)&entity->value7AC,
                                                    entity->transform.rotation.y, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->valueA4 -= step) < 0.0f) {
            fn_800FE8C0(entity, 1, 1);
            if (entity->flag7D5 != 0 && (s32)lbl_803381B0->flagsA90 >= 0) {
                fn_800FE8C0(entity, 1, 0xA);
            }
        }
        break;
    }
}
