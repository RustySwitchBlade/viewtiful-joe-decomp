#include "game.h"
#include "movie.h"

void fn_800E5CC8(MovieSlot* slot);
void fn_800E5E2C(MovieSlot* slot);
extern u32 lbl_8026E940[];

/* Open, prepare, and service the active movie slot. */
void fn_800E4E14(void) {
    MovieOpenArgs args;
    MovieSlot* slot = lbl_80337674->slots;
    MovieDefinition* definitions = lbl_802233D8;
    u32* input = lbl_8026E940;
    register MovieOpenArgs* parameters = &args;
    u32* flags = &lbl_803381B4;
    MovieDefinition* definition;
    int count = 1;
    register int offset;
    const char* path;
    /* These register bindings reproduce ProDG allocation, not known original spelling. */
    register u32 parameter __asm__("r11");
    do {
        if (slot->flags & 1) {
            switch (slot->state) {
            case 0:
                offset = slot->index * 20;
                definition = (MovieDefinition*)(offset + (u32)definitions);
                slot->unkC = definition->unkA;
                slot->unkE = definition->unkC;
                slot->scale = 0x100;
                parameter = definition->parameter;
                path = *(const char**)(offset + (u32)definitions);
                args.blockSize = parameter;
                parameters->blockCount = definition->unk8;
                slot->handle = fn_800E7858(path, parameters);
                if (definition->flags & 1) {
                    *flags |= 0x1000;
                } else {
                    *flags &= 0xFFFFEFFF;
                }
                slot->state = 1;
                lbl_803381B0->flagsA70 &= 0xFF7FFFFF;
                /* fall through */
            case 1:
                fn_800E79CC(slot->handle);
                if (fn_800E856C(slot->handle)) {
                    fn_800E5CC8(slot);
                    slot->state = 2;
                }
                break;
            case 2: {
                register u32* playbackFlags __asm__("r31");
                definition = (MovieDefinition*)(slot->index * 20 + (u32)definitions);
                fn_800E79CC(slot->handle);
                if (definition->flags & 2) {
                    playbackFlags = &lbl_803381B4;
                    if (lbl_803381B4 & 0x08000000) {
                        fn_800E8354(slot->handle);
                    }
                } else {
                    playbackFlags = &lbl_803381B4;
                    if ((lbl_803381B4 & 0x08000000) || (input[6] & 0x1010)) {
                        fn_800E8354(slot->handle);
                        if (input[6] & 0x1010) {
                            lbl_803381B0->flagsA70 |= 0x800000;
                        }
                    }
                }
                if (fn_800E8578(slot->handle) || (*playbackFlags & 0x08000000)) {
                    fn_800E5E2C(slot);
                    fn_800E78F8(slot->handle);
                    slot->flags &= 0xFFFFFFFE;
                }
                break;
            }
            }
        }
        slot++;
        count--;
    } while (count != 0);
}
