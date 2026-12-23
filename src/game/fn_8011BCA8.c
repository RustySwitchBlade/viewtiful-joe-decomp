/* Takes one object of kind entry->id per entry of a placement list, looks its model file up in the archive,
 * sets the fields its tags ask for and has fn_801A51B4 build it into the caller's buffer. Returns the
 * number of bytes used; negative when fn_801A51B4 failed.
 * Field names describe the accesses only.
 */
#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef f32 Matrix[3][4];

typedef struct {
    s16 x, y, z;
} ShortVec;

typedef struct {
    s16 x, y, z, unk6;
} ShortVec4;

typedef struct {
    u8 bytes[4];
} ByteQuad;

typedef struct {
    s16 count;
    s16 vectorOffset; /* of the ShortVec4 list, in words from the start of this one */
} PlacementList;

typedef struct {
    u16 value0;
    u16 id;
    u16 linkIndex; /* 0xFFFF: none */
    s16 unk6;
    ShortVec position60;
    ShortVec vector324;
} Placement;

typedef struct {
    u8 pad0[4];
    u16 count;
    u16 tags[13];
    u32 flags20;
} ModelFile;

typedef struct {
    u32 offset;
    u32 unk4;
    s32 id;
} ArchiveEntry;

typedef struct {
    u32 count;
    ArchiveEntry entries[1];
} Archive;

typedef struct {
    u8 pad0[8];
    void *textures;
} Model;

typedef struct {
    u8 pad0[0x60];
    Vec position60;
    Vec rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0xC8 - 0x90];
    Model *modelC8;
    u8 padCC[0x10C - 0xCC];
    void *texObjs10C;
    s32 count110;
    u8 pad114[0x160 - 0x114];
    void *value160;
    void *table164;
    u8 pad168[0x170 - 0x168];
    ModelFile *file170;
    u8 pad174[0x19C - 0x174];
    Vec vector19C;
    u8 pad1A8[0x250 - 0x1A8];
    u32 link250;
    void *matrix254;
    u8 pad258[0x274 - 0x258];
    ByteQuad value274;
    ByteQuad value278;
    u8 pad27C[0x2C1 - 0x27C];
    u8 value2C1;
    u8 pad2C2[0x2C8 - 0x2C2];
    s16 value2C8;
    u8 pad2CA[0x340 - 0x2CA];
    f32 value340;
    u8 pad344[0x7A8 - 0x344];
    u32 flags7A8;
    f32 value7AC, value7B0, value7B4;
    u16 id7B8;
    u8 pad7BA[0x7BC - 0x7BA];
    f32 value7BC;
    f32 value7C0;
    u8 pad7C4[0x7C8 - 0x7C4];
} Object;

typedef struct {
    u8 pad0[0x60];
    Vec position60;
} Entity;

typedef struct {
    u8 pad0[0xC];
    Object *objects;
    u8 pad10[0x40 - 0x10];
    s32 objectCount;
    u8 pad44[0xA70 - 0x44];
    u32 flagsA70;
    u8 padA74[0xA8C - 0xA74];
    u32 flagsA8C;
    u8 padA90[0xA9C - 0xA90];
    u32 flagsA9C;
    u8 padAA0[0x19E8 - 0xAA0];
    Vec position19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    Vec position1AB8;
    u8 pad1AC4[0x1BF6 - 0x1AC4];
    u8 value1BF6;
    u8 pad1BF7[0x1DCC - 0x1BF7];
    Entity *entity1DCC;
    u8 pad1DD0[0x1DF8 - 0x1DD0];
    f32 value1DF8;
} Game;

typedef struct {
    u8 pad0[0xDC];
    u8 valueDC;
} Overlay;

extern Game *lbl_803381B0;
extern Overlay *lbl_80338248;

#define fabs(x) __builtin_fabs(x)

