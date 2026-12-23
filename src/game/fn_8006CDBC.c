#include "game.h"
#include "game_entity.h"

void fn_800067D0(s8 group, u32 flag, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *a,
                 GameVec3 *out, GameVec3 *b, s32 c);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void fn_8006D890(GameEntity *entity, GameVec3 position, f32 scale, s32 type);
u32 fn_8019D630(void);

/* Spawns one object of type 0x126 at the entity's position as fn_800067D0 returns it, then calls fn_8006D890 for eight
   points around the entity. */
void fn_8006CDBC(GameEntity *entity)
{
    GameVec3 position;
    GameVec3 corners[4] = {{-80.0f, -130.0f, 0.0f}, {-80.0f, 130.0f, 0.0f}, {80.0f, 130.0f, 0.0f}, {80.0f, -130.0f, 0.0f}};
    f32 scales[4] = {1.3f, 1.3f, 1.3f, 1.3f};
    s32 types[4] = {0x26A, 0x26B, 0x26C, 0x26E};
    GameVec3 offsets[4] = {{50.0f, 80.0f, 0.0f}, {-50.0f, 80.0f, 0.0f}, {-50.0f, -80.0f, 0.0f}, {50.0f, -80.0f, 0.0f}};
    GameWorldObject *object;
    s16 i;

    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    object = fn_800C513C(0x126, 1, &position);
    if (object != NULL) {
        object->value9C = 0.3f;
        object->position90.z = 1.5f;
    }
    for (i = 0; i <= 3; i++) {
        PSVECAdd(&corners[i], &entity->transform.position, &position);
        fn_8006D890(entity, position, scales[i], types[i]);
    }
    for (i = 0; i <= 3; i++) {
        PSVECAdd(&offsets[i], &entity->transform.position, &position);
        fn_8006D890(entity, position, 1.5f, 0x26D);
    }
}

/* Spawns object 0x126 like fn_8006CDBC, then objects 0x26F to 0x273 at the first five offsets from the entity's position
   and 0x26F and 0x270 again at the last two. */
void fn_8006D00C(GameEntity *entity)
{
    GameVec3 position;
    GameVec3 offsets[7] = {{35.0f, 75.0f, 0.0f}, {-35.0f, -80.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {-50.0f, 0.0f, 0.0f},
                           {50.0f, 0.0f, 0.0f}, {35.0f, -80.0f, 0.0f}, {-35.0f, 75.0f, 0.0f}};
    f32 scales[5] = {1.3f, 1.3f, 1.3f, 1.3f, 1.3f};
    s32 types[5] = {0x26F, 0x270, 0x271, 0x272, 0x273};
    GameWorldObject *object;
    s16 i;

    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    object = fn_800C513C(0x126, 1, &position);
    if (object != NULL) {
        object->value9C = 0.3f;
        object->position90.z = 1.2f;
    }
    for (i = 0; i <= 4; i++) {
        PSVECAdd(&offsets[i], &entity->transform.position, &position);
        fn_8006D890(entity, position, scales[i], types[i]);
    }
    PSVECAdd(&offsets[5], &entity->transform.position, &position);
    fn_8006D890(entity, position, 1.3f, 0x26F);
    PSVECAdd(&offsets[6], &entity->transform.position, &position);
    fn_8006D890(entity, position, 1.3f, 0x270);
}

/* Spawns object 0x126 at the entity, then seven more through fn_8006D890 at fixed offsets from its position: types
   0x265 to 0x267 once each, 0x268 once and 0x269 three times. */
void fn_8006D254(GameEntity *entity)
{
    GameVec3 position;
    GameVec3 offsets[5] = {
        {-30.0f, 30.0f, 0.0f}, {35.0f, 65.0f, 0.0f}, {0.0f, -85.0f, 0.0f}, {70.0f, -50.0f, 0.0f}, {-30.0f, 0.0f, 0.0f}};
    f32 scales[5] = {1.5f, 1.4f, 1.5f, 1.3f, 1.3f};
    s32 types[3] = {0x265, 0x266, 0x267};
    GameWorldObject *object;
    s16 i;

    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    object = fn_800C513C(0x126, 1, &position);
    if (object != NULL) {
        object->value9C = 0.3f;
        object->position90.z = 1.2f;
    }
    for (i = 0; i <= 2; i++) {
        PSVECAdd(&offsets[i], &entity->transform.position, &position);
        fn_8006D890(entity, position, scales[i], types[i]);
    }
    PSVECAdd(&offsets[3], &entity->transform.position, &position);
    fn_8006D890(entity, position, 1.4f, 0x268);
    for (i = 0; i <= 2; i++) {
        PSVECAdd(&offsets[4], &entity->transform.position, &position);
        fn_8006D890(entity, position, 1.4f, 0x269);
    }
}

/* Spawns object 0x126 like fn_8006CDBC, then objects 0x274 to 0x276 at the first three offsets from the entity's
   position and, at each of the four offsets, object 0x277 or 0x278 at random. */
void fn_8006D4AC(GameEntity *entity)
{
    GameVec3 position;
    GameVec3 offsets[4] = {{120.0f, 0.0f, 0.0f}, {-120.0f, 0.0f, 0.0f}, {0.0f, -10.0f, 0.0f}, {0.0f, 10.0f, 0.0f}};
    f32 scales[4] = {1.3f, 1.3f, 1.3f, 1.3f};
    s32 types[5] = {0x274, 0x275, 0x276, 0x277, 0x278};
    GameWorldObject *object;
    s16 i;

    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    object = fn_800C513C(0x126, 1, &position);
    if (object != NULL) {
        object->value9C = 0.3f;
        object->position90.z = 1.0f;
    }
    for (i = 0; i <= 2; i++) {
        PSVECAdd(&offsets[i], &entity->transform.position, &position);
        fn_8006D890(entity, position, scales[i], types[i]);
    }
    for (i = 0; i <= 3; i++) {
        PSVECAdd(&offsets[i], &entity->transform.position, &position);
        fn_8006D890(entity, position, scales[i], types[(fn_8019D630() & 1) + 3]);
    }
}

/* Spawns object 0x126 like fn_8006CDBC, then objects 0x279 to 0x27D at five offsets from the entity's position. */
void fn_8006D6CC(GameEntity *entity)
{
    GameVec3 position;
    GameVec3 offsets[5] = {
        {0.0f, -10.0f, 0.0f}, {-100.0f, 0.0f, 0.0f}, {100.0f, 0.0f, 0.0f}, {-65.0f, -10.0f, 0.0f}, {-50.0f, 10.0f, 0.0f}};
    f32 scales[5] = {1.3f, 1.3f, 1.3f, 1.3f, 1.3f};
    s32 types[5] = {0x279, 0x27A, 0x27B, 0x27C, 0x27D};
    GameWorldObject *object;
    s16 i;

    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    object = fn_800C513C(0x126, 1, &position);
    if (object != NULL) {
        object->value9C = 0.3f;
        object->position90.z = 1.0f;
    }
    for (i = 0; i <= 4; i++) {
        PSVECAdd(&offsets[i], &entity->transform.position, &position);
        fn_8006D890(entity, position, scales[i], types[i]);
    }
}
