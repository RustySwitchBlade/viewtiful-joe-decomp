#include "game.h"

typedef struct PoolEntity {
    u8 pad0[0x94];
    u8 kind94;
    u8 pad95[0x98 - 0x95];
    u16 index98;
    u8 kind9A;
    u8 pad9B[0x784 - 0x9B];
    struct PoolEntity *next784;
    struct PoolEntity *prev788;
} PoolEntity;

typedef struct PoolGame {
    u8 pad0[0xC84];
    PoolEntity *usedC84;
    PoolEntity *freeC88;
} PoolGame;

#define GAME ((PoolGame *)lbl_803381B0)

void fn_8019D378(PoolEntity *entity);

/* Moves an entity from the free list to the head of the used list, clears it and stores its kind. index -1 takes the
   first free one; any other index takes the free one with that index98. Returns NULL if there is none. */
PoolEntity *fn_8019C6E8(u8 kind, s32 index)
{
    PoolEntity *entity = GAME->freeC88;
    PoolEntity *head = GAME->usedC84;

    if (entity == NULL) return NULL;
    if (index == -1) {
        GAME->freeC88 = entity->next784;
    } else {
        for (; entity != NULL; entity = entity->next784) {
            if (entity->index98 == index) break;
        }
        if (entity == NULL) return NULL;
        if (entity == GAME->freeC88) {
            GAME->freeC88 = entity->next784;
        }
    }
    if (entity->prev788 != NULL) {
        entity->prev788->next784 = entity->next784;
    }
    if (entity->next784 != NULL) {
        entity->next784->prev788 = entity->prev788;
    }
    entity->next784 = head;
    entity->prev788 = NULL;
    if (head != NULL) {
        head->prev788 = entity;
    }
    GAME->usedC84 = entity;
    fn_8019D378(entity);
    entity->kind94 = kind;
    entity->kind9A = kind;
    return entity;
}
