#include "game.h"

/* The object fn_80009BF4 fills in: it sets the low three bits of flags10 and stores four corners from
   0x18, four color words from 0x48, and its last two arguments at 0x60 and 0x5C. */
typedef struct {
    u8 pad0[0x10];
    u32 flags10;
    u8 pad14[0x48 - 0x14];
    u8 value48;    /* the top byte of the first color word */
} Quad;

/* The entity fields used here, several of which game_entity.h does not name. */
typedef struct TargetEntity {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 type94;
    u8 pad95[0x7E7 - 0x95];
    u8 state7E7;
    u8 pad7E8[0xFA8 - 0x7E8];
    struct TargetEntity *targetFA8;
    s16 valueFAC;
    u8 padFAE[0x1038 - 0xFAE];
    GameWorldObject *object1038;
    GameWorldObject *object103C;
    u8 pad1040[0x10EA - 0x1040];
    u8 flag10EA;
    u8 pad10EB[0x28FC - 0x10EB];
    s8 offsetX28FC;
    s8 offsetY28FD;
} TargetEntity;

/* The block at 0x114 of the objects fn_800A3118 creates. */
typedef struct {
    u8 pad0[0x14];
    u8 flag14;
} ObjectWork;

typedef struct Hittable {
    u8 pad0[0x78];
    GameVec3 scale;
    u8 pad84[8];
    u32 flags8C;
    u8 pad90[0x784 - 0x90];
    struct Hittable *next;
    u8 pad788[0x7E4 - 0x788];
    u16 hit;
    u8 pad7E6[0x1048 - 0x7E6];
    f32 depth;
    f32 radius;
} Hittable;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0x4E120 - 0xA74];
    Quad *quad4E120;
    Quad *quads4E124[21];
} GameQuadWords;
#define GQ ((GameQuadWords *)lbl_803381B0)

extern s32 lbl_8033816C;

GameWorldObject *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);
void fn_8010EC3C(void *, s32);
void fn_8019CAC0(void *);
Quad *fn_80009BF4(Quad *quad, GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, u32 color0, u32 color1,
                  u32 color2, u32 color3, s32 value60, u32 value5C);
void fn_800067D0(s8 group, u32 flag, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *a,
                 GameVec3 *b, GameVec3 *c, int d);
s32 fn_800DE3A8(GameVec3 *point, Hittable *m, GameVec3 *local, void *unused, GameVec3 *radius, GameVec3 *out);

/* Makes entity the player's targetFA8, creates object 0x2AB as the player's object1038 and, when the
   entity's type94 has one, a second object chosen by it as object103C. */
void fn_800A3118(TargetEntity *entity)
{
    TargetEntity *player = (TargetEntity *)&lbl_802C6280;
    GameWorldObject *object;
    ObjectWork *work;
    GameVec3 position;
    s32 id;

    position.z = 0.0f;
    position.x = 351.0f;
    position.y = 418.0f;
    player->targetFA8 = entity;
    object = fn_800C5228(0x2AB, 7, &position, 9);
    if (object != NULL) {
        work = (ObjectWork *)&object->vector114;
        object->flagsD0 |= 0x2000;
        fn_8010EC3C(object, 1);
        work->flag14 = 1;
    }
    player->object1038 = object;

    id = 0;
    if (entity->type94 == 1) {
        id = 0x2AD;
    } else if (entity->type94 == 2) {
        id = 0x2AC;
    } else if (entity->type94 == 3) {
        id = 0x2AE;
    } else if (entity->type94 == 4) {
        id = 0x2AF;
    } else if (entity->type94 == 0xA9) {
        id = 0x2B0;
    } else if (entity->type94 == 5) {
        id = 0x2B1;
    } else if (entity->type94 == 6) {
        id = 0x2B3;
    } else if (entity->type94 == 7) {
        id = 0x2B2;
    } else if (entity->type94 == 0x14) {
        id = 0x2BD;
    } else if (entity->type94 == 0x17) {
        id = 0x2BF;
    } else if (entity->type94 == 0x18) {
        id = 0x2BE;
    } else if (entity->type94 == 0x97) {
        id = 0x2C0;
    } else if (entity->type94 == 0xD) {
        id = 0x2C1;
    } else if (entity->type94 == 0xB) {
        id = 0x2C2;
    } else if (entity->type94 == 0xB2) {
        id = 0x343;
    } else if (entity->type94 == 0xB3) {
        id = 0x344;
    } else if (entity->type94 == 0xB4) {
        id = 0x345;
    } else if (entity->type94 == 0xB5) {
        id = 0x346;
    } else if (entity->type94 == 0xBE) {
        id = 0x2C0;
    } else if (entity->type94 == 0xD1) {
        id = 0x345;
    }
    position.x = 221.0f;
    position.y = 414.0f;
    if (id != 0) {
        object = fn_800C5228(id, 7, &position, 8);
        if (object != NULL) {
            work = (ObjectWork *)&object->vector114;
            object->flagsD0 |= 0x2000;
            fn_8010EC3C(object, 1);
            work->flag14 = 1;
        }
        player->object103C = object;
    }
}

/* Shows the valueFAC of the player's targetFA8 with quads: a backing quad 250 wide, then on it one bar
   for each 1000 of the value (at most 21, and only the last four of them), 250 wide or, for the final
   part, a quarter of what is left. When bit 0x1 of the target's flags8C is clear, drops the target and the
   player's object1038 and object103C and clears bit 0x4 of every quad's flags10 instead; bit 0x8000000 of
   flagsA70 also clears those. */
