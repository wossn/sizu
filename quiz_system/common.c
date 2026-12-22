/* Module M1: common helpers shared by all modules. */

#include <stdio.h>
#include <string.h>
#include "common.h"

/* Copy src into dst with truncation, always NUL-terminated. */
void common_str_copy(char *dst, int dstSize, const char *src)
{
    int i;

    if (dst == NULL || dstSize <= 0) {
        return;
    }
    if (src == NULL) {
        dst[0] = '\0';
        return;
    }
    for (i = 0; i < dstSize - 1 && src[i] != '\0'; i++) {
        dst[i] = src[i];
    }
    dst[i] = '\0';
}

/* Remove the trailing '\n' left by fgets. */
void common_trim_newline(char *s)
{
    int n;

    if (s == NULL) {
        return;
    }
    n = (int)strlen(s);
    if (n > 0 && s[n - 1] == '\n') {
        s[n - 1] = '\0';
    }
}
