#include "game.h"
#include "game_entity.h"

extern GameEntity lbl_802C6280;

void fn_800FA450(GameEntity *, s32);
void fn_800F947C(s32, GameVec3 *, s32);
void fn_800A1198(GameEntity *);
GameWorldObject *fn_800C513C(int type, int a, void *owner);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
u32 fn_8019D630(void);
void *fn_8019D610(u32, s32);
int fn_80129E1C(GameEntity *entity, int sound, int b);
s32 fn_80129D10(s32, s32);
void fn_800A2080(GameEntity *, GameVec3 *);
void fn_8019BF80(s32);

void fn_80044F0C(GameEntity *e) {
    GameVec3 v;
    u32 i;
    GameWorldObject *obj;

    GameEntity *player = &lbl_802C6280;

    if (*(s32 *)((u8 *)e + 0x82C) < 0) {
        fn_800FA450(player, 1);
    }
    if ((*(u32 *)((u8 *)lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000) {
        if (e->transform.position.y >= 500.0f) {
            fn_800F947C(0, &e->transform.position, e->value831);
            fn_800A1198(e);
        }
    } else {
        fn_800F947C(0, &e->transform.position, e->value831);
        fn_800A1198(e);
    }
    for (i = 0; i <= 5; i++) {
        obj = NULL;
        switch (i) {
        case 0:
            v.x = fn_8019D6A4() * 10.0f + 5.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + 10.0f;
            v.z = fn_8019D704() * 10.0f;
            obj = fn_800C513C(0xE3, 2, (u8 *)fn_8019D610(e->value84, 2) + 0xA0);
            break;
        case 1:
            v.x = fn_8019D6A4() * 20.0f + 5.0f;
            v.y = (f32)(i * (fn_8019D630() & 3)) + 17.0f;
            v.z = fn_8019D704() * 7.0f;
            obj = fn_800C513C(0xE2, 2, (u8 *)fn_8019D610(e->value84, 4) + 0xA0);
            break;
        case 2:
            v.x = fn_8019D6A4() * 8.0f;
            v.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
            v.z = -4.0f - (f32)(i * (fn_8019D630() & 3));
            obj = fn_800C513C(0xE4, 2, (u8 *)fn_8019D610(e->value84, 7) + 0xA0);
            break;
        case 3:
            v.x = fn_8019D6A4() * 12.0f;
            v.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
            v.z = (f32)(i * (fn_8019D630() & 3)) + 4.0f;
            obj = fn_800C513C(0xE4, 2, (u8 *)fn_8019D610(e->value84, 0xB) + 0xA0);
            if (obj != NULL) {
                obj->flagsD0 |= 4;
            }
            break;
        case 4:
            fn_8019D6A4();
            v.x = 10.0f;
            /* Matching aid: a named local, so that the constant is loaded before the loop. */
            { f32 b = 15.0f; v.y = (f32)(i * (fn_8019D630() & 3)) + b; }
            v.z = fn_8019D704() * (f32)i;
            obj = fn_800C513C(0xE5, 2, (u8 *)fn_8019D610(e->value84, 0xF) + 0xA0);
            break;
        case 5:
            fn_8019D6A4();
            v.x = 10.0f;
            v.y = 10.0f - (f32)(i * (fn_8019D630() & 3));
            v.z = fn_8019D704() * 5.0f;
            obj = fn_800C513C(0xE5, 2, (u8 *)fn_8019D610(e->value84, 0x12) + 0xA0);
            if (obj != NULL) {
                obj->flagsD0 |= 4;
            }
            break;
        }
        if (obj != NULL) {
            obj->valueC4 = 0.97f;
            obj->vector58.x = -v.x;
            obj->vector58.y = v.y;
            obj->vector58.z = v.z * 1.7f;
            obj->value70 = -1.3f;
            obj->value88 = (f32)(i + 2) * 360.0f * 0.000244140625f;
        }
    }
    i = fn_8019D630() & 3;
    if (i == 0) {
        fn_80129E1C(e, 0x24, 0);
    } else if (i <= 2) {
        fn_80129E1C(e, 0x25, 0);
    } else {
        fn_80129E1C(e, 0x26, 0);
    }
    fn_80129E1C(e, 8, 0);
    fn_80129D10(0, 0x5C);
    v.x = 0.0f;
    v.y = 60.0f;
    v.z = 0.0f;
    fn_800A2080(e, &v);
    e->flags8C &= 0xFFFF6FFF;
    e->flags7A8 |= 0x80000000;
    fn_8019BF80(0xA);
}