f32 sqrtf(f32);
void PSMTXMultVec(void *, Vec *, Vec *);
void PSMTXRotRad(Matrix, char, f32);
f32 PSVECDotProduct(Vec *, Vec *);
void PSVECSubtract(Vec *, Vec *, Vec *);
f32 fn_800DEFE4(Vec *, Vec *, Vec *, Vec *, s32);
f32 fn_800E90EC(const Vec *, const Vec *);
f32 fn_800E91BC(const Vec *, const Vec *);
f32 fn_800EA2D4(f32);
void fn_800EA3D0(Vec *, Vec *);
Object *fn_8019C8AC(u8, s32);
void fn_800EA618(void *, Object *, s32);
void fn_8019C964(Object *);
void fn_801A4B78(ModelFile *);
void fn_801A4BD8(void *);
s32 fn_801A51B4(Object *, u8 *, s32);
void fn_801A5484(void *, s32, void *, s32);
void fn_801A5A78(Object *);
void fn_801A8ABC(Object *, Vec *, Vec *);
f64 fn_801B527C(f64);
s32 fn_8011C75C(Object *);

s32 fn_8011BCA8(PlacementList *list, Archive *archive, void *table, u8 *buffer) {
    Vec vector324;
    Vec vector330;
    s32 i;
    s32 j;
    s32 used = 0;
    s32 loaded = 0;
    Placement *entry;
    ShortVec4 *vectors;
    ShortVec4 *vector;
    ArchiveEntry *entries;
    ModelFile *file;
    Object *object;

    fn_801A4BD8(table);
    entries = archive->entries;
    vectors = (ShortVec4 *)((s32 *)list + list->vectorOffset);
    entry = (Placement *)(list + 1);
    for (i = 0; i < list->count; i++, entry++) {
        for (j = 0; j < archive->count; j++) {
            if (entries[j].id == entry->id) break;
        }
        file = (ModelFile *)(entries[j].offset + (u32)archive);
        fn_801A4B78(file);
        vector = &vectors[j];
        object = fn_8019C8AC(entry->id, -1);
        object->position60.x = entry->position60.x;
        object->position60.y = entry->position60.y;
        object->position60.z = entry->position60.z;
        if (entry->linkIndex != 0xFFFF) fn_800EA618(&object->link250, &lbl_803381B0->objects[entry->linkIndex], -1);
        else fn_800EA618(&object->link250, 0, -3);
        fn_801A5A78(object);
        PSMTXMultVec(object->matrix254, &object->position60, &object->vector19C);
        for (j = 0; j < file->count; j++) {
            if ((file->tags[j] & 0x3F00) == 0x100) {
                object->flags7A8 |= 1;
                object->value7AC = (f32)(file->tags[j] >> 14) * 3.1415927f * 0.5f;
            }
            if ((file->tags[j] & 0x3F00) == 0x200) {
                object->flags7A8 |= 0x10;
                file->flags20 |= 1;
            }
            if ((file->tags[j] & 0x3F00) == 0x300) {
                object->flags8C |= 0x10;
                object->flags7A8 |= 0x20;
                object->value7B0 = 1600.0f;
                object->value7B4 = 1000.0f;
            }
            if ((file->tags[j] & 0x3F00) == 0x700) {
                object->flags8C |= 0x10;
                object->flags7A8 |= 2;
                object->value7AC = (f32)(file->tags[j] >> 14) * 3.1415927f * 0.5f;
            }
            if ((file->tags[j] & 0x3F00) == 0x1800) {
                object->flags8C |= 0x10;
                object->flags7A8 |= 4;
            }
            if ((file->tags[j] & 0x3F00) == 0x1200) {
                object->flags8C |= 0x10;
                object->value274.bytes[3] = file->tags[j];
            }
            if ((file->tags[j] & 0x3F00) == 0x500) {
                object->flags8C |= 0x10;
                object->flags7A8 |= 8;
            }
            if ((file->tags[j] & 0x3F00) == 0xE00) object->value2C8 = (file->tags[j] & 0xFF) * 1024 / 255 + 21;
            if ((file->tags[j] & 0x3F00) == 0xB00) {
                object->flags8C |= 0x10;
                object->flags7A8 |= 0x40;
                file->tags[j] = 3;
                object->value7C0 = 2.0f;
            }
            if ((file->tags[j] & 0x3F00) == 0x900) object->flags7A8 |= 0x80;
            if ((file->tags[j] & 0x3F00) == 0x800) {
                object->flags7A8 |= 0x100;
                object->flags8C |= 0x40;
            }
            if ((file->tags[j] & 0x3F00) == 0x400) object->flags7A8 |= 0x200;
        }
        object->value278 = object->value274;
        vector324.x = entry->vector324.x;
        vector324.y = entry->vector324.y;
        vector324.z = entry->vector324.z;
        vector330.x = vector->x;
        vector330.y = vector->y;
        vector330.z = vector->z;
        fn_801A8ABC(object, &vector324, &vector330);
        object->id7B8 = entry->id;
        object->file170 = file;
        object->table164 = table;
        object->value2C1 = 1;
        object->value160 = 0;
        used += (fn_801A51B4(object, buffer + used, 0) + 31) & ~31;
        if (used < 0) {
            fn_8019C964(object);
            break;
        }
        if (!loaded) {
            loaded = 1;
            fn_801A5484(object->texObjs10C, object->count110, object->modelC8->textures, 1);
        }
    }
    return used;
}

