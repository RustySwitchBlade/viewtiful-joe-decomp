/* Player hit resolution: walks the frame's hit lists, applies the hits, spawns the effects. */
#include "game.h"

#define PI 3.14159274f

/* A collision/effect object; the player keeps four lists of sixteen pointers to them. */
typedef struct {
    u8 pad0[0x28];
    GameEntity *owner;    /* 0x28 */
    u8 pad2C[4];
    s32 value30;
    u8 pad34[4];
    u32 flags38;
    u8 pad3C[2];
    u8 value3E;
    s8 value3F;
    GameVec3 position;    /* 0x40 */
    u8 pad4C[0x5C - 0x4C];
    u32 flags5C;
    u8 pad60[0x98 - 0x60];
    f32 value98;
    f32 value9C;
    u8 padA0[0xD0 - 0xA0];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
    u8 pad110[0x238 - 0x110];
    f32 value238;
    u8 pad23C[0x258 - 0x23C];
    u8 link258[4];
} HitObj;

typedef struct {
    HitObj *a[16];    /* +0x00 (entity+0x5E8) */
    HitObj *b[16];    /* +0x40 */
    HitObj *c[16];    /* +0x80 */
    HitObj *d[16];    /* +0xC0 */
    s16 countA;       /* +0x100 */
    s16 countB;       /* +0x102 */
} HitList;

/* Entity words that game_entity.h does not name, as the hit resolution sees them. */
typedef struct {
    u8 pad0[0x90];
    u32 word90;
    u8 pad94[0x2C0 - 0x94];
    u8 value2C0;
    u8 pad2C1[0x5E8 - 0x2C1];
    HitList hits;              /* 0x5E8 */
    u8 pad6EC[0x795 - 0x6EC];
    u8 value795;
    u8 value796;
    u8 value797;
    u8 pad798[0x82C - 0x798];
    u32 flags82C;
    u8 pad830[0xFB0 - 0x830];
    GameEntity *hitOwnerFB0;
    u8 padFB4[0x10D6 - 0xFB4];
    u16 count10D6;
    f32 value10D8;
    u16 count10DC;
    u8 pad10DE[0x10E4 - 0x10DE];
    u8 flag10E4;
    u8 pad10E5;
    u8 count10E6;
    u8 pad10E7[0x111A - 0x10E7];
    s16 value111A;
    u8 pad111C[0x28F9 - 0x111C];
    u8 value28F9;
    u8 pad28FA[0x295E - 0x28FA];
    u8 count295E;
} HitWords;
#define HW(e) ((HitWords *)(e))

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xE4];
    s16 valueE4;
    u8 padE6[0xF0 - 0xE6];
    u8 difficultyF0;
    u8 padF1[0xA70 - 0xF1];
    u32 flagsA70;
    u8 padA74[0xAA4 - 0xA74];
    u32 flagsAA4;
    u8 padAA8[0x1EFA - 0xAA8];
    s8 value1EFA;
    u8 value1EFB;
    u8 pad1EFC[0x52430 - 0x1EFC];
    u16 timer52430;
    u8 pad52432[0x5244E - 0x52432];
    u8 value5244E;
} GameHitWords;
#define GW ((GameHitWords *)lbl_803381B0)

