/* Spawns 60 objects of the types 0x8298..0x829B at random offsets from one of two fixed points and
   gives each random angles in vector74 and vector80 and a random vector58. index picks the point; when
   it is not 0, y is also lowered by up to 150 at random and all three angles of vector74 are random. */
#include "game.h"

/* The spawned object, by offset; only the fields set here are named. */
typedef struct {
    u8 pad0[0x58];
    GameVec3 vector58;
    u8 pad64[0x70 - 0x64];
    f32 value70;
    GameVec3 vector74;
    GameVec3 vector80;
    u8 pad8C[0x90 - 0x8C];
    GameVec3 vector90;
    u8 pad9C[0xA5 - 0x9C];
    u8 valueA5;
    u8 padA6[0xC4 - 0xA6];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
} SpawnedObject;

u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
SpawnedObject *fn_800C513C(s32, s32, GameVec3 *);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define RANDOM_BELOW(n) ((u8)(fn_8019D630() % (n)))
/* Radians: 0 to 360 degrees, and whole degrees from -20 to 19. */
#define RANDOM_ANGLE_360() (fn_8019D6A4() * 360.0f * GAME_PI / 180.0f)
#define RANDOM_ANGLE_20() ((RANDOM_BELOW(40) - 20) * GAME_PI / 180.0f)

void fn_80131AAC(void *controller, s32 index) {
    GameVec3 origins[2] = { { 6000.0f, 1000.0f, 12115.0f }, { 6000.0f, 2350.0f, 12215.0f } };
    GameVec3 position;
    SpawnedObject *object;
    s16 i;
    s8 axis;

    for (i = 0; i < 60; i++) {
        position = origins[index];
        position.x += fn_8019D704() * 350.0f;
        if (index != 0) {
            position.y -= fn_8019D6A4() * 150.0f;
        }
        position.z -= fn_8019D6A4() * 350.0f;
        if (ABS(origins[index].x - position.x) < 200.0f && ABS(origins[index].z - position.z) < 200.0f) {
            position.y -= fn_8019D6A4() * 100.0f + 200.0f;
        }
        object = fn_800C513C(RANDOM_BELOW(4) + 0x8298, 0x28, &position);
        if (object != NULL) {
            object->flagsD0 |= 0x80;
            if (index == 0) {
                object->vector74.x = 1.5707964f;
                object->vector74.y = RANDOM_ANGLE_360();
            } else {
                object->vector74.x = RANDOM_ANGLE_360();
                object->vector74.y = RANDOM_ANGLE_360();
                object->vector74.z = RANDOM_ANGLE_360();
            }
            object->vector90.z = fn_8019D6A4() * 2.0f;
            object->valueC4 = 0.99f;
            object->value70 = -fn_8019D6A4() * 0.25f;
            axis = RANDOM_BELOW(3);
            if (axis == 0) {
                object->vector80.x = RANDOM_ANGLE_20();
            }
            if (axis == 1) {
                object->vector80.y = RANDOM_ANGLE_20();
            }
            if (axis == 2) {
                object->vector80.z = RANDOM_ANGLE_20();
            }
            axis = RANDOM_BELOW(2);
            if (axis == 0) {
                object->vector80.y = RANDOM_ANGLE_20();
            }
            if (axis == 1) {
                object->vector80.z = RANDOM_ANGLE_20();
            }
            object->vector58.x = RANDOM_BELOW(12) - 4;
            object->vector58.y = -(RANDOM_BELOW(2) + 2);
            object->vector58.z = RANDOM_BELOW(12) - 2;
            object->valueA5 = 1;
        }
    }
}
