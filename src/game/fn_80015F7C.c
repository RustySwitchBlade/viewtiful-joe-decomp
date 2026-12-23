#include "game.h"
#include "game_entity.h"

/* Overlay for value1056, which game_entity.h does not name, and value1050, which it has as u16 but
   this file compares as signed. */
typedef struct {
    u8 pad0[0x7D8];
    u8 value7D8;
    u8 value7D9;
    u8 value7DA;
    u8 pad7DB[0x1050 - 0x7DB];
    s16 value1050;
    u8 pad1052[4];
    u16 value1056;
} EntityExtra;
#define EX(e) ((EntityExtra *)(e))

extern GameEntity lbl_802C6280;

void fn_80012538(GameEntity* entity);
void fn_80015054(GameEntity* entity, int a);
void fn_800A26D0(GameEntity* entity);
int fn_800A28E8(int a);
void fn_800FA450(GameEntity* entity, int a);
u32 fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_80012E44(GameEntity* entity);
void fn_800A241C(GameEntity* entity, void (*callback)(GameEntity*), int a);
void fn_800A23F8(GameEntity* entity, void (*callback)(GameEntity*), int a, int b, f32 c);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_80018DA8(GameEntity* entity);
void fn_800A1924(GameEntity* entity, const GameVec3* a, const GameVec3* b, int c, int d);
void fn_800A0C40(GameEntity* entity, const GameVec3* offset, int a, f32 b);

/* State handler driven by state92: plays an animation per state, leaves through fn_800FE8C0 or
   fn_800FE8D8 and updates value7EC. */
void fn_80015F7C(GameEntity* e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity* player = &lbl_802C6280;
    GameWorldObject* object;

    switch (e->state92) {
    case 0:
        e->count7D4 = 1;
        if (e->flags7A8 & 0x200) {
            fn_80012538(e);
        }
        fn_80015054(e, 0);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        if (e->state1041 == 2) {
            fn_800A26D0(e);
        }
        if (e->timer7DC <= 0.0f) {
            e->countFB4 += fn_800A28E8((e->state94 == 8 || e->state94 == 0x81) ? 300 : 150);
        } else {
            fn_800FA450(player, 1);
        }
        fn_800A241C(e, fn_80012E44, 1800);
        if (e->state94 == 0x14 && EX(e)->value1056 > 299) {
            EX(e)->value1056 -= 300;
            EX(e)->value7D9 = (EX(e)->value7D9 + 1) & 1;
            EX(e)->value7DA++;
        }
        e->valueA4 = 3.0f;
        if (e->state94 == 0x14) {
            fn_80129E1C(e, 0x38, 0);
        } else if ((fn_8019D630() & 3) > 1) {
            fn_80129E1C(e, 4, 0);
        }
        fn_800E348C(e, 0x1F, 0, 0, (u32)e->valueA4);
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->state7E7 = 2;
        e->value7EC = 15.6f;
        e->speed7F0 = -0.2f;
        e->flags7E8 = 0x80000100;
        e->state830 = 0;
        e->flags8C |= 0x8000;
        EX(e)->value7D8++;
        if (e->timer7DC <= 0.0f && (e->state94 == 8 || e->state94 == 0x81 || e->state94 == 0x14)) {
            e->state92 = 7;
        } else {
            e->state92++;
        }
    case 1:
        fn_800E36CC(e);
        if (e->valueF4 == e->valueA4 + 1.0f) {
            object = fn_800C503C(0x12D, 0, e->value84, 0);
            if (object != NULL) {
                fn_800EA618(&object->unk258, e, -1);
                object->flagsD0 |= 0x80;
                object->flags10C = 0x1040100;
                object->position.y = -130.0f;
                object->position.z = -10.0f;
                object->position90.y = 3.0f;
                object->position90.z = 1.6f;
                object->valueC4 = 0.92f;
                object->valueD4 = -1;
            }
        }
        if (e->value7EC <= dt * 2.0f) {
            fn_800E348C(e, 0x20, 0, 0, 8);
            e->state92++;
            if (e->timer7DC <= 0.0f && e->state94 == 0xF) {
                fn_800FE8C0(e, 1, 0xF);
            }
        }
        break;
    case 2:
        if (e->value7EC <= 0.0f) {
            fn_800E348C(e, 0x21, 0, 1, 8);
            e->state92++;
        }
    case 3:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else if (e->state94 == 0x4C && e->timer7DC <= 0.0f) {
                fn_800FE8C0(e, 1, 0x17);
            } else {
                e->state92++;
            }
        }
        break;
    case 4:
        fn_800E348C(e, 0x25, 0, 0, 3);
        fn_80129E1C(e, 0xB, 0);
        e->state92++;
    case 5:
        if (fn_800E36CC(e) != 0) {
            e->valueA4 = (int)(fn_8019D630() & 7);
            e->state92++;
        }
        break;
    case 6:
        fn_800E36CC(e);
        e->valueA4 -= dt;
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 1, 6);
        }
        break;
    case 7:
        if (e->value7EC <= 0.0f) {
            fn_800E348C(e, 0x26, 0, 0, 0);
            e->state92++;
        }
    case 8:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            if (e->timer7DC <= 0.0f) {
                if (e->state94 == 0x4C && e->flag7D5 != 0) {
                    fn_800FE8C0(e, 1, 0x1E);
                } else {
                    fn_800FE8D8(e, 1, 1, 1, 0);
                }
            } else {
                fn_800FE8C0(e, 1, 7);
            }
        }
        break;
    }
    e->value7EC += dt * 1.4f;
    fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
}