/* Steps game->value1DF8 by 0.02 towards 0 or 1, as flagsA8C says, then goes through the objects in use. The bits of
 * an object's flags7A8 select how the last byte of its value274 is set (a cosine, a distance or the dot product of
 * two directions) and whether it is turned to the direction between the game's two positions.
 */
void fn_8011C268(void) {
    Entity *entity = lbl_803381B0->entity1DCC;
    Object *object;
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Matrix matrix;
    s32 changed;
    s32 done;
    f32 distance;

    if (lbl_803381B0->flagsA8C & 0x8000000) {
        if (lbl_803381B0->value1DF8 > 1.1920929e-07f) lbl_803381B0->value1DF8 -= 0.02f;
    } else {
        if (lbl_803381B0->value1DF8 < 1.0f) lbl_803381B0->value1DF8 += 0.02f;
    }
    for (object = lbl_803381B0->objects; object < lbl_803381B0->objects + lbl_803381B0->objectCount; object++) {
        if ((object->flags8C & 3) == 3) {
            if (object->flags8C & 0x80) continue;
            changed = 0;
            done = 0;
            if ((lbl_803381B0->flagsA70 & 0x8000000) && (object->flags7A8 & 0x200)) {
                object->value274 = object->value278;
                object->flags8C |= 4;
                done = 1;
            }
            if (object->flags7A8 && !done) {
                if (object->flags7A8 & 0x40) {
                    object->value274 = object->value278;
                    object->value7BC += object->value7C0;
                    if (object->value7BC >= 360.0f) object->value7BC -= 360.0f;
                    object->value274.bytes[3] = (fn_801B527C(object->value7BC * 3.1415927f / 180.0f) + 1.0) * 254.0 * 0.5;
                }
                if (object->flags7A8 & 1) {
                    changed = 1;
                    object->rotation6C.y = fn_800E91BC(&lbl_803381B0->position1AB8, &lbl_803381B0->position19E8) - object->value7AC;
                    object->rotation6C.y = fn_800EA2D4(object->rotation6C.y);
                }
                if (object->flags7A8 & 8) {
                    if (!fn_8011C75C(object)) {
                        object->value274 = object->value278;
                        a = lbl_803381B0->position19E8;
                        b = entity->position60;
                        c = object->vector19C;
                        a.y = 0.0f;
                        b.y = 0.0f;
                        c.y = 0.0f;
                        distance = fn_800DEFE4(&c, &a, &b, &d, 2);
                        if (distance != -1.0f && distance < object->value340) {
                            object->value274.bytes[3] = distance / object->value340 * 224.0f + 32.0f;
                        } else {
                            object->value274.bytes[3] = 254;
                        }
                    }
                }
                if (object->flags7A8 & 0x20) {
                    object->value274 = object->value278;
                    object->flags8C |= 4;
                    distance = sqrtf(fn_800E90EC(&object->vector19C, &entity->position60));
                    if (distance < object->value7B0) {
                        object->flags8C |= 4;
                        object->value274.bytes[3] = (distance - object->value7B4) / (object->value7B0 - object->value7B4) * 254.0f;
                    }
                    if (distance < object->value7B4) {
                        object->value274.bytes[3] = 0;
                        object->flags8C &= ~4;
                    }
                }
                if (object->flags7A8 & 2) {
                    object->value274 = object->value278;
                    object->flags8C |= 4;
                    a.x = 0.0f;
                    a.y = 0.0f;
                    a.z = 1.0f;
                    PSMTXRotRad(matrix, 'y', object->value7AC);
                    PSMTXMultVec(matrix, &a, &a);
                    PSVECSubtract(&lbl_803381B0->position19E8, &lbl_803381B0->position1AB8, &b);
                    a.y = 0.0f;
                    b.y = 0.0f;
                    fn_800EA3D0(&a, &a);
                    fn_800EA3D0(&b, &b);
                    object->value274.bytes[3] = (f32)fabs(PSVECDotProduct(&b, &a)) * 254.0f;
                    if (object->value274.bytes[3] < 0x30) {
                        object->value274.bytes[3] = 0;
                        object->flags8C &= ~4;
                    }
                }
                if (object->flags7A8 & 4) {
                    object->value274 = object->value278;
                    object->flags8C |= 4;
                    distance = fabs(object->vector19C.y - lbl_803381B0->position19E8.y);
                    if (distance < 100.0f) {
                        object->value274.bytes[3] = distance * 254.0f / 100.0f;
                        if (object->value274.bytes[3] < 0x30) {
                            object->value274.bytes[3] = 0;
                            object->flags8C &= ~4;
                        }
                    }
                }
                if (object->flags7A8 & 0x80) fn_8011C75C(object);
            }
            if (changed) fn_801A5A78(object);
        }
    }
}

