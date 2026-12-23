
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int BOOL;
typedef struct GameVec3
{
  f32 x;
  f32 y;
  f32 z;
} GameVec3;
typedef f32 GameMatrix[3][4];
typedef struct GameTransform
{
  u8 pad0[0x60];
  GameVec3 position;
  GameVec3 rotation;
} GameTransform;
f32 fn_800E91BC(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E9254(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E9408(f32 current, f32 target, f32 maxStep);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
typedef struct GameEntity
{
  GameTransform transform;
  f32 value78;
  f32 value7C;
  f32 scale80;
  u32 value84;
  u8 pad88[0x8C - 0x88];
  u32 flags8C;
  u8 kind90;
  u8 state91;
  u8 state92;
  u8 state93;
  u8 state94;
  u8 state95;
  u8 pad96;
  u8 state97;
  u16 flags98;
  u8 pad9A[0x9C - 0x9A];
  s16 index9C;
  u8 pad9E[0xA4 - 0x9E];
  f32 valueA4;
  f32 valueA8;
  f32 timerAC;
  f32 timerB0;
  u8 padB4[0xC4 - 0xB4];
  f32 valueC4;
  u8 padC8[0xD4 - 0xC8];
  s16 valueD4;
  u8 padD6[0xD8 - 0xD6];
  u16 flagsD8;
  u8 padDA[0xE4 - 0xDA];
  const void *tableE4;
  u8 padE8[0xF4 - 0xE8];
  f32 valueF4;
  u8 padF8[0x100 - 0xF8];
  f32 value100;
  u8 pad104[0x15B - 0x104];
  u8 mode15B;
  u8 pad15C[0x168 - 0x15C];
  u32 value168;
  u8 pad16C[0x174 - 0x16C];
  u32 flags174;
  u32 flags178;
  u32 flags17C;
  u8 pad180[0x184 - 0x180];
  GameVec3 position184;
  u8 pad190[0x19C - 0x190];
  GameVec3 vector19C;
  u8 pad1A8[0x1B8 - 0x1A8];
  f32 value1B8;
  u8 pad1BC[0x222 - 0x1BC];
  u16 type222;
  u8 pad224[0x250 - 0x224];
  u32 unk250;
  u8 pad254[0x260 - 0x254];
  f32 value260;
  u8 pad264[0x268 - 0x264];
  GameVec3 offset268;
  u8 pad274[0x277 - 0x274];
  u8 alpha277;
  u8 pad278[0x2CA - 0x278];
  s16 value2CA;
  u8 pad2CC[0x2D4 - 0x2CC];
  f32 referenceY;
  u8 pad2D8[0x2E0 - 0x2D8];
  f32 limit2E0;
  u8 pad2E4[0x2E8 - 0x2E4];
  f32 value2E8;
  f32 angle2EC;
  u8 pad2F0[0x2FC - 0x2F0];
  u32 flags2FC;
  u8 pad300[0x30C - 0x300];
  s32 id30C;
  u32 unk310;
  s32 id314;
  u8 pad318[0x6EA - 0x318];
  s16 value6EA;
  u8 pad6EC[0x774 - 0x6EC];
  struct GameWorldObject *object774;
  u8 pad778[0x784 - 0x778];
  struct GameEntity *next784;
  u8 pad788[0x790 - 0x788];
  u32 flags790;
  u8 group794;
  u8 pad795;
  u8 value796;
  u8 value797;
  u8 pad798[0x7A4 - 0x798];
  struct GameEntity *owner7A4;
  u32 flags7A8;
  f32 value7AC;
  f32 angle7B0;
  f32 value7B4;
  GameVec3 target7B8;
  f32 value7C4;
  f32 value7C8;
  f32 value7CC;
  u8 flag7D0;
  u8 value7D1;
  u8 toggle7D2;
  u8 value7D3;
  u8 count7D4;
  u8 flag7D5;
  u8 value7D6;
  u8 value7D7;
  u8 pad7D8[0x7DA - 0x7D8];
  u8 value7DA;
  u8 pad7DB;
  f32 timer7DC;
  f32 timer7E0;
  u8 pad7E4[0x7E7 - 0x7E4];
  u8 state7E7;
  u32 flags7E8;
  f32 value7EC;
  f32 speed7F0;
  u8 pad7F4[0x7FC - 0x7F4];
  void *handle7FC;
  void *handle800;
  u8 pad804[0x820 - 0x804];
  GameVec3 target820;
  u8 pad82C[0x830 - 0x82C];
  u8 state830;
  u8 value831;
  s16 value832;
  struct GameEntity *links834[32];
  struct GameEntity *links8B4[32];
  u8 pad934[0x9B4 - 0x934];
  s16 mode9B4;
  s16 flags9B6;
  s16 index9B8;
  s16 mode9BA;
  s16 count9BC;
  s16 combo9BE;
  s16 index9C0;
  s16 count9C2;
  s16 index9C4;
  u8 pad9C6[0x9D2 - 0x9C6];
  s16 value9D2;
  f32 timer9D4;
  f32 timer9D8;
  f32 value9DC;
  f32 value9E0;
  f32 value9E4;
  f32 value9E8;
  f32 value9EC;
  u8 pad9F0[0xA14 - 0x9F0];
  u32 flagsA14;
  u32 valueA18;
  f32 valueA1C;
  f32 valueA20;
  u32 flagsA24;
  u8 padA28[0xA48 - 0xA28];
  u32 valueA48;
  u8 padA4C[0xA50 - 0xA4C];
  f32 heightA50;
  u8 padA54[0xA8C - 0xA54];
  u32 valueA8C;
  u8 padA90[0xA94 - 0xA90];
  f32 heightA94;
  u8 padA98[0xAA0 - 0xA98];
  GameVec3 vectorAA0;
  u8 padAAC[0xAD0 - 0xAAC];
  u32 valueAD0;
  f32 valueAD4;
  f32 valueAD8;
  u32 valueADC;
  u8 padAE0[0xB14 - 0xAE0];
  u32 valueB14;
  u8 padB18[0xB1C - 0xB18];
  f32 valueB1C;
  u8 padB20[0xB28 - 0xB20];
  void *handleB28;
  void *handleB2C;
  u8 padB30[0xB8C - 0xB30];
  u32 valueB8C;
  u8 padB90[0xFA8 - 0xB90];
  struct GameEntity *targetFA8;
  s16 valueFAC;
  u16 maxFAE;
  u16 valueFB0;
  u8 padFB2[0xFB4 - 0xFB2];
  s16 countFB4;
  u8 padFB6[0xFE0 - 0xFB6];
  struct GameWorldObject *objectFE0;
  struct GameWorldObject *objectFE4;
  struct GameWorldObject *objectFE8;
  u8 padFEC[0x1041 - 0xFEC];
  u8 state1041;
  u8 value1042;
  u8 value1043;
  u8 pad1044[0x1050 - 0x1044];
  u16 value1050;
  u8 pad1052[2];
  u16 value1054;
  u8 pad1056[0x105D - 0x1056];
  u8 value105D;
  u8 pad105E[0x1060 - 0x105E];
  struct GameEntity *owner1060;
  struct GameEntity *child1064;
  struct GameEntity *owner1068;
  struct GameEntity *link106C;
  struct GameEntity *link1070;
  struct GameEntity *link1074;
  u8 pad1078[0x10E0 - 0x1078];
  s16 value10E0;
  u8 pad10E2[0x110C - 0x10E2];
  s32 value110C;
  u8 pad1110[0x1265 - 0x1110];
  u8 value1265;
  u8 value1266;
  u8 value1267;
  u8 pad1268[0x28D0 - 0x1268];
  f32 value28D0;
  u8 pad28D4[0x28E4 - 0x28D4];
  u8 value28E4;
  u8 value28E5;
  u16 count28E6;
} GameEntity;
typedef struct GameWorldObject
{
  u8 pad0[0x40];
  GameVec3 position;
  u8 pad4C[4];
  f32 value50;
  u8 pad54[0x58 - 0x54];
  GameVec3 vector58;
  u8 pad64[0x68 - 0x64];
  f32 value68;
  f32 value6C;
  f32 value70;
  GameVec3 vector74;
  u8 pad80[0x88 - 0x80];
  f32 value88;
  u8 pad8C[0x90 - 0x8C];
  GameVec3 position90;
  f32 value9C;
  u8 padA0[0xA4 - 0xA0];
  u8 valueA4;
  u8 padA5[0xB0 - 0xA5];
  f32 valueB0;
  f32 valueB4;
  u8 padB8[0xC4 - 0xB8];
  f32 valueC4;
  u8 padC8[0xD0 - 0xC8];
  u32 flagsD0;
  u16 valueD4;
  u8 padD6[0xFC - 0xD6];
  f32 valueFC;
  u8 pad100[0x10B - 0x100];
  u8 value10B;
  u32 flags10C;
  u8 pad110[0x114 - 0x110];
  GameVec3 vector114;
  u32 value120;
  u8 pad124[0x224 - 0x124];
  u16 kind224;
  u8 pad226[0x228 - 0x226];
  f32 value228;
  u8 pad22C[0x238 - 0x22C];
  f32 value238;
  u8 pad23C[0x248 - 0x23C];
  u32 flags248;
  u8 group24C;
  u8 value24D;
  u8 pad24E[0x258 - 0x24E];
  u32 unk258;
  u8 pad25C[8];
  GameVec3 position264;
  u8 pad270[0x298 - 0x270];
  f32 value298;
  u8 pad29C[0x2FC - 0x29C];
  u32 flags2FC;
  u32 flags300;
  u8 pad304[0x364 - 0x304];
  f32 referenceY;
  u8 pad368[0x374 - 0x368];
  s32 id374;
  u8 pad378[0x10];
} GameWorldObject;
void fn_800E9AD8(GameEntity *entity, const GameVec3 *delta, int update);
void fn_800E9C34(GameWorldObject *object, const GameVec3 *delta, int update);
extern GameEntity lbl_802C6280;
int fn_800EA708(GameEntity **entities, u32 flags, int limit);
typedef struct GameSub
{
  u8 pad0[0x18C];
  f32 val;
} GameSub;
typedef struct GameRecord2C
{
  s32 value0;
  f32 value4;
  f32 value8;
  f32 valueC;
  f32 value10;
  u8 pad14[0x18 - 0x14];
  f32 value18;
  u8 pad1C[0x24 - 0x1C];
  s32 value24;
  u8 pad28[0x2C - 0x28];
} GameRecord2C;
typedef struct Game
{
  u8 pad0[0x10];
  GameWorldObject *worldObjects;
  u8 pad14[0x18 - 0x14];
  GameRecord2C *records18;
  u8 pad1C[0x44 - 0x1C];
  u32 worldObjectCount;
  u8 pad48[0xA4 - 0x48];
  u32 viewportX;
  u32 viewportY;
  u32 viewportWidth;
  u32 viewportHeight;
  u32 frameCount;
  u8 pad1[0xC0 - 0xB8];
  u8 unkC0;
  u8 padC1;
  u16 unkC2;
  void *frameBuffer0;
  void *frameBuffer1;
  void *nextFrameBuffer;
  u32 lastRetrace;
  union 
  {
    u32 word;
    struct 
    {
      u16 high;
      u16 low;
    } halves;
  } unkD4;
  u8 padD8[0xE0 - 0xD8];
  u8 resetArea[0x574 - 0xE0];
  u32 flags574;
  u8 pad578[0x580 - 0x578];
  void *unk580;
  u32 unk584;
  u32 unk588;
  u32 unk58C;
  u8 pad590[0x594 - 0x590];
  u32 unk594;
  u32 unk598;
  u32 unk59C;
  u32 unk5A0;
  u8 pad5A4[0xA48 - 0x5A4];
  u32 unkA48;
  u32 unkA4C;
  u8 padA50[0xA54 - 0xA50];
  void *unkA54;
  void *unkA58;
  u8 padA5C[0xA70 - 0xA5C];
  u32 flagsA70;
  u8 padA74[0xA78 - 0xA74];
  u32 flagsA78;
  u8 padA7C[0xA80 - 0xA7C];
  u32 flagsA80;
  u8 padA84[0xA8C - 0xA84];
  u32 flagsA8C;
  u32 flagsA90;
  u8 padA94[0xA98 - 0xA94];
  u32 flagsA98;
  u8 padA9C[0xAA4 - 0xA9C];
  u32 flagsAA4;
  u32 flagsAA8;
  u32 flagsAAC;
  u8 padAB0[0xC78 - 0xAB0];
  GameEntity *entityListC78;
  u8 padC7C[0xC8C - 0xC7C];
  u8 modeC8C;
  u8 padC8D[0xC9C - 0xC8D];
  f32 period;
  union 
  {
    u32 word;
    u8 rgba[4];
  } clearColor;
  u8 padCA4[0x19E8 - 0xCA4];
  GameVec3 position19E8;
  u8 pad19F4[0x1AB8 - 0x19F4];
  GameVec3 position1AB8;
  u8 pad1AC4[0x1BA8 - 0x1AC4];
  f32 value1BA8;
  u8 pad1BAC[0x1BB4 - 0x1BAC];
  f32 value1BB4;
  u8 pad1BB8[0x1BBC - 0x1BB8];
  f32 value1BBC;
  u8 pad1BC0[0x1BC8 - 0x1BC0];
  f32 value1BC8;
  f32 out;
  u8 pad4[0x1DCC - 0x1BD0];
  GameSub *sub;
  u8 pad1DD0[0x52430 - 0x1DD0];
  u16 value52430;
  u8 pad52432[0x5244E - 0x52432];
  u8 value5244E;
  u8 pad5244F[0x52453 - 0x5244F];
  u8 value52453;
  u8 pad52454[0x5245A - 0x52454];
  u8 value5245A;
  u8 pad5245B[0x5246E - 0x5245B];
  u16 value5246E;
  u16 value52470;
  u8 pad52472[0x52478 - 0x52472];
  f32 value52478;
  u8 pad5247C[0x52484 - 0x5247C];
  f32 value52484;
  u8 pad52488[0x52620 - 0x52488];
} Game;
extern Game *lbl_803381B0;
extern u32 lbl_803381B4;
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
void fn_80018CF0(GameEntity *entity, int modeA, int modeB);
int fn_800E36CC(void *object);
int fn_800137E0(GameEntity *entity, int a);
int fn_80013800(GameEntity *entity, int a);
void fn_800133F8(GameEntity *entity, int a);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity *entity, int a, int b);
void fn_800145F8(GameEntity *entity, int mode, f32 distance)
{
  GameEntity *player = &lbl_802C6280;
  f32 step = lbl_803381B0->value52484;
  int direction = (entity->flags98 & 3) << 2;
  f32 reach;
  entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position, entity->transform.rotation.y, step * 0.10471976f);
  while (entity->transform.rotation.y >= 3.1415927f)
  {
    entity->transform.rotation.y -= 6.2831855f;
  }

  while (entity->transform.rotation.y <= (-3.1415927f))
  {
    entity->transform.rotation.y += 6.2831855f;
  }

  switch (entity->state93)
  {
    case 0:
      if ((entity->state94 == 8) || (entity->state94 == 0x81))
    {
      fn_800E348C(entity, 0x44, direction, 1, 8);
    }
    else
      if (((entity->state94 == 0) || (entity->state94 == 0xC2)) || (entity->state94 == 0xC3))
    {
      if (entity->state95 == 2)
      {
        fn_800E348C(entity, 0x74, direction, 1, 0xC);
        fn_80018CF0(entity, 1, 1);
      }
      else
      {
        fn_800E348C(entity, 8, direction, 1, 8);
      }
      if (1)
      {
      }
    }
    else
    {
      fn_800E348C(entity, 8, direction, 1, 8);
    }
      entity->valueA4 = 32.0f;
      entity->valueA8 = 90.0f;
      entity->state93++;

    case 1:
      fn_800E36CC(entity);
      if (((*((u32 *) (&player->kind90))) & 0xFFFF0000) == 0x01020000)
    {
      break;
    }
      if (distance > (((((f32) ((int) entity->value1042)) * 110.0f) + 240.00002f) + 40.0f))
    {
      if ((entity->valueA4 -= step) <= 0.0f)
      {
        fn_800FE8D8(entity, 1, 1, 0, 0);
      }
      break;
    }
      if (fn_800137E0(entity, 0) != 0)
    {
      reach = 120.00001f;
      if (distance < (((entity->scale80 * reach) + (((f32) ((int) entity->value1042)) * reach)) - 30.000002f))
      {
        step += 0;
        goto close;
      }
    }
      if (!(entity->value7C4 <= 0.0f))
    {
      break;
    }
      if (distance <= (entity->scale80 * 120.00001f))
    {
      if (entity->state94 == 0xF)
      {
        entity->value7C4 = 3.0f;
      }
      else
      {
        entity->value7C4 = 10.0f;
      }
      if (mode != 0)
      {
        fn_800133F8(entity, 0);
        break;
      }
      if (fn_80013800(entity, 0) != 0)
      {
        break;
      }
      close:
      fn_800FE8D8(entity, 1, 1, 2, 0);

      break;
    }
      if (entity->value1042 != 0)
    {
      if ((entity->state94 == 8) || (entity->state94 == 0x81))
      {
        entity->valueA4 = 32.0f;
        if ((entity->valueA8 -= step) <= 0.0f)
        {
          fn_800FE8C0(entity, 1, 0x10);
        }
      }
      else
      {
        { register f32 c asm("fr13") = 48.0f; c = (f32)(int)((entity->flags98 & 0x1F) * 24) + c; entity->valueA4 = c; }
        fn_800FE8D8(entity, 1, 0, 1, 0);
      }
    }
    else
    {
      fn_800FE8D8(entity, 1, 1, 1, 0);
    }
      break;

  }

}

void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_80014A3C(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state93) {
    case 0:
        fn_800E348C(entity, 3, 0, 0x14, 4);
        entity->state7E7 = 1;
        entity->value7EC = 12.5f;
        entity->speed7F0 = 2.2f;
        entity->flags7E8 = 0x80000101;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000101;
        } else {
            entity->flags7E8 = 0x81000101;
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            fn_800FE8D8(entity, 1, 1, 0, 0);
            break;
        }
        entity->value7EC += step * (entity->value7EC > 0.0f ? 1.4f : 0.7f);
        break;
    }
}
