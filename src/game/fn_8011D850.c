/* Item-selection controller. Field names describe observed accesses; actor and
 * item identities are not yet established. The two inline ID selectors retain
 * wider locals so ProDG reproduces the original byte masks and register updates.
 */
#include "types.h"
typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    u32 pad;
    f32 speed, scale;
    u8 rest[8];
    u8 mode;
} Anim;
typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x91];
    u8 state91, state92, state93;
    u8 pad94[4];
    f32 scale98;
    u8 pad9C[0xA8-0x9C];
    f32 red, green, blue;
    u8 padB4[0xCC-0xB4];
    u8 selection, valueCD, valueCE;
    u8 padCF;
    u32 flags;
    u8 padD4[3];
    u8 modeD7;
    u8 padD8[0x10B-0xD8];
    u8 order;
    u8 pad10C[0x114-0x10C];
    Anim anim114;
    u8 pad12C[0x158-0x12C];
    Obj *parts[32];
    u8 pad1D8[0x226-0x1D8];
    u16 value226;
};
typedef struct {
    u8 type, pad;
    u16 h2, id, h6, h8, hA, hC, hE;
} Item;
typedef struct {
    u8 pad0[0xE6];
    s16 count;
    u8 padE8[6];
    u8 levelEE, levelEF, modeF0, padF1;
    u16 countF2;
    u32 flagsF4;
    u8 padF8[4];
    s16 countFC, countFE;
} Work;
typedef struct {
    u8 pad[0x18];
    u32 pressed;
} Input;
typedef struct {
    u8 pad[0xFB8];
    Obj *parts[32];
    u8 rest[0x28E8-0x1038];
    u32 busy;
} Player;
extern Work *lbl_803381B0;
extern Input lbl_8026E940;
extern Player lbl_802C6280;
extern Item lbl_802D93B8[];
extern Obj *lbl_802D9380[], *lbl_802D939C[];
typedef struct {
    u8 pad[0xA8];
    u16 a, b, c, d, e, f;
} Initial;
extern const Initial lbl_80204EC8;
extern u16 lbl_80204F72[], lbl_802D945C[];
extern Obj *fn_800C5228(s32, s32, Vec*, s32);
extern void fn_800C5430(u16);
extern void fn_800F93F8(s32);
extern void fn_8011EF08(Obj*);
extern void fn_8011F3CC(Obj*, s32, s32);
extern void fn_8011F7FC(Player*);
extern s32 fn_8011FADC(Obj*);
extern s32 fn_80129D10(s32, s32);
extern void fn_8019CAC0(Obj*);
extern f32 sinf(f32);
#define W lbl_803381B0

static inline void update10(u16 n) {
    if ((u8)n!=0) {
        if ((u8)n==7)lbl_802D93B8[10].id=0x19D;
        else if ((u8)n==8)lbl_802D93B8[10].id=0x2F;
        else if ((u8)n==9)lbl_802D93B8[10].id=0x30;
        else {
            n=(u8)n+0x196;
            lbl_802D93B8[10].id=n;
        }
    } else lbl_802D93B8[10].id=22;
}

static inline void update12(u16 n) {
    if ((u8)n!=0) {
        if ((u8)n>3)lbl_802D93B8[12].id=0x1A1;
        else {
            n=(u8)n+0x19D;
            lbl_802D93B8[12].id=n;
        }
    } else lbl_802D93B8[12].id=0x3F;
}