s32 fn_800FE1AC(GameEntity *, s32);
void fn_800FA450(GameEntity *, s32);
s32 fn_80129D10(s32, s32);
void fn_800FBCA4(GameEntity *);
void fn_800FAE18(GameEntity *);
s32 fn_800A29A8(GameEntity *, s32);
void fn_800F947C(s32, GameVec3 *, s32);
void fn_800A11F8(GameEntity *);
HitObj *fn_800C503C(s32, s32, u32, s32);
HitObj *fn_800C513C(s32, s32, GameVec3 *);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32, s32);
void fn_800EA618(void *, GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8EC(HitObj *, GameVec3 *);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_8018D940(GameEntity *, s32, s32);
void fn_800F9DD4(s32);

void fn_800FB054(GameEntity *e) {
    GameVec3 up;
    HitList *hits;
    HitObj *rec;
    HitObj *other;
    GameEntity *owner;
    GameEntity *last;
    HitObj *obj;
    u32 i;
    u32 flags2 = 0;
    s32 flash = 0;
    s32 result;
    s32 id;
    f32 scale;

    if (GW->timer52430 != 0) {
        GW->timer52430--;
    }
    fn_800FE1AC(e, 1);
    hits = &HW(e)->hits;
    if (hits->countA != 0) {
        s32 any = 0;
        s32 hit = 0;
        u32 flags = 0;
        s32 extra = 0;
        s32 kind = 0;

        HW(e)->value10D8 = 1.0f;
        for (i = 0; i < hits->countA; i++) {
            rec = hits->a[i];
            other = hits->b[i];
            if (!(rec->flags38 & 0x100000)) {
                if (GW->flagsAA4 & 0x40000000) {
                    kind = (rec->flags38 & 0x400) ? 2 : 1;
                }
                if (rec->flags38 & 0x10) {
                    flags |= 0x10;
                }
                if (rec->flags38 & 0x20) {
                    flags |= 0x20;
                }
                if (rec->flags38 & 0x400) {
                    if (GW->flagsAA4 & 0x8000000) {
                        extra = 1;
                    }
                    flags |= 0x400;
                }
                if (rec->flags38 & 0x100) {
                    flags |= 0x100;
                }
                if (rec->flags5C & 0x2000) {
                    flags2 |= 0x2000;
                }
                if (rec->flags5C & 0x4000) {
                    flags2 |= 0x4000;
                }
                hit = 1;
            } else if (!(rec->flags38 & 0x80000) || (other->flags38 & 0x40000)) {
                GameEntity *o = rec->owner;

                if (o != NULL) {
                    HW(o)->value2C0 = 1;
                    if (!(rec->flags38 & 0x4000)) {
                        o->mode15B = 1;
                    }
                    if (!(other->flags38 & 0x40000000)) {
                        HW(o)->value2C0 = 2;
                    }
                }
            }
            if (other->flags38 & 0x40000000) {
                extra = 0;
                kind = 0;
            }
        }

    if (hit) {
        e->mode15B = 1;
        HW(e)->value796 = 1;
        HW(e)->count10D6++;
        if (GW->flagsAA4 & 0x8000000) {
            HW(e)->count295E++;
            if (GW->difficultyF0 == 2) {
                HW(e)->count10DC++;
            } else if (GW->difficultyF0 == 1) {
                if (HW(e)->count295E > 1) {
                    HW(e)->count10DC++;
                }
            } else {
                if (HW(e)->count295E > 3) {
                    HW(e)->count10DC++;
                }
            }
        }
        fn_800FA450(e, kind + extra);
        if ((flags2 & 0x6000) == 0x6000) {
            fn_800FA450(e, 2);
        }
        if ((GW->flagsAA4 & 0x8000000) && HW(e)->flag10E4 != 0 && !(e->flags174 & 0x80) && e->state95 != 2) {
            HW(e)->count10E6++;
            if (e->value110C > 0) {
                if (HW(e)->count10E6 > 3) {
                    HW(e)->count10E6 = 0;
                    e->value110C += 200;
                }
            } else {
                if (HW(e)->count10E6 > 9) {
                    HW(e)->count10E6 = 0;
                    e->value110C = 4800;
                    fn_80129D10(0, 0x42);
                    if (e->handle7FC == NULL) {
                        e->handle7FC = (void *)fn_80129D10(0, 0x47);
                        fn_800FBCA4(e);
                    }
                }
            }
        } else {
            HW(e)->count10E6 = 0;
        }
        if (HW(e)->count10DC != 0 && (GW->flagsAA4 & 0x8000000) && (flags & 0x30)) {
            if (GW->difficultyF0 == 2) {
                fn_800FAE18(e);
            } else if (GW->difficultyF0 == 1) {
                if (HW(e)->count295E > 1) {
                    fn_800FAE18(e);
                }
            } else {
                if (HW(e)->count295E > 3) {
                    fn_800FAE18(e);
                }
            }
        }
        if (flags & 0x20) {
            if (GW->value1EFB == 0x80) {
                flash = 1;
            }
            GW->value1EFB = 0xFF;
        } else if (flags & 0x10) {
            if (GW->value1EFB == 0xFF) {
                flash = 1;
            }
            GW->value1EFB = 0x80;
        }
    }

    last = NULL;
    for (i = 0; i < hits->countA; i++) {
        rec = hits->a[i];
        other = hits->b[i];
        owner = other->owner;
        if (owner == NULL) {
            continue;
        }
        if (owner->state97 != 3) {
            continue;
        }
        if (!(rec->flags38 & 0x20000000)) {
            HW(owner)->flags82C |= 0x80000000;
        }
        if (last == owner) {
            continue;
        }
        result = fn_800A29A8(owner, 0);
        last = owner;
        if (result == 0) {
            any = 1;
            if ((rec->flags38 & 0x100000) && rec->owner != NULL) {
                HW(rec->owner)->value2C0 = 3;
            }
        } else if (flash != 0 && !(GW->flagsA70 & 0x8000000) && !(other->flags38 & 0x40000000) && !(owner->flags8C & 0x100000)) {
            if (GW->flagsAA4 & 0x49000000) {
                GW->value1EFA++;
                if (GW->value1EFA > 20) {
                    GW->value1EFA = 0;
                }
                if (GW->value1EFA == 10) {
                    fn_800F947C(0, &owner->transform.position, 4);
                } else if (GW->value1EFA == 20) {
                    fn_800F947C(0, &owner->transform.position, 6);
                } else {
                    fn_800F947C(0, &owner->transform.position, 3);
                }
            } else {
                fn_800A11F8(owner);
            }
        }
        if (GW->value5244E != 0) {
            id = 0x109;
            scale = 1.0f;
        } else {
            id = 0x107;
            scale = 1.2f;
        }
        if (rec->value30 != -1 && rec->value30 != -2) {
            if (rec->value3E == 30 || rec->value3E == 31) {
                obj = fn_800C513C(id, 1, &rec->position);
            } else {
                obj = fn_800C503C(id, 1, e->value84, rec->value30);
            }
        } else {
            if (rec->value3E == 0xFF) {
                obj = fn_800C513C(id, 1, &rec->position);
            } else if (other->value30 != -1 && other->value30 != -2) {
                obj = fn_800C503C(id, 1, other->owner->value84, other->value30);
                if (obj != NULL) {
                    obj->position.y = 10.0f;
                }
            } else {
                up.x = 0.0f;
                up.y = 10.0f;
                up.z = 0.0f;
                fn_800067D0(e->group794, owner->flags8C & 0x80000, &other->owner->transform.position, &other->owner->transform.rotation, &up, &up, 0, 0);
                obj = fn_800C513C(id, 1, &up);
            }
        }
        if (obj != NULL) {
            obj->flagsD0 |= 0x2008;
            obj->value98 = scale;
            obj->value238 = 40.0f;
            fn_800EA618(obj->link258, other->owner, 0);
            if (owner->transform.rotation.y >= PI / 2) {
                obj->flagsD0 |= 4;
            }
        }
        if (!(rec->flags38 & 0x4000)) {
            owner->mode15B = (result != 0) ? 2 : 1;
            GW->timer52430 = 4;
        } else {
            owner->mode15B = 0;
        }
    }

    if (hit && e->state95 != 2 && !(flags & 0x400) && !(GW->flagsAA4 & 0x40000000) && any != 0) {
        fn_800FE8C0(e, 1, 0xB);
    }
    }

    if ((GW->flagsA70 & 0x08000010) != 0x08000000 && e->state830 != 0xFF && e->state830 == 0 &&
        (!(e->flags7A8 & 0x10000000) || HW(e)->value111A <= 0) && hits->countB != 0) {
        HitObj *cur;
        GameEntity *o;
        u32 flagsB = 0;

        for (i = 0; i < hits->countB; i++) {
            cur = hits->d[i];
            if (cur->flags5C & 4) {
                flagsB |= 4;
            }
            if (cur->flags5C & 0x10) {
                flagsB |= 0x10;
            }
            if (cur->flags5C & 0x20) {
                flagsB |= 0x20;
            }
            if (cur->flags5C & 0x40) {
                flagsB |= 0x40;
            }
            o = cur->owner;
            if (o != NULL) {
                HW(o)->value796 = 1;
                o->mode15B = 1;
            }
        }
        obj = hits->d[0];
        HW(e)->hitOwnerFB0 = NULL;
        if (obj->flags38 & 0xC00000) {
            o = obj->owner;
            if (o != NULL) {
                HW(e)->hitOwnerFB0 = o;
            }
        }
        fn_800FE8EC(obj, &e->target820);
        if ((GW->flagsAA4 & 0x40000000) && !(flagsB & 4)) {
            cur = hits->d[0];
            if (e->state95 != 2) {
                if (cur->flags38 & 0x8000000) {
                    fn_800FE8D8(e, 1, 0x15, 0, 1);
                } else {
                    fn_800FE8C0(e, 1, 0x15);
                }
            } else {
                fn_800FE8C0(e, 1, 0x1B);
            }
            fn_800FA450(e, 2);
            HW(e)->hitOwnerFB0 = NULL;
            for (i = 0; i < hits->countB; i++) {
                cur = hits->d[i];
                o = cur->owner;
                if (o != NULL) {
                    HW(o)->value797 = 1;
                    o->mode15B = 0;
                }
            }
        } else {
            cur = hits->d[0];
            if (!(cur->flags38 & 0x1000000)) {
                HitList *ownerHits;

                if (cur->flags38 & 0x2000000) {
                    fn_8018D940(e, 0, 0);
                } else if (cur->flags5C & 0x80) {
                    fn_8018D940(e, 0, 1);
                } else {
                    e->flags7A8 &= ~0x200;
                }
                if (cur->flags38 & 0x200000) {
                    fn_80129D10(0, 0x50);
                } else if (cur->flags38 & 0x80000000) {
                    fn_80129D10(0, 0x6E);
                } else if (cur->flags38 & 0x800) {
                    fn_80129D10(0, 0x36);
                } else {
                    fn_80129D10(0, 0x35);
                }
                HW(e)->value28F9 = 0;
                if (!(cur->flags38 & 0x400000)) {
                    fn_800F9DD4(cur->value3F * 10);
                }
                GW->timer52430 = 8;
                e->state830 = 0x80;
                e->mode15B = 2;
                ownerHits = &HW(cur->owner)->hits;
                if (cur->flags38 & 0x800000) {
                    fn_800FE8C0(e, 2, 5);
                } else if ((cur->flags38 & 0x400000) && ownerHits->countB == 0) {
                    fn_800FE8C0(e, 2, 3);
                } else if (flagsB & 0x40) {
                    fn_800FE8C0(e, 2, 2);
                } else if (flagsB & 0x30) {
                    if ((HW(e)->word90 & 0xFFFF0000) == 0x02060000) {
                        fn_800FE8C0(e, 2, 7);
                    } else {
                        fn_800FE8C0(e, 2, 6);
                    }
                } else if (cur->flags38 & 0x800) {
                    fn_800FE8C0(e, 2, 2);
                } else if (cur->flags5C & 0x100) {
                    if (e->state7E7 != 0) {
                        fn_800FE8C0(e, 2, 1);
                    } else {
                        fn_800FE8C0(e, 2, 0);
                    }
                } else {
                    fn_800FE8C0(e, 2, 2);
                }
                if (cur->flags38 & 0x4000) {
                    GW->timer52430 = 0;
                    e->state830 = 0;
                    e->mode15B = 0;
                }
                obj = hits->c[0];
                if (obj->value3E == 6) {
                    i = 0x13;
                } else if (obj->value3E == 7) {
                    i = 0x10;
                } else if (obj->value3E == 4) {
                    i = 4;
                } else {
                    i = 1;
                }
                if (GW->value5244E > 1) {
                    obj = fn_800C503C(0x106, 1, e->value84, i);
                } else {
                    obj = fn_800C503C(0x101, 1, e->value84, i);
                }
                if (obj != NULL) {
                    obj->flagsD0 |= 8;
                    obj->flags10C = 0x1040100;
                    obj->value9C = 0.1f;
                    if (e->angle2EC == PI) {
                        obj->flagsD0 |= 0xC;
                    }
                }
                if (e->state95 == 2) {
                    fn_800FE8C0(e, 2, 4);
                }
                if (GW->valueE4 <= 0) {
                    fn_800FE8C0(e, 3, 0);
                }
            }
        }
    }
}
