#include "game.h"

void PSVECSubtract(const GameVec3 *, const GameVec3 *, GameVec3 *);
void PSVECScale(const GameVec3 *, GameVec3 *, f32);
void PSMTXRotRad(f32 (*)[4], u8, f32);
void PSMTXMultVec(f32 (*)[4], const GameVec3 *, GameVec3 *);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
f32 fn_800E92EC(const GameVec3 *, const GameVec3 *);
s32 fn_8019D630(void);
u16 fn_8019D66C(void);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);

/* Creates one effect at position, of kind altKind if fn_800E92EC(view, direction) is within pi/4 of zero or beyond
 * 3pi/4 on either side, else of the given kind. The direction is random around the y axis. The effect starts 25 times
 * vector58 away in x and z and 40 lower, and gets flag 4 if fn_800E92EC(view, direction) is negative. */
void fn_8018EDEC(s32 kind, s32 altKind, GameVec3 *position)
{
    GameVec3 direction;
    f32 rotation[3][4];
    GameVec3 view;
    GameWorldObject *effect;
    f32 degrees;
    s32 type;

    degrees = fn_8019D630() * 2 % 360;
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 1.0f;
    PSMTXRotRad(rotation, 'y', degrees * 3.1415927f / 180.0f);
    PSMTXMultVec(rotation, &direction, &direction);
    PSVECSubtract(position, &lbl_803381B0->position19E8, &view);
    fn_800EA3D0(&view, &view);
    fn_800EA3D0(&direction, &direction);
    type = kind;
    if (fn_800E92EC(&view, &direction) < 0.7853982f && fn_800E92EC(&view, &direction) > -0.7853982f) {
        type = altKind;
    }
    if (fn_800E92EC(&view, &direction) > 2.3561945f) {
        type = altKind;
    }
    if (fn_800E92EC(&view, &direction) < -2.3561945f) {
        type = altKind;
    }
    effect = fn_800C513C(type, 0, position);
    if (effect != NULL) {
        fn_800C52FC(effect, 0, 0xFE, 5, 5, 0.9f, 2.0f, -0.03f, 0.0f);
        PSVECScale(&direction, &direction, 1.0f);
        effect->vector58.x = direction.x;
        effect->vector58.z = direction.z;
        effect->value64 = -(effect->vector58.x / 24.0f);
        effect->value6C = -(effect->vector58.z / 24.0f);
        effect->vector58.y = fn_8019D630() % 1 + 5.0f;
        PSVECScale(&effect->vector58, &direction, 25.0f);
        effect->position.x += direction.x;
        effect->position.z += direction.z;
        effect->position.y -= 40.0f;
        fn_800EA3D0(&direction, &direction);
        if (fn_800E92EC(&view, &direction) < 0.0f) {
            effect->flagsD0 |= 4;
        }
    }
}

/* Creates one effect of the given kind at position and passes twice size to fn_800C52FC; does nothing if kind is 0. */
void fn_8018F08C(s32 kind, GameVec3 *position, f32 size, s32 color)
{
    GameWorldObject *effect;

    if (kind == 0) return;
    effect = fn_800C513C(kind, 0, position);
    if (effect == NULL) return;
    fn_800C52FC(effect, 0x8000, color, 12, 0, 1.0f, size + size, 0.0f, 0.0f);
}

/* Creates count * 2 effects of the given kind at position. The directions of each half are spread evenly around the y
 * axis, each with a random offset; the second half gets the larger vector58. Every effect starts steps times vector58
 * away in x and z, and gets flag 4 if fn_800E92EC(view, direction) is positive. */
void fn_8018F10C(s32 kind, GameVec3 *position, f32 size, s32 color, u32 count, s32 steps, f32 value)
{
    GameVec3 direction;
    f32 rotation[3][4];
    GameVec3 view;
    GameWorldObject *effect;
    f32 scale;
    s16 i;

    if (kind == 0) return;
    PSVECSubtract(position, &lbl_803381B0->position19E8, &view);
    fn_800EA3D0(&view, &view);
    for (i = 0; i < count * 2; i++) {
        effect = fn_800C513C(kind, 0, position);
        if (effect == NULL) continue;
        fn_800C52FC(effect, 0x8000, color, 5, 5, 1.0f, size + size, 0.0f, 0.0f);
        effect->value70 = value * -0.29999998f;
        if (i >= count) {
            scale = fn_8019D630() % 1 + 4.0f;
        } else {
            scale = fn_8019D630() % 1 + 2.0f;
        }
        scale *= size;
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 1.0f;
        PSMTXRotRad(rotation, 'y', (f32)(i * 360 / count) * 3.1415927f / 180.0f
            + (f32)((s16)fn_8019D66C() % (360 / count / 2)) * 3.1415927f / 180.0f);
        PSMTXMultVec(rotation, &direction, &direction);
        PSVECScale(&direction, &direction, scale);
        effect->vector58.x = direction.x;
        effect->vector58.z = direction.z;
        if (i >= count) {
            scale = (fn_8019D630() & 1) + 4;
        } else {
            scale = (fn_8019D630() & 1) + 2;
        }
        scale *= size;
        effect->vector58.y = scale;
        PSVECScale(&effect->vector58, &direction, steps);
        effect->position.x += direction.x;
        effect->position.z += direction.z;
        fn_800EA3D0(&direction, &direction);
        if (fn_800E92EC(&view, &direction) > 0.0f) {
            effect->flagsD0 |= 4;
        }
    }
}
