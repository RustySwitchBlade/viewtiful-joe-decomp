#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))
#define PARENT AT(u8 *, obj, 0x109C)

typedef struct Follower8BAA4 {
    GameTransform transform;
    f32 value78;
    f32 value7C;
    f32 value80;
    u8 pad84[0x8C - 0x84];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 valueA4;
    u8 padA8[0xAC - 0xA8];
    f32 timerAC;
    f32 timerB0;
    u8 padB4[0x7C4 - 0xB4];
    GameVec3 target7C4;
    u8 pad7D0[0x1098 - 0x7D0];
    GameEntity *link1098;
} Follower8BAA4;

u8 *fn_8019D610(void *, s32);
void fn_8008BE94(GameVec3 *, f32, f32);
f64 fn_801B5398(f64);
void fn_8009E47C(Follower8BAA4 *);
void fn_800FE8C0(Follower8BAA4 *, s32, s32);

/* Keep an attached object on its parent: at the parent's joint when it has one, else at its position. */
void fn_8008B7C8(u8 *obj)
{
    u8 *joint;
    f64 y;

    if (PARENT != NULL) {
        joint = fn_8019D610(AT(void *, PARENT, 0x84), 0);
        if (joint != NULL) {
            AT(u32, obj, 0x8C) &= ~0x40000;
            AT(GameVec3, obj, 0x60) = AT(GameVec3, joint, 0xA0);
            AT(f32, obj, 0x60) -= 5.0f;
            AT(f32, obj, 0x64) += 20.0f;
            if (AT(u8, PARENT, 0x94) == 0xB) {
                fn_8008BE94(&AT(GameVec3, obj, 0x60), -80.0f, AT(f32, PARENT, 0x1AC));
            } else {
                fn_8008BE94(&AT(GameVec3, obj, 0x60), -60.0f, AT(f32, PARENT, 0x1AC));
            }
            AT(s16, obj, 0xA0) += 3;
            if (AT(s16, obj, 0xA0) > 360) {
                AT(s16, obj, 0xA0) = 0;
            }
            y = AT(f32, obj, 0x64);
            AT(f32, obj, 0x64) = y + fn_801B5398((f32)AT(s16, obj, 0xA0) * 3.1415927f / 180.0f) * 10.0;
            AT(GameVec3, obj, 0x1B4) = AT(GameVec3, obj, 0x184) = AT(GameVec3, obj, 0x25C) = AT(GameVec3, obj, 0x60);
            AT(f32, obj, 0x194) = AT(f32, obj, 0x70) = AT(f32, PARENT, 0x214);
            AT(f32, obj, 0x9E0) = AT(f32, PARENT, 0x184);
            AT(f32, obj, 0x9E4) = AT(f32, PARENT, 0x188);
            AT(f32, obj, 0x9E8) = AT(f32, PARENT, 0x18C);
            AT(f32, obj, 0x9EC) = AT(f32, PARENT, 0x2D4);
        } else {
            AT(u32, obj, 0x8C) |= 0xC0000;
            AT(GameVec3, obj, 0x1B4) = AT(GameVec3, obj, 0x184) = AT(GameVec3, obj, 0x25C) = AT(GameVec3, obj, 0x60) =
                AT(GameVec3, obj, 0x184) = AT(GameVec3, PARENT, 0x184);
            if (AT(u8, obj, 0x94) == 0x75) {
                AT(f32, obj, 0x2D4) = AT(f32, PARENT, 0x2D4) + 50.0f;
            }
            if (AT(u8, obj, 0x94) == 0x9E) {
                AT(f32, obj, 0x2D4) = AT(f32, PARENT, 0x2D4) + 50.0f;
            }
            if (AT(u8, obj, 0x94) == 0x90) {
                AT(f32, obj, 0x2D4) = AT(f32, PARENT, 0x2D4) + 50.0f;
            }
            AT(f32, obj, 0x194) = AT(f32, obj, 0x70) = AT(f32, PARENT, 0x214);
            AT(f32, obj, 0x64) = AT(f32, obj, 0x2D4);
        }
    }
}

/* Copies link1098's position to target7C4, or, when link1098 has a base in unk250, uses that position as an offset
   from the base: y is added and z goes along the base's rotation.y. The three scale values change at a rate of
   (valueA4 - 1) / timerAC. Once timerB0 reaches 1 it clears 0x2000 and 0x3000 flag bits, sets 0x40000 on link1098,
   calls fn_800FE8C0 and advances state91. */
void fn_8008BAA4(Follower8BAA4 *e)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *link = e->link1098;
    GameEntity *base = (GameEntity *)link->unk250;

    if (base == NULL) {
        e->target7C4 = link->transform.position;
    } else {
        GameVec3 position;
        GameVec3 offset;
        GameVec3 rotation;

        rotation = base->transform.rotation;
        offset = link->transform.position;
        position = ((GameEntity *)link->unk250)->transform.position;
        fn_8008BE94(&position, offset.z, rotation.y);
        position.y += offset.y;
        e->target7C4 = position;
    }
    e->value80 = e->value7C = e->value78 = e->value78 - (1.0f - e->valueA4) / e->timerAC * dt;
    fn_8009E47C(e);
    if (e->timerB0 >= 1.0f) {
        lbl_803381B0->flagsA8C &= ~0x2000;
        e->flags8C &= ~0x3000;
        e->link1098->flags790 |= 0x40000;
        fn_800FE8C0(e, 3, 0);
        e->state91++;
    }
}
