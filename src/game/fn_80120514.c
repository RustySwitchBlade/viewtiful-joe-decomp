#include "game.h"

typedef struct Req {
    u16 active;
    u8 pad2[2];
    u8 mode;
    u8 kind;
    u8 pad6[2];
    u16 a;
    u16 b;
    s32 owner;
    void *src;
} Req;

typedef struct Src {
    u8 pad[0x16];
    u16 flags16;
} Src;

typedef struct Host {
    u8 pad[8];
    s32 id8;
    u8 padC[0x2C - 0xC];
    u8 kind2C;
} Host;

void fn_801267AC(Host *, Req *);
Req *fn_801268AC(void);

s32 fn_80120514(Host *host, Src *src, s32 a, s32 b) {
    Req *req = fn_801268AC();

    if (req == NULL) {
        return 1;
    }
    req->active = 1;
    if (src->flags16 & 0x100) {
        req->mode = 1;
    } else {
        req->mode = 2;
    }
    req->kind = host->kind2C;
    req->a = a;
    req->b = b;
    req->owner = host->id8;
    req->src = src;
    fn_801267AC(host, req);
    return 0;
}
