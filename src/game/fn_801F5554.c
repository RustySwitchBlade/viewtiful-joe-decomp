/* SN Systems ProDG runtime: console write helper used by the stdio writers.  InitializeUART and
 * WriteUARTN are in the CodeWarrior SDK region; lbl_80257C88 is a one-shot init flag. */
extern void InitializeUART(int);
extern void WriteUARTN(const void *, int);
extern int lbl_80257C88[];

int fn_801F5554(const void *buf, int n) {
    if (lbl_80257C88[0]) {
        lbl_80257C88[0] = 0;
        InitializeUART(0);
    }
    WriteUARTN(buf, n);
    return n;
}
