#include "game.h"

typedef struct {
    u8 pad0[0xA0];
    GameVec3 position; /* 0xA0 */
} Joint;

typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;    /* 0x60 */
    GameVec3 rotation;    /* 0x6C */
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0xA8 - 0x92];
    f32 valueA8;
    f32 timerAC;
    f32 timerB0;
    u8 padB4[0x184 - 0xB4];
    GameVec3 position184;
    u8 pad190[0x194 - 0x190];
    f32 angle194;
    u8 pad198[0x784 - 0x198];
    struct Actor *next784;
    u8 pad788[0x790 - 0x788];
    u32 flags790;
    u8 pad794[0x7AC - 0x794];
    GameVec3 vector7AC;
    u8 pad7B8[0x7C4 - 0x7B8];
    GameVec3 vector7C4;
    u8 pad7D0[0xA10 - 0x7D0];
    f32 valueA10;
    u8 padA14[0x1098 - 0xA14];
    s32 value1098;
    struct Actor *parent; /* 0x109C */
} Actor;

typedef struct {
    u8 pad0[0xC78];
    Actor *listC78;
    u8 padC7C[0xC84 - 0xC7C];
    Actor *listC84;
} Lists;

#define LISTS ((Lists *)lbl_803381B0)

s32 fn_8008B6A8(Actor *);
void fn_8008B7C8(Actor *);
void fn_8008BE94(GameVec3 *, f32, f32);
s32 fn_8008C204(Actor *, Actor *);
s32 fn_80129D10(s32, s32);
Joint *fn_8019D610(u32, s32);

/* While the parent is still lbl_802C6280: offers the entities of the first list to fn_8008C204 until it accepts
   one and, if value1098 is still 0 after that, those of the second list. If value1098 is set by then and one was
   accepted, places the object at its parent and goes to the next state.
   The original has a bug that is kept here: it copies a local vector it never sets to vector7C4. */
void fn_8008B444(Actor *obj)
{
    GameVec3 unset; /* never set, as in the original; vector7C4 gets whatever was on the stack */
    Actor *a;
    Actor *b = NULL;
    Joint *joint;

    if (obj->parent != (Actor *)&lbl_802C6280) {
        if (fn_8008B6A8(obj) == 1) fn_8008B7C8(obj);
        return;
    }
    fn_8008B7C8(obj);
    for (a = LISTS->listC78; a != NULL; a = a->next784) {
        if ((a->flags8C & 6) == 6 && fn_8008C204(obj, a) != 0) break;
    }
    if (obj->value1098 == 0) b = LISTS->listC84;
    for (; b != NULL; b = b->next784) {
        if ((b->flags8C & 6) == 6 && fn_8008C204(obj, b) != 0) break;
    }
    if (obj->value1098 != 0 && (a != NULL || b != NULL)) {
        obj->flags8C |= 0xC0000;
        joint = fn_8019D610(obj->parent->value84, 0);
        obj->timerB0 = obj->position.y - joint->position.y;
        obj->position = obj->position184 = obj->parent->position184;
        obj->position.x -= 5.0f;
        obj->position.y = joint->position.y + obj->timerB0;
        fn_8008BE94(&obj->position, -60.0f, obj->parent->angle194);
        obj->rotation.y = 0.0f;
        obj->timerB0 = 0.0f;
        obj->timerAC = 50.0f;
        obj->valueA8 = 1.0f / obj->timerAC;
        obj->vector7AC = obj->position;
        obj->vector7C4 = unset;
        if (obj->flags790 & 0x8000) {
            obj->valueA10 = 300.0f;
            obj->timerAC = 70.0f;
        }
        fn_80129D10(0, 0x51);
        obj->state91++;
        obj->flags8C &= ~0x1000;
    }
}