void fn_8011D850(Obj *self) {
    Vec pos;
    Obj *piece;
    s32 zero;
    Input *input=&lbl_8026E940;
    Player *player=&lbl_802C6280;
    switch (self->state92) {
        case 0:
        piece=self->parts[4];
        if (piece) {
            piece->order=0;
            piece->blue=168.0f;
            piece->green=168.0f;
            piece->red=168.0f;
        }
        fn_8011F3CC(self, self->selection, 1);
        self->state93=1;
        pos.x=264.0f;
        pos.y=400.0f;
        pos.z=0.0f;
        piece=fn_800C5228(0x41, 0x32, &pos, 11);
        if (piece) {
            piece->flags|=0x2000;
            if (self->state93) {
                piece->modeD7=1;
                piece->blue=100.0f;
                piece->green=100.0f;
                piece->red=100.0f;
                *(u8*)((u8*)piece+0x24D)=1;
            }
            piece->order=0;
        }
        self->parts[1]=piece;
        pos.x=358.0f;
        pos.y=400.0f;
        pos.z=0.0f;
        piece=fn_800C5228(0x42, 0x32, &pos, 11);
        if (piece) {
            piece->flags|=0x2000;
            if (!self->state93) {
                piece->modeD7=1;
                piece->blue=100.0f;
                piece->green=100.0f;
                piece->red=100.0f;
                *(u8*)((u8*)piece+0x24D)=1;
            }
            piece->order=0;
        }
        self->parts[2]=piece;
        self->state92++;
        case 1:
        if (input->pressed&0x100) {
            if (!self->state93) {
                if (fn_8011FADC(self)) {
                    fn_80129D10(1, 5);
                    self->state92++;
                }
                else {
                    fn_80129D10(1, 6);
                    self->state92=4;
                }
                break;
            }
            goto cancel;
        } else if (input->pressed&0x200) {
            cancel:
            fn_80129D10(1, 4);
            piece=self->parts[4];
            self->state91=0;
            self->state92=0;
            self->state93=0;
            if (piece) {
                piece->order=16;
                piece->blue=255.0f;
                piece->green=255.0f;
                piece->red=255.0f;
            }
             {
                u32 n=self->selection;
                if (n>6)n=6;
                n+=5;
                piece=self->parts[n];
            }
            if (piece) piece->scale98=1.0f;
            fn_8011F3CC(self, self->selection, 0);
            piece=self->parts[1];
            if (piece)fn_8019CAC0(piece);
            piece=self->parts[2];
            zero=0;
            self->parts[1]=(Obj*)zero;
            if (piece)fn_8019CAC0(piece);
            goto clear_second;
        }
        if (input->pressed&0x30003) {
            fn_80129D10(1, 3);
            piece=self->parts[1];
            if (piece)fn_8019CAC0(piece);
            piece=self->parts[2];
            if (piece)fn_8019CAC0(piece);
            self->state93^=1;
            self->blue=0.0f;
            pos.x=264.0f;
            pos.y=400.0f;
            pos.z=0.0f;
            piece=fn_800C5228(0x41, 0x32, &pos, 11);
            if (piece) {
                piece->flags|=0x2000;
                if (self->state93) {
                    piece->modeD7=1;
                    piece->blue=100.0f;
                    piece->green=100.0f;
                    piece->red=100.0f;
                    *(u8*)((u8*)piece+0x24D)=1;
                }
                piece->order=0;
            }
            self->parts[1]=piece;
            pos.x=358.0f;
            pos.y=400.0f;
            pos.z=0.0f;
            piece=fn_800C5228(0x42, 0x32, &pos, 11);
            if (piece) {
                piece->flags|=0x2000;
                if (!self->state93) {
                    piece->modeD7=1;
                    piece->blue=100.0f;
                    piece->green=100.0f;
                    piece->red=100.0f;
                    *(u8*)((u8*)piece+0x24D)=1;
                }
                piece->order=0;
            }
            self->parts[2]=piece;
        }
        if (!self->state93) {
            piece=self->parts[1];
            if (piece) {
                self->blue+=0.2f;
                while(self->blue>=3.1415927410125732f)self->blue-=6.2831854820251465f;
                while(self->blue<=-3.1415927410125732f)self->blue+=6.2831854820251465f;
                piece->scale98+=sinf(self->blue)*0.01f;
            }
        } else {
            piece=self->parts[2];
            if (piece) {
                self->blue+=0.2f;
                while(self->blue>=3.1415927410125732f)self->blue-=6.2831854820251465f;
                while(self->blue<=-3.1415927410125732f)self->blue+=6.2831854820251465f;
                piece->scale98+=sinf(self->blue)*0.01f;
            }
        }
        break;
        case 2:
        {
            u32 kind=lbl_802D93B8[self->selection].type;
            switch (kind) {
                case 0:
                fn_800F93F8(1);
                break;
                case 1:
                W->countFE+=10;
                W->flagsF4|=0x2000;
                if (W->countFE>99)W->countFE=99;
                break;
                case 2:
                W->countFC+=10;
                W->flagsF4|=8;
                if (W->countFC>99)W->countFC=99;
                break;
                case 3:
                fn_800C5430(lbl_802D93B8[3].id);
                lbl_802D93B8[3].id=27;
                W->flagsF4|=0x10;
                break;
                case 4:
                fn_800C5430(lbl_802D93B8[4].id);
                lbl_802D93B8[4].id=30;
                W->flagsF4|=0x200;
                break;
                case 5:
                fn_800C5430(lbl_802D93B8[5].id);
                lbl_802D93B8[5].id=31;
                W->flagsF4|=0x80;
                break;
                case 6:
                break;
                case 7:
                fn_800C5430(lbl_802D93B8[7].id);
                lbl_802D93B8[7].id=33;
                W->flagsF4|=0x400;
                break;
                case 8:
                fn_800C5430(lbl_802D93B8[8].id);
                lbl_802D93B8[8].id=34;
                W->flagsF4|=0x800;
                break;
                case 9:
                fn_800C5430(lbl_802D93B8[9].id);
                lbl_802D93B8[9].id=37;
                W->flagsF4|=0x1000;
                break;
                case 10:
                {
                    pos.x=(f32)(W->count*28+90);
                    pos.y=24.0f;
                    pos.z=0.0f;
                    piece=fn_800C5228(0xD6, 0x32, &pos, 9);
                    if (piece) {
                        piece->order=0;
                        piece->flags|=0x2000;
                        piece->modeD7=2;
                        *(u8*)((u8*)piece+0x24D)=2;
                    }
                    player->parts[W->count+16]=piece;
                    W->count++;
                    fn_800F93F8(15);
                    fn_800C5430(lbl_802D93B8[10].id);
                    W->levelEE++;
                    if (W->levelEE>9)W->levelEE=9;
                    update10(W->levelEE);
                    if (W->count>14)lbl_802D945C[0]=0x26;
                    break;
                }
                case 11:
                fn_800C5430(lbl_802D93B8[11].id);
                lbl_802D93B8[11].id=39;
                W->flagsF4|=0x4000;
                break;
                case 12:
                {
                    W->countF2++;
                    fn_8011F7FC(player);
                    fn_800C5430(lbl_802D93B8[12].id);
                    W->levelEF++;
                    if (W->levelEF>4)W->levelEF=4;
                    update12(W->levelEF);
                    break;
                }
                case 13:
                W->modeF0=1;
                fn_800C5430(lbl_802D93B8[6].id);
                lbl_802D93B8[6].id=lbl_80204F72[0];
                break;
                case 14:
                W->modeF0=2;
                fn_800C5430(lbl_802D93B8[6].id);
                lbl_802D93B8[6].id=32;
                break;
            }
            fn_8011EF08(self);
            fn_8011F3CC(self, self->selection, 2);
            if (kind==13) {
                lbl_802D93B8[6].type=14;
                lbl_802D93B8[6].h2=lbl_80204EC8.a;
                lbl_802D93B8[6].id=lbl_80204EC8.b;
                lbl_802D93B8[6].h6=lbl_80204EC8.c;
                lbl_802D93B8[6].h8=lbl_80204EC8.d;
                lbl_802D93B8[6].hA=lbl_80204EC8.e;
                lbl_802D93B8[6].hC=lbl_80204EC8.f;
            }
            goto cleanup;
        }
        case 3:
        if (player->busy)break;
        if (!self->state93) {
            pos.x=308.0f;
            pos.y=414.0f;
            pos.z=0.0f;
            piece=fn_800C5228(0x1D3, 0x32, &pos, 11);
            if (piece) {
                Anim *anim=(Anim*)((u8*)piece+0x114);
                anim->mode=10;
                anim->speed=0.15f;
                anim->scale=1.0f;
                piece->scale98=0.3f;
                piece->flags|=0x2000;
            }
            self->state93++;
        }
        if (input->pressed&0x300) {
            fn_80129D10(1, 4);
            fn_800C5430(0x1D3);
            piece=self->parts[4];
            self->state91=0;
            self->state92=0;
            self->state93=0;
            if (piece) {
                piece->order=16;
                piece->blue=255.0f;
                piece->green=255.0f;
                piece->red=255.0f;
            }
             {
                u32 n=self->selection;
                if (n>6)n=6;
                n+=5;
                piece=self->parts[n];
            }
            if (piece)piece->scale98=1.0f;
            fn_8011F3CC(self, self->selection, 0);
        }
        break;
        case 4:
        case 5:case 6:     if (self->state92==4)fn_8011F3CC(self, self->selection, 3);
        else if (self->state92==5)fn_8011F3CC(self, self->selection, 4);
        else fn_8011F3CC(self, self->selection, 5);
        cleanup:
        piece=self->parts[1];
        if (piece)fn_8019CAC0(piece);
        piece=self->parts[2];
        zero=0;
        self->parts[1]=(Obj*)zero;
        if (piece)fn_8019CAC0(piece);
        self->state92=3;
        self->state93=zero;
        clear_second:
        self->parts[2]=(Obj*)zero;
        break;
    }
}

