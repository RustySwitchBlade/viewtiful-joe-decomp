#include "game.h"

#define PI 3.1415927f

/* The object whose byte 0x95 says which of the two sides is meant. */
typedef struct SwingOwner {
    u8 pad0[0x95];
    u8 side;
} SwingOwner;

/* A part that swings to its limit, rebounds three times, waits and swings back. */
typedef struct SwingPart {
    u8 pad0[0x74];
    f32 angle;
    u8 pad78[0x91 - 0x78];
    u8 state91;
    u8 state92;
    u8 pad93[2];
    u8 side;
    u8 pad96[0x9C - 0x96];
    s16 bounces;
    s16 timer;
    u8 padA0[0x250 - 0xA0];
    SwingOwner *owner;
    u8 pad254[0x270 - 0x254];
    f32 speed; /* degrees per frame */
} SwingPart;

typedef struct SwingGame {
    u8 pad0[0x118];
    u32 flags118;
} SwingGame;

#define GAME ((SwingGame *)lbl_803381B0)

void fn_80070E1C(SwingPart *part)
{
    switch (part->state91) {
    case 0:
        if (GAME->flags118 & 0x8000) {
            part->state91 = 1;
        }
        if (part->owner->side == 0) {
            if (GAME->flags118 & 0x100) {
                part->state91 = 1;
            }
        } else if (part->owner->side == 1) {
            if (GAME->flags118 & 0x80) {
                part->state91 = 1;
            }
        }
        break;
    case 1:
        switch (part->state92) {
        case 0:
            part->speed = 25.0f;
            part->state92++;
            break;
        case 1:
            if (part->side == 1) {
                part->angle -= part->speed * PI / 180.0f;
                if (part->angle < -PI) {
                    part->speed /= 5.0f;
                    part->state92++;
                }
            } else {
                part->angle += part->speed * PI / 180.0f;
                if (part->angle > PI) {
                    part->speed /= 5.0f;
                    part->state92++;
                }
            }
            break;
        case 2:
            part->speed -= 0.2f;
            if (part->side == 1) {
                part->angle += part->speed * PI / 180.0f;
            } else {
                part->angle -= part->speed * PI / 180.0f;
            }
            if (part->speed < 0.0f) {
                part->state92++;
            }
            break;
        case 3:
            part->speed += 0.1f;
            if (part->side == 1) {
                part->angle -= part->speed * PI / 180.0f;
                if (part->angle < -PI) {
                    part->speed *= 0.5f;
                    part->state92--;
                    part->bounces++;
                }
            } else {
                part->angle += part->speed * PI / 180.0f;
                if (part->angle > PI) {
                    part->speed *= 0.5f;
                    part->state92--;
                    part->bounces++;
                }
            }
            if (part->bounces > 2) {
                part->speed = 0.0f;
                part->state92 = 0;
                part->bounces = 0;
                part->timer = 60;
                part->state91++;
            }
            break;
        }
        break;
    case 2:
        if (--part->timer < 0) {
            if (part->side == 1) {
                part->angle += 3.0f * PI / 180.0f;
                if (part->angle > 0.0f) {
                    part->state91 = 0;
                    GAME->flags118 &= ~0x8000;
                }
            } else {
                part->angle -= 3.0f * PI / 180.0f;
                if (part->angle < 0.0f) {
                    part->state91 = 0;
                    GAME->flags118 &= ~0x8000;
                }
            }
            if (part->owner->side == 0) {
                GAME->flags118 &= ~0x100;
            }
            if (part->owner->side == 1) {
                GAME->flags118 &= ~0x80;
            }
        }
        break;
    }
}
