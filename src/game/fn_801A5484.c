#include "game.h"

/* One texture of a texture file, as the file stores it. */
typedef struct Texture {
    u16 height;
    u16 width;
    u32 format;
    void *image;
    u32 wrapS;
    u32 wrapT;
    u32 minFilter;
    u32 magFilter;
    f32 lodBias;
    u8 edgeLod;
    u8 minLod;
    u8 maxLod;
} Texture;
typedef struct Entry {
    Texture *texture;
    void *palette;
} Entry;
typedef struct TextureFile {
    u32 version;
    s16 unk4;
    s16 count;
    Entry *entries;
} TextureFile;
typedef struct TexObj { u32 words[8]; } TexObj;
Entry *TEXGet(TextureFile *, s32);
void GXInitTexObj(TexObj *, void *, u16, u16, u32, u32, u32, u8);
void GXInitTexObjLOD(TexObj *, u32, u32, f32, f32, f32, u8, u8, u32);

/* Sets up one GX texture object per texture of the file, at most `limit` of them unless
   `all` is set. */
void fn_801A5484(TexObj *objects, s32 limit, TextureFile *file, s32 all)
{
    s16 count = file->count;
    s32 i;
    if (all == 0 && count > limit) count = limit;
    for (i = 0; i < count; i++) {
        Entry *entry = TEXGet(file, i);
        GXInitTexObj(objects, entry->texture->image, entry->texture->width, entry->texture->height,
                     entry->texture->format, entry->texture->wrapS, entry->texture->wrapT, 0);
        GXInitTexObjLOD(objects, entry->texture->minFilter, entry->texture->magFilter,
                        entry->texture->minLod, entry->texture->maxLod, entry->texture->lodBias,
                        0, entry->texture->edgeLod, 0);
        objects++;
    }
}