static inline void schedule(GameEntity* e) {
    if (e->state94 == 8 || e->state94 == 0x81) {
        fn_800A23F8(e, fn_80012E44, 0x2EE0, 500, 3.0f);
    } else if (e->state94 == 0x4C) {
        fn_800A23F8(e, fn_80012E44, 0x2EE0, 20000, 3.0f);
        if (e->flag7D5 != 0) {
            if (EX(e)->value7D8 > 3) {
                EX(e)->value7D8 = 0;
                e->flag7D5 = 0;
                fn_800FE8C0(e, 1, 0x17);
            }
        } else {
            fn_800FE8C0(e, 1, 0x23);
        }
    } else if (e->state94 == 0x14) {
        fn_800A23F8(e, fn_80012E44, 0x2EE0, 2000, 3.0f);
        if (EX(e)->value7D8 > 3) {
            switch ((int)(fn_8019D630() & 3)) {
            case 0:
                fn_80129E1C(e, 0x3F, 0);
                break;
            default:
            case 1:
                fn_80129E1C(e, 0x40, 0);
                break;
            case 2:
            case 3:
                fn_80129E1C(e, 0x41, 0);
                break;
            }
            EX(e)->value7D8 = 0;
            e->flag7D5 = 0;
            if (e->state95 == 0) {
                fn_800FE8C0(e, 1, 0x17);
            } else {
                fn_800FE8C0(e, 1, 0x23);
            }
        }
    } else if (e->state94 == 0 || e->state94 == 0xC2 || e->state94 == 0xC3) {
        if (e->state95 == 1) {
            fn_800A23F8(e, fn_80012E44, 0x2EE0, 500, 3.0f);
        } else if (e->state95 == 2) {
            fn_800A23F8(e, fn_80012E44, 0x2EE0, (fn_8019D630() & 3) * 100 + 300, 3.0f);
        } else {
            fn_800A23F8(e, fn_80012E44, 0x2EE0, 30000, 3.0f);
        }
    } else {
        fn_800A23F8(e, fn_80012E44, 0x2EE0, 20000, 3.0f);
    }
}

void fn_80016638(GameEntity* e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity* player = &lbl_802C6280;

    switch (e->state92) {
    case 0:
        e->count7D4 = 1;
        if (e->flags7A8 & 0x200) {
            fn_80012538(e);
        }
        fn_80015054(e, 0);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        if (e->state1041 == 2) {
            fn_800A26D0(e);
        }
        if (e->timer7DC <= 0.0f) {
            e->countFB4 += fn_800A28E8((e->state94 == 8 || e->state94 == 0x81) ? 300 : 150);
        } else {
            fn_800FA450(player, 1);
        }
        if (e->state94 == 0x14 && EX(e)->value1056 > 299) {
            EX(e)->value1056 -= 300;
            EX(e)->value7D9 = (EX(e)->value7D9 + 1) & 1;
            EX(e)->value7DA++;
        }
        if ((fn_8019D630() & 3) > 1) {
            if (e->state94 == 8 || e->state94 == 0x81) {
                if (fn_8019D630() & 1) {
                    fn_80129E1C(e, 0x14, 0);
                } else {
                    fn_80129E1C(e, 0x1D, 0);
                }
            } else if (e->state94 == 0x14) {
                fn_80129E1C(e, 0x37, 0);
            } else {
                fn_80129E1C(e, 3, 0);
            }
        }
        fn_800E348C(e, 0x22, 0, 0x11, 0);
        e->flags8C |= 0x8000;
        EX(e)->value7D8++;
        e->state92++;
        e->state830 = 0;
        if (e->timer7DC <= 0.0f) {
            schedule(e);
        }
    case 1:
        e->value7EC = dt * 0.9f;
        if (fn_800E36CC(e) != 0) {
            if (e->timer7DC > 0.0f) {
                e->state92++;
            } else if ((e->state94 == 0xF || e->state94 == 0x81) && EX(e)->value7D8 > 2) {
                if (EX(e)->value1050 > 0) {
                    e->state830 = 0;
                }
                EX(e)->value7D8 = 0;
                fn_800FE8C0(e, 1, 0x17);
            } else {
                e->state92 = 8;
            }
        }
        break;
    case 2:
        fn_800E348C(e, 0x20, 0, 0, 8);
        e->state92++;
        e->value7EC = dt * 1.8f;
    case 3:
        if (e->value7EC <= 0.0f) {
            fn_800E348C(e, 0x21, 0, 1, 8);
            e->state92++;
        }
    case 4:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92++;
        }
        break;
    case 5:
        fn_800E348C(e, 0x25, 0, 0, 3);
        fn_80129E1C(e, 0xB, 0);
        e->state92++;
    case 6:
        if (fn_800E36CC(e) != 0) {
            e->valueA4 = (int)((fn_8019D630() & 7) + 3);
            e->state92++;
        }
        break;
    case 7:
        fn_800E36CC(e);
        e->valueA4 -= dt;
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 1, 6);
        }
        break;
    case 8:
        fn_800E348C(e, 4, 0, 0, 8);
        e->state92++;
    case 9:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            if (EX(e)->value1050 > 0) {
                e->state830 = 0;
            }
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else if (e->timer7DC <= 0.0f) {
                schedule(e);
                if (e->state94 == 0x4C && e->flag7D5 != 0) {
                    fn_800FE8C0(e, 1, 0x1E);
                } else {
                    fn_800FE8D8(e, 1, 1, 1, 0);
                }
            } else {
                fn_800FE8C0(e, 1, 7);
            }
        }
        break;
    }
    if (e->state92 > 1) {
        e->value7EC += dt * 1.4f;
    }
}

