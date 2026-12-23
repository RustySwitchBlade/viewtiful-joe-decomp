#include "game.h"
typedef struct ParticleFade {
    u8 pad0[0x4];
    f32 step;
    f32 limit;
    u8 padC[0x4];
    s8 count;
    u8 pad11[0x3];
    u8 mode;
} ParticleFade;
typedef struct Particle {
    u8 pad0[0x5C];
    f32 v5C;
    u8 pad60[0x38];
    f32 v98;
    u8 pad9C[0xC];
    f32 vA8;
    f32 vAC;
    f32 vB0;
    u8 padB4[0x60];
    ParticleFade fade;
} Particle;
/* Steps v98 or the triple vA8/vAC/vB0 towards a limit, as selected by fade.mode. Modes 5 to 9 also raise fade.count
   and zero v5C once it passes 9; mode 5 does only that, then sets mode 0. */
void fn_800D27F0(Particle *o) {
    ParticleFade *fade = &o->fade;
    switch (fade->mode) {
    case 0:
        break;
    case 1:
        o->v98 += 0.03f;
        if (o->v98 > 1.0f) {
            o->v98 = 1.0f;
        }
        break;
    case 2:
        o->vA8 += 32.0f;
        if (o->vA8 > 255.0f) {
            o->vA8 = 255.0f;
        }
        o->vAC += 32.0f;
        if (o->vAC > 255.0f) {
            o->vAC = 255.0f;
        }
        o->vB0 += 32.0f;
        if (o->vB0 > 255.0f) {
            o->vB0 = 255.0f;
        }
        break;
    case 3:
        o->v98 -= 0.03f;
        if (o->v98 < 0.7f) {
            o->v98 = 0.7f;
        }
        break;
    case 4:
        o->vA8 -= 24.0f;
        if (o->vA8 < 72.0f) {
            o->vA8 = 72.0f;
        }
        o->vAC -= 24.0f;
        if (o->vAC < 72.0f) {
            o->vAC = 72.0f;
        }
        o->vB0 -= 24.0f;
        if (o->vB0 < 72.0f) {
            o->vB0 = 72.0f;
        }
        break;
    case 5:
        if (++fade->count > 9) {
            o->v5C = 0.0f;
            fade->mode = 0;
        }
        break;
    case 6:
        o->vA8 -= 24.0f;
        if (o->vA8 < 72.0f) {
            o->vA8 = 72.0f;
        }
        o->vAC -= 24.0f;
        if (o->vAC < 72.0f) {
            o->vAC = 72.0f;
        }
        o->vB0 -= 24.0f;
        if (o->vB0 < 72.0f) {
            o->vB0 = 72.0f;
        }
        if (o->vA8 <= 72.0f && o->vAC <= 72.0f && o->vB0 <= 72.0f) {
            fade->mode = 5;
        }
        if (++fade->count > 9) {
            o->v5C = 0.0f;
        }
        break;
    case 7:
        o->v98 -= 0.03f;
        if (o->v98 < 0.7f) {
            o->v98 = 0.7f;
            fade->mode = 5;
        }
        if (++fade->count > 9) {
            o->v5C = 0.0f;
        }
        break;
    case 8:
        o->vA8 += 32.0f;
        if (o->vA8 > 255.0f) {
            o->vA8 = 255.0f;
        }
        o->vAC += 32.0f;
        if (o->vAC > 255.0f) {
            o->vAC = 255.0f;
        }
        o->vB0 += 32.0f;
        if (o->vB0 > 255.0f) {
            o->vB0 = 255.0f;
        }
        if (o->vA8 >= 255.0f && o->vAC >= 255.0f && o->vB0 >= 255.0f) {
            fade->mode = 5;
        }
        if (++fade->count > 9) {
            o->v5C = 0.0f;
        }
        break;
    case 9:
        o->v98 += 0.03f;
        if (o->v98 > 1.0f) {
            o->v98 = 1.0f;
            fade->mode = 5;
        }
        if (++fade->count > 9) {
            o->v5C = 0.0f;
        }
        break;
    case 10:
        o->v98 += fade->step;
        if (o->v98 > fade->limit) {
            o->v98 = fade->limit;
            fade->mode = 0;
        }
        break;
    case 11:
        o->v98 -= fade->step;
        if (o->v98 < fade->limit) {
            o->v98 = fade->limit;
            fade->mode = 0;
        }
        break;
    }
}
