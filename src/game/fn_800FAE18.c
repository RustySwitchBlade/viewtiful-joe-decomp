#include "game.h"
#include "game_entity.h"

/* The two ends of a line. */
typedef struct {
    GameVec3 to;
    GameVec3 from;
} Line;

/* An object created with fn_800C513C. */
typedef struct {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    u8 pad9C[0xD0 - 0x9C];
    u32 flagsD0;
    u8 padD4[0x10B - 0xD4];
    u8 state10B;
    u8 pad10C[0x114 - 0x10C];
    Line line;
    u8 pad12C[0x248 - 0x12C];
    u32 flags248;
    u8 group24C;
} LineObject;

/* An entry of the player's hit lists. */
typedef struct {
    u8 pad0[0x28];
    struct Player *owner;
} HitRecord;

typedef struct {
    HitRecord *a[16];
    HitRecord *b[16];
    HitRecord *c[16];
    HitRecord *d[16];
    s16 countA;
    s16 countB;
} HitList;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x5E8 - 0x6C];
    HitList hits;
    u8 pad6EC[0x794 - 0x6EC];
    u8 group794;
    u8 pad795[0x10DC - 0x795];
    u16 count10DC;
    u16 count10DE;
    u8 pad10E0[0x295E - 0x10E0];
    u8 count295E;
} Player;

extern Player *lbl_802C60A4[56];
extern Player *lbl_802C6184[56];

void fn_800A1240(Player *);
void *fn_800FE970(void *, Player *, s32, GameVec3 *, f32, u32, s8);
LineObject *fn_800C513C(s32, s32, GameVec3 *);

/* When count10DC is above 1, steps from entity to entity count10DC - 1 times, with count10DC limited to 7. It starts at
   the owner of the last entry in list b; each step takes the first entity fn_800A1240 finds for the current one, calls
   fn_800FE970 on it and creates an object with a line to it from the previous step's entity (at first the player).
   lbl_802C6184 lists the entities stepped from. */
void fn_800FAE18(Player *player) {
    HitList *hits = &player->hits;
    Player *from;
    Player *to;
    Player *next;
    LineObject *obj;
    Line *line;
    u32 i;
    s32 power;

    if (player->count10DC <= 1) {
        return;
    }
    player->count295E = 0;
    to = hits->b[hits->countA - 1]->owner;
    for (i = 0; i < 56; i++) {
        lbl_802C6184[i] = NULL;
    }
    player->count10DE = 7;
    if (player->count10DC > player->count10DE) {
        player->count10DC = player->count10DE;
    }
    from = player;
    for (i = 0; i < player->count10DC - 1; i++) {
        lbl_802C6184[i] = to;
        fn_800A1240(to);
        next = lbl_802C60A4[0];
        if (next != NULL) {
            power = 10 - i * 2;
            if (power < 10) {
                power = 10;
            }
            to = next;
            fn_800FE970(player, next, 0, NULL, 20.0f, 0xA200, power);
            if (lbl_803381B0->flagsA8C & 0x800) {
                obj = fn_800C513C(i + 0x15C, 0x26, &from->position);
            } else {
                obj = fn_800C513C(i + 0x158, 0x26, &from->position);
            }
            if (obj != NULL) {
                obj->flags248 |= 0x40000;
                obj->group24C = player->group794;
                obj->position.y += 80.0f;
                obj->state10B = 0;
                obj->value98 = 1.35f;
                line = &obj->line;
                line->from = obj->position;
                line->to = next->position;
                line->to.y += 80.0f;
                if (line->from.z > line->to.z) {
                    obj->flagsD0 |= 4;
                    line->to.z += 50.0f;
                } else {
                    line->to.z -= 50.0f;
                }
            }
            from = next;
        }
    }
}
