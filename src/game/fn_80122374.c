#include "game.h"

typedef struct SoundVoice {
    u8 pad0[0x10];
    void *voice;
    u8 pad14[0x28];
    f32 rate;
    u8 pad40[0x34];
    s16 pitch;
} SoundVoice;

f64 __ieee754_pow(f64 x, f64 y);
void OSReport(const char *format, ...);
void AXSetVoiceSrcRatio(void *voice, f32 ratio);

/* Placeholder: the string of fn_80121CEC. */
const char lbl_80205398[] __attribute__((section(".rodata"))) = "Snd_axv_work is full !!\n";

/* Sets an AX voice's resampling ratio from its sample rate and pitch in cents. */
void fn_80122374(SoundVoice *self)
{
    f64 rate;
    u32 ratio;

    rate = self->rate * (f32)__ieee754_pow(2.0, self->pitch / 1200.0) / 32000.0f;
    ratio = rate * 65536.0;
    if (ratio > 0x40000) {
        OSReport("SND Sample Rate Over.\n");
    }
    AXSetVoiceSrcRatio(self->voice, rate);
}
