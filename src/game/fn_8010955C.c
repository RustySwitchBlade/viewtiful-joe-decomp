#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0xA4 - 0x94];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x2EC - 0xAC];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795[0x7EC - 0x795];
    f32 value7EC;
} Player;

typedef struct LinkedEntity {
    GameTransform transform;
    GameVec3 scale78;
    u8 pad84[0x250 - 0x84];
    u32 link250;
} LinkedEntity;

typedef struct GameWork {
    u8 pad0[0xB4];
    u32 frameCount;
    u8 padB8[0x160 - 0xB8];
    s8 value160;
    u8 pad161[0x52484 - 0x161];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];
extern u8 lbl_802270F0[];

void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void fn_800DD9A0(Player *, void *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E9F74(f32, int);
void fn_800EA618(void *, Player *, int);
LinkedEntity *fn_800F47C8(f32, int, int, int, int, int, f32, f32, f32, int, u8);
void fn_800F89C4(GameMatrix, GameVec3);
void fn_800FE8C0(Player *, int, int);
void *fn_80109480(Player *, int);
void *fn_80129D10(int, int);

/*
 * State machine on state92. State 0 spawns a linked entity, starts an animation and sets rotation.x from the held
 * buttons. State 1 moves the entity along its rotation at speed valueA8, until fn_800E36CC has returned nonzero twice.
 * State 2 brings rotation.x back to 0 and leaves through fn_800FE8C0.
 */
void fn_8010955C(Player *e)
{
    f32 frame = lbl_803381B0->value52484;
    LinkedEntity *other;
    GameVec3 move;
    GameMatrix m;
    int id;

    e->value7EC = frame * 1.8f;
    e->valueA8 -= e->value7EC;
    if (e->valueA8 < -22.0f) {
        e->valueA8 = -22.0f;
    }
    switch (e->state92) {
    case 0:
        if (lbl_803381B0->value160 == 6) {
            id = 0xF9;
        } else if (lbl_803381B0->value160 == 7) {
            id = 7;
        } else if (lbl_803381B0->value160 == 8) {
            id = 3;
        } else {
            id = 9;
        }
        other = fn_800F47C8(0.0f, -1, 7, id, 1, 0xFF, 0.0f, -100.0f, 0.0f, 0x202, e->group794);
        if (other != NULL) {
            other->scale78.x = 1.15f;
            other->scale78.y = 1.15f;
            other->scale78.z = 1.15f;
            other->transform.position.y = 10.0f;
            other->transform.position.z = -80.0f;
            other->transform.rotation.x = 1.5707964f;
            fn_800EA618(&other->link250, e, 1);
        }
        fn_800E348C(e, 0x5C, 0, 1, 0);
        fn_80129D10(1, 0x28);
        fn_80129D10(1, 0x29);
        fn_80109480(e, 0);
        fn_80109480(e, 1);
        if (lbl_8026E954[0] & 0x03080008) {
            e->transform.rotation.x = -0.7853982f;
        } else if (lbl_8026E954[0] & 0x0C040004) {
            e->transform.rotation.x = 0.7853982f;
        }
        e->valueA4 = 6.5f;
        e->valueA8 = 17.0f;
        e->valueA8 += 5.04f;
        e->transform.rotation.y = e->angle2EC = 0.0f;
        e->state92++;
        e->state93 = 0;
    case 1:
        if (e->valueA4 > 0.0f && e->valueA8 > 0.0f) {
            e->valueA8 += frame * 1.4f;
        } else {
            e->valueA8 += frame * 0.7f;
        }
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = e->valueA8;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, &move, &move);
        e->transform.position.x += move.x * frame;
        e->transform.position.y += move.y * frame;
        e->transform.position.z += move.z * frame;
        if (e->valueA4 >= 0.0f) {
            e->valueA4 = fn_800E9F74(e->valueA4 - frame, 2);
        }
        if (fn_800E36CC(e) != 0) {
            fn_80129D10(1, 0x29);
            if (++e->state93 > 1) {
                e->state92++;
            }
        } else if (lbl_803381B0->frameCount & 1) {
            fn_800DD9A0(e, lbl_802270F0);
        }
        break;
    case 2:
        if (e->transform.rotation.x < 0.0f) {
            e->transform.rotation.x += 0.1f;
            if (e->transform.rotation.x >= 0.0f) {
                goto finish;
            }
            break;
        } else if (e->transform.rotation.x > 0.0f) {
            e->transform.rotation.x -= 0.1f;
            if (e->transform.rotation.x < 0.0f) {
                goto finish;
            }
            break;
        }
    finish:
        e->transform.rotation.x = 0.0f;
        fn_800FE8C0(e, 1, 0x17);
        break;
    }
}