void fn_8011E478(void) {
}

/* Calls fn_800C5430 for three ids of every item up to the first one with id 0xFFFF, then creates three
 * columns of seven pieces with fn_800C5228, one per item, from item selection - 6 on (valueCD - 6 if selection
 * is 0xFF; item 0 if that is negative). The pieces in the selection's row (6 if it is above 6) and in
 * row valueCE get other colours, scales and modes; with a selection, a valueCE above 5 but below it counts as 5.
 */
void fn_8011E47C(Obj *self) {
    Vec pos;
    Obj *piece;
    u32 i;
    s32 item = 0;

    for (i = 0; lbl_802D93B8[i].id != 0xFFFF; i++) {
        fn_800C5430(lbl_802D93B8[i].h2);
        fn_800C5430(lbl_802D93B8[i].id);
        fn_800C5430(lbl_802D93B8[i].hC);
    }
    if (self->selection == 0xFF) {
        if (self->valueCD > 6) item = self->valueCD - 6;
        pos.z = 0.0f;
        for (i = 0; i <= 6; item++, i++) {
            pos.x = 162.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[item].hC, 0x32, &pos, 0x11);
            if (piece) piece->flags |= 0x2000;
            lbl_802D939C[i] = piece;
            pos.x = 96.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[item].id, 0x32, &pos, 0x12);
            if (piece) {
                Anim *anim = &piece->anim114;
                piece->flags |= 0x2000;
                if (self->valueCE == i) {
                    piece->red = piece->green = piece->blue = 255.0f;
                    anim->mode = 4;
                } else {
                    piece->red = piece->green = piece->blue = 72.0f;
                }
            }
            self->parts[5 + i] = piece;
            pos.x = 60.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[item].h2, 0x32, &pos, 0x10);
            if (piece) {
                Anim *anim = &piece->anim114;
                piece->flags |= 0x2000;
                piece->red = piece->green = piece->blue = 72.0f;
                if (self->valueCE == i) {
                    piece->scale98 = 1.0f;
                    anim->mode = 3;
                } else {
                    piece->scale98 = 0.7f;
                }
            }
            lbl_802D9380[i] = piece;
        }
    } else {
        if (self->selection > 6) item = self->selection - 6;
        pos.z = 0.0f;
        for (i = 0; i <= 6; item++, i++) {
            pos.x = 162.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[item].hC, 0x32, &pos, 0x11);
            if (piece) piece->flags |= 0x2000;
            lbl_802D939C[i] = piece;
            pos.x = 96.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[item].id, 0x32, &pos, 0x12);
            if (piece) {
                Anim *anim = &piece->anim114;
                u32 selected;
                piece->flags |= 0x2000;
                selected = self->selection;
                if (selected > 6) selected = 6;
                piece->red = piece->green = piece->blue = 72.0f;
                if (selected == i) {
                    anim->mode = 2;
                } else {
                    u32 n = self->valueCE;
                    if (n != 0xFF) {
                        if (n <= 5 && n == i) {
                            piece->red = piece->green = piece->blue = 255.0f;
                            anim->mode = 4;
                        } else if (n < self->selection) {
                            if (n > 5) n = 5;
                            if (n == i) {
                                piece->red = piece->green = piece->blue = 255.0f;
                                anim->mode = 4;
                            }
                        } else if (n == 6 && n == i) {
                            piece->red = piece->green = piece->blue = 255.0f;
                            anim->mode = 4;
                        }
                    }
                }
            }
            self->parts[5 + i] = piece;
            pos.x = 60.0f;
            pos.y = i * 30 + 76;
            piece = fn_800C5228(lbl_802D93B8[item].h2, 0x32, &pos, 0xF);
            if (piece) {
                Anim *anim = &piece->anim114;
                u32 selected;
                piece->flags |= 0x2000;
                selected = self->selection;
                if (selected > 6) selected = 6;
                if (selected != i) {
                    u32 n;
                    piece->value226++;
                    piece->scale98 = 0.7f;
                    piece->red = piece->green = piece->blue = 72.0f;
                    n = self->valueCE;
                    if (n != 0xFF) {
                        if (n <= 5 && n == i) {
                            piece->scale98 = 1.0f;
                            anim->mode = 3;
                        } else if (n < self->selection) {
                            if (n > 5) n = 5;
                            if (n == i) {
                                piece->scale98 = 1.0f;
                                anim->mode = 3;
                            }
                        } else if (n == 6 && n == i) {
                            piece->scale98 = 1.0f;
                            anim->mode = 3;
                        }
                    }
                } else {
                    anim->mode = 1;
                    piece->scale98 = 0.7f;
                }
            }
            lbl_802D9380[i] = piece;
        }
    }
    fn_8011F3CC(self, self->selection, 0);
}