/* Restores the object's value274 from value278 and sets its flag 4, then clears the flag again or scales the last
 * byte of value274 by the game's value1DF8, as the game's state says. Returns 0 only when flag 0x8000000 of flagsA8C
 * and the two special cases before it don't apply. fn_8011C268 then sets the byte itself for bit 8 of flags7A8, but
 * ignores the result for bit 0x80.
 */
s32 fn_8011C75C(Object *object) {
    object->value274 = object->value278;
    object->flags8C |= 4;
    if (lbl_803381B0->flagsA9C & 0x1C00000) {
        /* Both arms are the same; the original tests valueDC and ignores the result. */
        if (lbl_80338248->valueDC != 0) {
            object->flags8C &= ~4;
        } else {
            object->flags8C &= ~4;
        }
        return 1;
    }
    if (lbl_803381B0->value1BF6 == 2) {
        object->flags8C &= ~4;
        return 1;
    }
    if (lbl_803381B0->flagsA8C & 0x8000000) {
        if (lbl_803381B0->value1DF8 > 1.1920929e-07f) {
            object->value274.bytes[3] = object->value278.bytes[3] * lbl_803381B0->value1DF8;
        } else {
            object->flags8C &= ~4;
        }
        return 1;
    }
    if (lbl_803381B0->value1DF8 < 1.0f) {
        object->value274.bytes[3] = object->value278.bytes[3] * lbl_803381B0->value1DF8;
        object->flags8C |= 4;
    }
    return 0;
}
