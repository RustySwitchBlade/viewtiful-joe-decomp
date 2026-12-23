/* strrev: reverses a string in place. Probably SN Systems' own, like the ftoa at
 * fn_801B8DBC: today's newlib has no strrev. */
void fn_801B8CF4(char *s) {
    int i = 0;
    int j;
    char c;

    while (s[i] != 0)
        i++;
    j = 0;
    i--;
    if (j >= i)
        return;
    do {
        c = s[j];
        s[j] = s[i];
        s[i] = c;
        i--;
        j++;
    } while (j < i);
}
