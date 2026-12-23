/* Probe functions for identifying the ProDG compiler version. Not part of the build. */
struct Sub { char pad[0x18c]; float val; };
struct Game {
    char pad0[0xc9c]; float period;
    char pad1[0x1bcc - 0xca0]; float out;
    char pad2[0x1dcc - 0x1bd0]; struct Sub* sub;
};
extern struct Game* lbl_803381B0;

void fn_8000A99C(int a, int b, int c, int d);
void fn_8000AC3C(int a, int b, int c) { fn_8000A99C(a, b, 0, c ? 1 : 0x101); }

void fn_80006D98(float a, float b, float c) {
    struct Game* g = lbl_803381B0;
    float d = __builtin_fabsf(g->sub->val - a);
    if (d > b) {
        g->out = 1.0f;
    } else {
        g->out = c * (b - d) / b;
    }
}

float fn_80032EF8(float a) {
    float p = lbl_803381B0->period;
    float lim = p * 0.5f;
    for (;;) {
        if (a > lim) {
            a -= p;
        } else if (a < -lim) {
            a += p;
        } else {
            return a;
        }
    }
}