void fn_800A3350(void)
{
    static const u32 colors[21] = {
        0xDE0F0FFF, 0xF2720BFF, 0xF0E311FF, 0x93F61EFF, 0x0FF809FF, 0x11AF20FF, 0x097D42FF,
        0x0FEEF6FF, 0x088FF7FF, 0x235CFDFF, 0x0A18D7FF, 0x371EF6FF, 0x6314F3FF, 0x7329F9FF,
        0xA315ECFF, 0xA60F93FF, 0xD713A7FF, 0xF10E88FF, 0xF70AF9FF, 0xFA89FBFF, 0xFFFFFFFF,
    };
    TargetEntity *player = (TargetEntity *)&lbl_802C6280;
    GameVec3 points[4];
    u32 color[4];
    s32 x;
    s32 y;
    s32 n;    /* in turn the amount added to a color, a bar's width and a quad's value60 */
    s32 remaining;
    s32 i;

    if (player->targetFA8 == NULL) {
        return;
    }
    if (!(player->targetFA8->flags8C & 1)) {
        player->targetFA8 = NULL;
        if (player->object1038 != NULL) {
            fn_8019CAC0(player->object1038);
        }
        player->object1038 = NULL;
        if (player->object103C != NULL) {
            fn_8019CAC0(player->object103C);
        }
        player->object103C = NULL;
        GQ->quad4E120->flags10 &= ~4;
        for (i = 0; i < 21; i++) {
            GQ->quads4E124[i]->flags10 &= ~4;
        }
        return;
    }
    if (GQ->flagsA70 & 0x8000000) {
        GQ->quad4E120->flags10 &= ~4;
        for (i = 0; i < 21; i++) {
            GQ->quads4E124[i]->flags10 &= ~4;
        }
        return;
    }

    x = player->offsetX28FC + 244;
    y = player->offsetY28FD + 410;
    points[0].x = x;
    points[0].y = y;
    points[0].z = 0.0f;
    points[1].x = x + 250;
    points[1].y = y;
    points[1].z = 0.0f;
    points[2].x = x;
    points[2].y = y + 20;
    points[2].z = 0.0f;
    points[3].x = x + 234;
    points[3].y = y + 20;
    points[3].z = 0.0f;
    n = GQ->quad4E120->value48;
    if (player->state7E7 == 2 && player->flag10EA != 0) {
        n -= 3;
        if (n < 32) {
            n = 32;
        }
    } else {
        n = 255;
    }
    color[3] = color[2] = color[1] = color[0] = n + 0x202020FF;
    fn_80009BF4(GQ->quad4E120, &points[0], &points[1], &points[2], &points[3], color[0], color[1],
                color[2], color[3], 21, 0x10001);

    for (i = 0; i < 21; i++) {
        if (GQ->quads4E124[i] != NULL) {
            GQ->quads4E124[i]->flags10 &= ~4;
        }
    }
    remaining = player->targetFA8->valueFAC;
    for (i = 0; i < (s16)(player->targetFA8->valueFAC / 1000) + 1 && remaining > 0 && i <= 20; i++) {
        if (remaining > 1000) {
            n = 250;
        } else {
            n = remaining / 4;
            if (n < 3) {
                n = 3;
            }
        }
        remaining -= 1000;
        if (remaining <= 3000) {
            points[0].x = x;
            points[0].y = y;
            points[0].z = 0.0f;
            points[1].x = x + n;
            points[1].y = y;
            points[1].z = 0.0f;
            points[2].x = x;
            points[2].y = y + 20;
            points[2].z = 0.0f;
            if (n > 234) {
                points[3].x = x + 234;
            } else {
                points[3].x = x + n;
            }
            points[3].y = y + 20;
            points[3].z = 0.0f;
            n = GQ->quads4E124[i]->value48;
            if (player->state7E7 == 2 && player->flag10EA != 0) {
                n -= 3;
                if (n < 32) {
                    n = 32;
                }
            } else {
                n = 255;
            }
            color[3] = color[2] = color[1] = color[0] = colors[i] + n;
            n = 20 - i;
            fn_80009BF4(GQ->quads4E124[i], &points[0], &points[1], &points[2], &points[3], color[0],
                        color[1], color[2], color[3], n, 0x10001);
        }
    }
    lbl_8033816C = player->targetFA8->valueFAC;
}

void fn_800A3898(void)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 local;
    GameVec3 zero;
    GameVec3 extent;
    GameVec3 point;
    Hittable *target;

    fn_800067D0(player->group794, player->flags8C & 0x80000, &player->transform.position,
                &player->transform.rotation, NULL, &point, NULL, 0);
    for (target = (Hittable *)lbl_803381B0->entityListC78; target != NULL; target = target->next) {
        if ((target->flags8C & 0x100003) == 3) {
            target->hit = 0;
            if (target->radius > 1.0f) {
                local.x = 0.0f;
                local.y = 0.0f;
                local.z = target->depth * target->scale.z;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                extent.x = target->radius * target->scale.x;
                extent.y = target->radius * target->scale.y;
                extent.z = target->radius * target->scale.z;
                if (fn_800DE3A8(&point, target, &local, &zero, &extent, &local)) {
                    target->hit |= 1;
                }
            }
        }
    }
}

/* Three words nothing references, between this pool and the next function's (lbl_801FEDD8 in
   symbols.txt covers them with this pool's 0.0f); most likely the pool of a function the
   original linker stripped. */
const f32 lbl_801FEDDC[3] __attribute__((section(".rodata"))) = {0.0f, 28.0f, 0.0f};
