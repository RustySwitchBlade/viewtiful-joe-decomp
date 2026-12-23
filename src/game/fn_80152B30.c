/* Stage controller: the boss intro cutscene with the flying camera object. */
#include "game.h"

/* The stage controller that runs this cutscene. */
typedef struct {
    u8 pad0[0x91];
    u8 state;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    f32 timerA8;
    u8 padAC[0x158 - 0xAC];
    GameWorldObject *handle158;
    u8 pad15C[0x1A0 - 0x15C];
    s16 count1A0;
} Ctl;

/* Entity fields game_entity.h does not name. */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 positionA0;
    u8 padAC[0x194 - 0xAC];
    f32 value194;
    u8 pad198[0x2C4 - 0x198];
    u32 flags2C4;
} EntityView;
#define VIEW(e) ((EntityView *)(e))

/* Words of Game that game.h does not name. */
typedef struct {
    GameEntity *actors0;
    u8 pad4[0x160 - 0x4];
    s8 value160;
    u8 pad161[0xA74 - 0x161];
    u32 flagsA74;
    u8 padA78[0x1AF4 - 0xA78];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x52478 - 0x1B00];
    f32 value52478;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

extern GameEntity lbl_802C6280;

GameEntity *fn_800F49B4(s32);
GameEntity *fn_8009F844(s32);
s32 fn_8018AC50(void *e, GameVec3 *a, GameVec3 *b);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_8009F65C(s32);
GameEntity *fn_800F4A14(s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80003FEC(void);
s32 fn_80005378(s32, s32, f32);
void fn_8010F5F8(GameEntity *);
void fn_800EA618(void *, GameEntity *, int);
GameEntity *fn_8019D610(u32 id, int a);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8010F614(GameEntity *, s32, s32, s32);
void fn_800F89C4(GameVec3 *dir, GameVec3 *rot);
void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
u8 *fn_800C5228(s32 a, int b, GameVec3 *p, int c);
void fn_8019CAC0(void *);
void fn_8019C7CC(void *);
void fn_800D75D4(s32);
void *memset();

#define STEP(obj, rot, move, delta, dir) \
    delta = (obj)->transform.rotation; \
    rot = delta; \
    fn_800F89C4(&dir, &rot); \
    PSMTXMultVec(&dir, &move, &delta); \
    (obj)->transform.position.x += delta.x; \
    (obj)->transform.position.y += delta.y; \
    (obj)->transform.position.z += delta.z

void fn_80152B30(Ctl *e) {
    GameVec3 move;
    GameVec3 delta;
    GameVec3 dir;
    GameVec3 unused1; /* two vectors the original declares and never uses */
    GameVec3 unused2;
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj = fn_800F49B4(8);
    GameWorldObject *spawned = NULL;
    GameEntity *boss = fn_8009F844(0xBE);
    f32 step = lbl_803381B0->value52484;
    GameEntity *anchor;

    memset(&move, 0, sizeof(GameVec3));
    memset(&delta, 0, sizeof(GameVec3));
    {
        GameVec3 a = {0.0f, -480.0f, 12800.0f};
        GameVec3 b = {310.0f, 216.0f, 0.0f};
        GameVec3 rot;

        if (fn_8018AC50(e, &a, NULL) != 0) {
            fn_800FE8C0(e, 2, 0);
            return;
        }
        switch (e->state) {
        case 0:
            if (boss != NULL) {
                fn_8012A478();
                if (fn_8012A4B0() != 0) {
                    fn_8012A368(0x14);
                    lbl_803381B0->flagsA8C |= 0x8000000;
                    lbl_803381B0->flagsA98 |= 0x80000000;
                    GAME_WORDS->value52478 = 0.5f;
                    fn_8009F65C(1);
                    VIEW(player)->value194 = 0.0f;
                    player->position184.y = 765.0f;
                    player->transform.position.y = 765.0f;
                    player->position184.z = 11400.0f;
                    player->flags8C &= ~4;
                    obj->flags8C &= ~4;
                    obj = fn_800F4A14(0x62, 0);
                    if (obj != NULL) {
                        obj->flags8C &= ~0x8000;
                    }
                    obj = fn_800F4A14(0x62, 1);
                    if (obj != NULL) {
                        obj->flags8C &= ~0x8000;
                    }
                    boss->flags8C |= 0x800000;
                    VIEW(boss)->value194 = 3.14159274f;
                    boss->position184.y = 1000.0f;
                    boss->transform.position.y = 1000.0f;
                    boss->value1B8 = 1000.0f;
                    boss->angle2EC = 3.14159274f;
                    boss->value260 = 1000.0f;
                    fn_800050EC(0, 0, 0);
                    fn_80004FF8(boss->transform.position.x + 20.0f, boss->transform.position.y + 10.0f, boss->transform.position.z - 200.0f, 0.18f, 3.98f, 720.0f);
                    fn_80003FEC();
                    fn_80003FEC();
                    e->state++;
                }
            }
            break;
        case 1:
            if (boss != NULL) {
                boss->valueA8 = 10.0f;
                GAME_WORDS->cameraTarget1AF4 = boss->transform.position;
                GAME_WORDS->cameraTarget1AF4.y += 10.0f;
                boss->referenceY = 660.0f;
            } else {
                fn_80005378(2, 0x32, 50.0f);
                e->timerA4 = 0.0f;
                e->state++;
            }
            break;
        case 2:
            e->timerA4 += step;
            if (e->timerA4 > 50.0f) {
                GAME_WORDS->value52478 = 1.0f;
                lbl_803381B0->flagsA8C &= ~0x8000000;
                lbl_803381B0->flagsA98 &= ~0x80000000;
                e->state++;
            }
            break;
        case 3:
            player->flags8C |= 4;
            obj->flags8C |= 4;
            fn_8010F5F8(player);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(127.0f, 894.0f, 9387.0f, 0.22f, 4.22f, 500.0f);
            fn_80003FEC();
            fn_80003FEC();
            e->timerA4 = 0.0f;
            e->state++;
            break;
        case 4:
            fn_800050EC(0, 0, 1);
            fn_80004FF8(127.0f, 894.0f, 9387.0f, -0.06f, 5.34f, 640.0f);
            e->state++;
            break;
        case 5:
            fn_80004FF8(127.0f, 894.0f, 9387.0f, -0.06f, 5.34f, 640.0f);
            lbl_803381B0->flagsA78 |= 0x8000000;
            lbl_803381B0->value1BFC = 2.5f;
            lbl_803381B0->value1C00 = 2.5f;
            e->timerA4 += 1.0f;
            if (e->timerA4 > 70.0f) {
                e->state++;
            }
            break;
        case 6:
            GAME_WORDS->flagsA74 &= ~0x20000000;
            fn_800EA618(&obj->unk250, NULL, 0);
            anchor = fn_8019D610(player->value84, 1);
            obj->transform.position = VIEW(anchor)->positionA0;
            fn_800F93A4(player, 0x30, 0, 1, 0);
            fn_8010F614(player, 0, 0, 0);
            if (GAME_WORDS->value160 == 0) {
                obj->flags17C &= ~0x40000000;
            } else if (GAME_WORDS->value160 == 6) {
                obj->flags17C &= ~0x20000000;
            } else if (GAME_WORDS->value160 == 7) {
                obj->flags17C &= ~0x8000000;
            } else if (GAME_WORDS->value160 == 8) {
                obj->flags17C &= ~0x10000000;
            }
            fn_80005378(2, 0x14, 30.0f);
            player->flags7A8 &= ~0x20;
            e->state++;
            break;
        case 7:
            player->position184.y += 30.0f;
            if (player->position184.y > 815.0f) {
                e->state++;
                player->value7EC = 36.0f;
                e->timerA4 = 0.0f;
                fn_800050EC(0, 0, 1);
                fn_80004FF8(74.0f, 974.0f, 9314.0f, -0.06f, 5.34f, 1000.0f);
            }
            break;
        case 8:
            if (player->value7EC < 0.0f) {
                fn_800F93A4(player, 7, 0, 0, 8);
                player->flags7A8 |= 0x20;
                e->state++;
            }
            player->value7EC += 1.2f;
            obj->transform.rotation.x -= 0.01f;
            if (obj->transform.rotation.x < -0.6f) {
                obj->transform.rotation.x = -0.6f;
            }
            obj->transform.rotation.y -= 0.01f;
            if (obj->transform.rotation.y < -0.6f) {
                obj->transform.rotation.y = -0.6f;
            }
            obj->transform.rotation.z += 0.01f;
            if (obj->transform.rotation.z > 0.6f) {
                obj->transform.rotation.z = 0.6f;
            }
            e->timerA4 += 0.1f;
            if (e->timerA4 > 4.0f) {
                e->timerA4 = 4.0f;
            }
            move.z = e->timerA4;
            STEP(obj, rot, move, delta, dir);
            e->count1A0 = 0;
            break;
        case 9:
            obj->transform.rotation.x -= 0.06f;
            if (obj->transform.rotation.x < -1.6f) {
                obj->transform.rotation.x = -1.6f;
            }
            obj->transform.rotation.y -= 0.03f;
            if (obj->transform.rotation.y < -0.83f) {
                obj->transform.rotation.y = -0.83f;
            }
            obj->transform.rotation.z += 0.04f;
            if (obj->transform.rotation.z > 0.9f) {
                obj->transform.rotation.z = 0.9f;
            }
            move.z = 40.0f;
            STEP(obj, rot, move, delta, dir);
            if (++e->count1A0 == 10) {
                fn_80005378(2, 0x14, 30.0f);
            }
            e->timerA8 += 1.0f;
            if (e->timerA8 > 30.0f) {
                e->state++;
            }
            break;
        case 0xA:
            lbl_803381B0->flagsA98 |= 0x100;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(32.0f, player->transform.position.y + 80.0f, 9451.0f, 0.01f, 4.85f, 220.0f);
            e->timerA4 = 0.0f;
            e->state++;
            break;
        case 0xB:
            lbl_803381B0->flagsA78 |= 0x8000000;
            lbl_803381B0->value1BFC = 0.2f;
            lbl_803381B0->value1C00 = 0.2f;
            e->timerA4 += 1.0f;
            if (e->timerA4 > 40.0f) {
                obj->transform.position = player->transform.position;
                obj->transform.position.x += 850.0f;
                obj->transform.position.y += 300.0f;
                obj->transform.position.z -= 1000.0f;
                obj->transform.rotation.x = 0.0f;
                obj->transform.rotation.y = 0.0f;
                obj->transform.rotation.z = 0.0f;
                e->state++;
            }
            break;
        case 0xC:
            move.z = 30.0f;
            STEP(obj, rot, move, delta, dir);
            if (obj->transform.position.z > 9100.0f) {
                obj->transform.rotation.x = 1.22f;
                obj->transform.rotation.y = -0.3f;
                obj->transform.rotation.z = 0.3f;
                e->state++;
            }
            break;
        case 0xD:
            move.z = 50.0f;
            STEP(obj, rot, move, delta, dir);
            if (obj->transform.position.y < 1200.0f) {
                obj->transform.rotation.x = -0.8f;
                obj->transform.rotation.y = 0.42f;
                obj->transform.rotation.z = 0.42f;
                spawned = (GameWorldObject *)fn_800C5228(0x350, 0, &b, 3);
                e->handle158 = spawned;
                if (spawned != NULL) {
                    VIEW(player)->flags2C4 |= 0x40000;
                    VIEW(GAME_WORDS->actors0)->flags2C4 |= 0x40000;
                    lbl_803381B0->flagsA8C |= 0x2000000;
                    spawned->value230 += 50.0f;
                    spawned->flags10C = 0x1040500;
                    spawned->position90.z = 0.1f;
                    spawned->valueB4 = 2.0f;
                    e->state++;
                }
            }
            break;
        case 0xE:
            e->handle158->valueB4 += 9.6f;
            e->handle158->position90.z += 0.045f;
            if (e->handle158->position90.z >= 1.0f) {
                e->handle158->value9C = 0.2f;
                e->handle158->position90.z = 1.0f;
                e->handle158->valueC4 = 0.98f;
                e->state++;
            }
        case 0xF:
            move.z = 50.0f;
            STEP(obj, rot, move, delta, dir);
            if (obj->transform.position.y > 2200.0f) {
                e->state++;
                e->timerA4 = 0.0f;
            }
            break;
        case 0x10:
            e->timerA4 += 1.0f;
            if (e->timerA4 > 60.0f) {
                if (e->handle158->type222 == 0x350) {
                    fn_8019CAC0(e->handle158);
                }
                fn_8019C7CC(obj);
                player->flags7A8 &= ~0x20;
                fn_800F93A4(player, 6, 0, 0, 5);
                player->value7EC = 30.0f;
                fn_800D75D4(0xB);
                lbl_803381B0->flagsA98 &= ~0x400;
                lbl_803381B0->flagsA98 &= ~0x100;
                e->state++;
            }
            break;
        case 0x11:
            player->value7EC += 1.2f;
            player->position184.z += 10.0f;
            player->limit2E0 = 5000.0f;
            fn_80004FF8(player->transform.position.x, player->transform.position.y + 100.0f, player->transform.position.z, -0.13f, 4.71f, 530.0f);
            if (player->value7EC < 0.0f) {
                fn_800050EC(0, 0, 0);
            } else {
                fn_800050EC(0, 0, 1);
            }
            if (player->position184.z >= 12800.0f) {
                player->position184.z = 12800.0f;
                fn_800FE8C0(e, 2, 0);
            }
            break;
        }
    }
}