/* State handler driven by state92: plays an animation per state, moves by speed7F0 and leaves
   through fn_800FE8C0. */
void fn_80016FC0(GameEntity* e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity* player = &lbl_802C6280;
    GameVec3 a;
    GameVec3 b;

    switch (e->state92) {
    case 0:
        e->count7D4 = 1;
        if (e->flags7A8 & 0x200) {
            fn_80012538(e);
        }
        fn_80015054(e, 0);
        if (e->state94 == 0x14) {
            fn_80129E1C(e, 0x38, 0);
        } else if ((fn_8019D630() & 3) > 1) {
            fn_80129E1C(e, 4, 0);
        }
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        if (e->timer7DC > 0.0f) {
            fn_800FA450(player, 1);
        }
        fn_800A241C(e, fn_80012E44, 1800);
        if (e->state94 == 0x14 && EX(e)->value1056 > 299) {
            EX(e)->value1056 -= 300;
            EX(e)->value7D9 = (EX(e)->value7D9 + 1) & 1;
            EX(e)->value7DA++;
        }
        fn_800E348C(e, 0x33, 0, 5, 2);
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        e->state830 = 0;
        if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->state7E7 = 2;
        e->value7EC = 20.0f;
        e->speed7F0 = -5.6f;
        e->flags7E8 = 0x80000100;
        EX(e)->value7D8++;
        e->state92++;
        if (e->state94 == 0x4C && e->value7CC >= 2.0f) {
            e->value7CC = 0.0f;
            fn_800A23F8(e, fn_80012E44, 12000, 20000, 3.0f);
            fn_800E36CC(e);
            fn_800FE8C0(e, 1, 0x23);
            break;
        }
    case 1:
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        if (fn_800E36CC(e) != 0) {
            e->state92++;
        }
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92 = 4;
        }
        break;
    case 2:
        fn_800E348C(e, 0x34, 0, 4, 2);
        e->state92++;
    case 3:
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            e->state92++;
            if (e->valueFAC <= 0) {
                fn_800FE8C0(e, 3, 0);
            } else if (e->state94 == 0x14) {
                if (e->timer7DC <= 0.0f) {
                    if (e->state95 != 0) {
                        fn_800FE8C0(e, 1, 0x23);
                    } else {
                        fn_800FE8C0(e, 1, 0x17);
                    }
                }
            } else if (e->state93 != 0) {
                fn_80018DA8(e);
                a.x = 0.0f;
                a.y = 30.0f;
                a.z = 0.0f;
                b.x = 30.0f;
                b.y = 0.0f;
                b.z = 60.0f;
                fn_800A1924(e, &a, &b, 4, 1);
                a.x = 0.0f;
                a.y = e->value7C * 110.0f;
                a.z = 0.0f;
                fn_800A0C40(e, &a, 1, 2.0f);
            } else if (e->state94 == 0x4C && e->flag7D5 == 0 && e->timer7DC <= 0.0f) {
                fn_800FE8C0(e, 1, 0x17);
            }
        }
        break;
    case 4:
        fn_800E348C(e, 0x25, 0, 0, 2);
        fn_80129E1C(e, 11, 0);
        e->flags7A8 &= ~0x10;
        e->flags8C |= 0x8000;
        e->speed7F0 *= 0.5f;
        e->state92++;
    case 5:
        e->speed7F0 = -2.8f;
        fn_800FE808(e, e->speed7F0 * dt, e->transform.rotation.y);
        if (fn_800E36CC(e) != 0) {
            e->valueA4 = (e->flags98 & 7) * 90 / 60;
            if (e->state94 == 8 || e->state94 == 0x81) {
                e->valueA4 *= 0.5f;
            }
            e->state92++;
        }
        break;
    case 6:
        fn_800E36CC(e);
        e->valueA4 -= dt;
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 1, 6);
        }
        break;
    }
}
