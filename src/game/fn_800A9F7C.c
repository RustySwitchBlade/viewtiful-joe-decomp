#include "game.h"
#include "game_entity.h"

extern s32 lbl_8021DF00[];

f32 fn_8003307C(GameVec3 *, GameVec3 *);
s32 fn_8019D630(void);

/*
 * Picks one of two lbl_8021DF00 entries at random. The pair is chosen by the angle from the entity to a
 * point 80 above lbl_802C6280: one pair per sector from -165 to 175 degrees, the first pair for the rest.
 */
s32 fn_800A9F7C(GameEntity *entity)
{
    GameVec3 target = lbl_802C6280.transform.position;
    f32 angle;
    s32 kind;

    target.y += 80.0f;
    angle = fn_8003307C(&target, &entity->transform.position);
    if (angle < -2.8797932f) {
        kind = lbl_8021DF00[fn_8019D630() & 1];
    } else if (angle < -2.3561945f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 2];
    } else if (angle < -1.8325957f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 4];
    } else if (angle < -1.3089969f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 6];
    } else if (angle < -0.7853982f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 8];
    } else if (angle < -0.2617994f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 10];
    } else if (angle < 0.2617994f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 12];
    } else if (angle < 0.7853982f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 14];
    } else if (angle < 1.3089969f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 16];
    } else if (angle < 1.8325957f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 18];
    } else if (angle < 2.3561945f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 20];
    } else if (angle < 3.054326f) {
        kind = lbl_8021DF00[(fn_8019D630() & 1) + 22];
    } else {
        kind = lbl_8021DF00[fn_8019D630() & 1];
    }
    return kind;
}
