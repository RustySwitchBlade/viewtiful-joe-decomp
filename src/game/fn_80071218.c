#include "game.h"
#include "game_math.h"

#define GAME lbl_803381B0

/* The 0x2C-byte record fn_8009F350 spawns from. */
typedef struct SpawnDef {
    s32 value0;
    s32 type4;
    s32 value8;
    s32 valueC;
    f32 angle10;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 group29;
    u8 pad2A[2];
} SpawnDef;

/* The object these functions run on and the ones fn_80071304 spawns; only the fields used here. */
typedef struct LinkedObject {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 state90;
    u8 state91;
    u8 pad92[0x95 - 0x92];
    u8 state95;
    u8 pad96[0x98 - 0x96];
    u16 flags98;
    u8 pad9A[0x9C - 0x9A];
    s16 index9C;
    u8 pad9E[0x15B - 0x9E];
    u8 mode15B;
    u8 pad15C[0x194 - 0x15C];
    f32 angle194;
    u8 pad198[0x250 - 0x198];
    u8 link250[0x2AC - 0x250];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    u8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[0x790 - 0x2C0];
    u32 flags790;
    u8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0x808 - 0x7AC];
    struct LinkedObject *owner808;
    u8 pad80C[0x831 - 0x80C];
    u8 value831;
    u8 pad832[0x1060 - 0x832];
    struct LinkedObject *links1060[5];
} LinkedObject;

/* The 0x38-byte entries of lbl_802230B8. */
typedef struct Entry {
    u8 pad0[0x1C];
    u8 value1C;
    u8 pad1D[0x38 - 0x1D];
} Entry;

extern Entry lbl_802230B8[];
extern void (*lbl_80219694[])(LinkedObject *);
LinkedObject *fn_8009F350(SpawnDef *def);
LinkedObject *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, u32, u8);
void fn_800EA618(void *link, LinkedObject *entity, s32 mode);
void fn_8019C5C0(LinkedObject *entity);
void fn_8019C7CC(LinkedObject *entity);
void fn_800A28EC(LinkedObject *entity, s32);
void fn_800DD4C4(LinkedObject *entity);
s32 fn_80192A6C(void);

/* Runs the handler state90 selects from lbl_80219694, or calls fn_800A28EC when mode15B is 2. Then, if bit
   0x80000000 of flags7A8 is set, passes links1060[0] to fn_8019C7CC and the other links and the object itself to
   fn_8019C5C0; otherwise calls fn_800DD4C4. */
void fn_80071218(LinkedObject *e)
{
    s16 i;

    if (GAME->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        lbl_80219694[e->state90](e);
        if (e->flags7A8 & 1) {
            e->transform.position.x = 0.0f;
        }
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_8019C7CC(e->links1060[0]);
        for (i = 0; i < 4; i++) {
            fn_8019C5C0(e->links1060[i + 1]);
        }
        fn_8019C5C0(e);
    } else {
        fn_800DD4C4(e);
    }
}

void fn_80071300(void)
{
}

/* Entry 0 of lbl_80219694. Spawns an owner at the object's position and moves the object to the origin. If that
   succeeds, links the two and spawns four objects linked to the owner (links1060[1] to [4]), then sets state90 to 1
   and picks value2AC and value2B4. If it fails, sets bit 0x80000000 of flags7A8. */
void fn_80071304(LinkedObject *e)
{
    SpawnDef defs[4] = {
        { -1, 0x2B707, 0x2B, 0, 0.0f, 0xFF, { 90.0f, 30.0f, 175.0f }, 0x202, 0xFF },
        { -1, 0x2B707, 0x2B, 0, GAME_PI, 0xFF, { -90.0f, 30.0f, 175.0f }, 0x202, 0xFF },
        { -1, 0x2B707, 0x2B, 0, 0.0f, 0xFF, { 80.0f, 30.0f, -150.0f }, 0x202, 0xFF },
        { -1, 0x2B707, 0x2B, 0, GAME_PI, 0xFF, { -80.0f, 30.0f, -150.0f }, 0x202, 0xFF },
    };
    f32 angle = e->transform.rotation.y;
    LinkedObject *owner;
    LinkedObject *child;
    s16 i;

    e->flags8C &= ~0x300;
    owner = fn_800F47C8(-1, 0x40003, 0x2F, 0, 0xFF, 0.0f, e->transform.position.x, e->transform.position.y,
                        e->transform.position.z, e->flags790, e->group794);
    if (owner != NULL) {
        e->flags8C &= ~0x40000;
        e->transform.position.x = 0.0f;
        e->transform.position.y = 0.0f;
        e->transform.position.z = 0.0f;
        e->transform.rotation.y = 0.0f;
        owner->group794 = e->group794;
        owner->index9C = e->index9C;
        fn_800EA618(e->link250, owner, 0);
        e->links1060[0] = owner;
        owner->owner808 = e;
        for (i = 0; i < 4; i++) {
            defs[i].group29 = e->group794;
            defs[i].value28 = e->value831;
            child = fn_8009F350(&defs[i]);
            if (child != NULL) {
                fn_800EA618(child->link250, owner, 0);
                e->links1060[i + 1] = child;
            }
        }
        owner->transform.rotation.y = owner->angle194 = angle;
    } else {
        e->flags7A8 |= 0x80000000;
        fn_8019C7CC(NULL);
        return;
    }
    e->state90 = 1;
    if (e->state95 == 1 || e->state95 == 2) {
        e->state91 = 1;
        e->flags8C |= 0x800000;
        e->links1060[0]->flags8C |= 0x800000;
    }
    e->value2BF = 1;
    e->value2AC = lbl_802230B8[fn_80192A6C()].value1C;
    e->value2B4 = e->flags98 % 3;
}
