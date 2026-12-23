/* Sets up two lights and the colour channels 4 (GX_COLOR0A0) and 5 (GX_COLOR1A1) they light. */
#include "game.h"

typedef struct Color {
    u8 r, g, b, a;
} Color;

typedef struct LightObj {
    u32 words[16];
} LightObj;

/* The three colours of one channel. */
typedef struct ChannelColors {
    Color ambient;
    Color material;
    Color light;
} ChannelColors;

/* The words of a drawn entity that this function reads. */
typedef struct DrawEntity {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x250 - 0x90];
    struct DrawEntity *owner250;
    u8 pad254[0x274 - 0x254];
    Color color274;
} DrawEntity;

typedef struct LightRecord {
    u8 pad0[0x24];
    Color color24;
} LightRecord;

typedef struct GameLightWords {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xA9C - 0xA74];
    u32 flagsA9C;
    u8 padAA0[0x1DD0 - 0xAA0];
    Color color1DD0;
} GameLightWords;
#define GLW ((GameLightWords *)lbl_803381B0)

void fn_800E0830(DrawEntity *, LightRecord *, GameVec3 *);
void fn_800E09D8(DrawEntity *, GameVec3 *, GameVec3 *, GameVec3 *);
void GXSetChanAmbColor(s32, Color);
void GXSetChanMatColor(s32, Color);
void GXInitLightColor(LightObj *, Color);
void GXInitLightDir(LightObj *, f32, f32, f32);
void GXInitLightAttn(LightObj *, f32, f32, f32, f32, f32, f32);
void GXInitLightPos(LightObj *, f32, f32, f32);
void GXLoadLightObjImm(LightObj *, s32);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetNumChans(s32);

void fn_801A6E94(DrawEntity *entity, LightRecord *record)
{
    GameVec3 position;
    GameVec3 lightPos0;
    GameVec3 lightPos1;
    LightObj light0;
    LightObj light1;
    ChannelColors colors[2];
    DrawEntity *owner = entity->owner250;
    s32 enable;
    u8 green;

    if (owner != NULL) {
        fn_800E0830(owner, record, &position);
        fn_800E09D8(owner, &position, &lightPos0, &lightPos1);
    } else {
        fn_800E0830(entity, record, &position);
        fn_800E09D8(entity, &position, &lightPos0, &lightPos1);
    }

    if (entity->flags8C & 0x100) {
        if ((GLW->flagsA9C & 0x1000000) || (GLW->flagsA70 & 0x8000800)) {
            green = 0xFF;
        } else {
            green = 0;
        }
        colors[0].ambient.r = 0x80;
        colors[0].ambient.g = green;
        colors[0].ambient.b = 0;
        colors[0].ambient.a = 0;
        colors[0].material.r = 0xFF;
        colors[0].material.g = 0xFF;
        colors[0].material.b = 0;
        colors[0].material.a = 0;
        colors[0].light.r = 0x80;
        colors[0].light.g = 0;
        colors[0].light.b = 0;
        colors[0].light.a = 0;
        if (entity->flags8C & 0x10) {
            colors[1].ambient = GLW->color1DD0;
            colors[1].material = entity->color274;
            colors[1].light = record->color24;
        } else {
            colors[1].ambient = colors[0].ambient;
            colors[1].material = colors[0].material;
            colors[1].light = colors[0].light;
        }
    } else {
        colors[0].ambient = GLW->color1DD0;
        colors[0].material = entity->color274;
        colors[0].light = record->color24;
        colors[1].ambient = colors[0].ambient;
        colors[1].material = colors[0].material;
        colors[1].light = colors[0].light;
    }

    GXSetChanAmbColor(4, colors[0].ambient);
    GXSetChanMatColor(4, colors[0].material);
    GXInitLightColor(&light0, colors[0].light);
    GXInitLightDir(&light0, 0.0f, 0.0f, 0.0f);
    GXInitLightAttn(&light0, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    GXInitLightPos(&light0, lightPos0.x, lightPos0.y, lightPos0.z);
    GXSetChanAmbColor(5, colors[1].ambient);
    GXSetChanMatColor(5, colors[1].material);
    GXInitLightColor(&light1, colors[1].light);
    GXInitLightDir(&light1, 0.0f, 0.0f, 0.0f);
    GXInitLightAttn(&light1, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    GXInitLightPos(&light1, lightPos1.x, lightPos1.y, lightPos1.z);
    GXLoadLightObjImm(&light0, 1);
    GXLoadLightObjImm(&light1, 2);

    if (entity->flags8C & 0x100) {
        if (entity->flags8C & 0x10) {
            enable = 0;
        } else {
            enable = 1;
        }
        GXSetChanCtrl(4, 1, 0, 0, 1, 1, 1);
        GXSetChanCtrl(5, enable, 0, 0, 2, 1, 1);
    } else {
        if (entity->flags8C & 0x20) {
            enable = 1;
        } else {
            enable = 0;
        }
        GXSetChanCtrl(4, enable, 0, 0, 1, 1, 1);
        GXSetChanCtrl(5, enable, 0, 0, 2, 1, 1);
    }
    GXSetNumChans(2);
}
