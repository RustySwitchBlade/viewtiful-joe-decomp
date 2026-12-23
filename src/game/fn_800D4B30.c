#include "game.h"
#include "game_entity.h"

/* An object with a state byte and flag words; the one at Game+0xB00 has the same shape. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x93 - 0x90];
    u8 state93;
    u8 kind94;
    u8 pad95[0x98 - 0x95];
    u16 bit98; /* index into the game's bit arrays */
    u8 pad9A[0xBC - 0x9A];
    u32 flagsBC;
} Object;

/* The main work struct's bit arrays (bit 0 is the top bit of the first word). */
typedef struct {
    u8 pad0[0x144];
    u32 bits144[(0xA70 - 0x144) / 4];
    u32 flagsA70;
    u8 padA74[0xA80 - 0xA74];
    u32 flagsA80;
    u8 padA84[0xB00 - 0xA84];
    Object objectB00;
    u8 padBC0[0xC58 - 0xBC0];
    u32 bitsC58[2];
    u32 bitsC60[6];
} GameBits;

#define GAME ((GameBits *)lbl_803381B0)
#define BIT_SET(array, n) ((array)[(n) >> 5] |= 0x80000000 >> ((n) & 0x1F))
#define BIT_CLEAR(array, n) ((array)[(n) >> 5] &= ~(0x80000000 >> ((n) & 0x1F)))

extern void fn_800D3634(Object *object);

void fn_800D4B30(Object *object)
{
    GameEntity *player = &lbl_802C6280;
    Object *target = &GAME->objectB00;

    if ((target->flags8C & 3) == 3) {
        BIT_CLEAR(GAME->bitsC58, object->bit98);
        BIT_SET(GAME->bits144, object->bit98);
        object->flagsBC |= 2;
        object->flags8C &= ~3;
        return;
    }
    fn_800D3634(object);
    switch (object->kind94) {
    case 0x11:
        target->state93 = 1;
        target->flags8C |= 3;
        BIT_SET(GAME->bits144, object->bit98);
        break;
    case 0x12:
        GAME->flagsA70 |= 2;
        GAME->flagsA80 |= 0x20;
        player->flags7A8 |= 0x10;
        target->state93 = 2;
        target->flags8C |= 3;
        BIT_CLEAR(GAME->bits144, object->bit98);
        break;
    case 0x13:
        target->flags8C &= ~3;
        BIT_SET(GAME->bitsC60, object->bit98);
        break;
    }
}
