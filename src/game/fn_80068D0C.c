#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);
void fn_8012A78C(s32 *handle);
void fn_8012A688(s32 *handle, s32 id, GameEntity *entity, s32, s32);
void fn_8012A7CC(s32 *handle, GameVec3 *position, s32 volume, s16 pan);
s32 fn_80126AC0(u16 group, s32 id);

#define SOUND_LOW ((s32 *)((u8 *)entity + 0xB34))
#define SOUND_MID ((s32 *)((u8 *)entity + 0xB38))
#define SOUND_HIGH ((s32 *)((u8 *)entity + 0xB3C))

void fn_80068D0C(GameEntity *entity)
{
    if (AT(f32, entity, 0x9EC) < AT(f32, entity, 0x9F0) && AT(f32, entity, 0x9EC) < 14.0f &&
        AT(f32, entity, 0x9F0) >= 14.0f) {
        fn_80129E1C(entity, 5, 0);
    }
    if (AT(f32, entity, 0x9EC) > 4.0f) {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_8012A78C(SOUND_MID);
            fn_8012A78C(SOUND_HIGH);
            fn_8012A688(SOUND_LOW, 9, entity, 0, 0);
            fn_8012A7CC(SOUND_LOW, (GameVec3 *)((u8 *)entity + 0x19C), 0x80,
                        fn_80126AC0((s8)AT(u8, entity, 0x795), 9));
        } else if (AT(f32, entity, 0x9EC) <= 15.0f) {
            fn_8012A78C(SOUND_LOW);
            fn_8012A78C(SOUND_HIGH);
            fn_8012A688(SOUND_MID, 8, entity, 0, 0);
            fn_8012A7CC(SOUND_MID, (GameVec3 *)((u8 *)entity + 0x19C), 0x80,
                        fn_80126AC0((s8)AT(u8, entity, 0x795), 8));
        } else {
            fn_8012A78C(SOUND_LOW);
            fn_8012A78C(SOUND_MID);
            fn_8012A688(SOUND_HIGH, 0xA, entity, 0, 0);
            fn_8012A7CC(SOUND_HIGH, (GameVec3 *)((u8 *)entity + 0x19C), 0x80,
                        fn_80126AC0((s8)AT(u8, entity, 0x795), 0xA));
        }
    } else {
        fn_8012A78C(SOUND_LOW);
        fn_8012A78C(SOUND_MID);
        fn_8012A78C(SOUND_HIGH);
    }
}
