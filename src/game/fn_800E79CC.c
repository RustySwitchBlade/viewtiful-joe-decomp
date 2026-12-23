#include "movie.h"

int fn_800E7A64(MovieHandle* handle);
int fn_800E7CD8(MovieHandle* handle);

void fn_800E79CC(MovieHandle* handle) {
    if (handle->transitionFrames) {
        handle->transitionFrames--;
    }
    if (handle->state != 2) {
        fn_800E875C(handle->decoder);
    }
    switch (handle->state) {
    case 0:
        if (!fn_800E7A64(handle)) break;
        /* fall through */
    case 1:
        if (!fn_800E7CD8(handle)) break;
        /* fall through */
    case 2:
        fn_800E8310(handle);
        break;
    }
}
