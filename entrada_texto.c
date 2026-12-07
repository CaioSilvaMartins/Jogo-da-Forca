#include "entrada_texto.h"
#include "raylib.h"
#include <string.h>

void texto_inserir(char *s, size_t cap, int cp, int max_caracteres) {
    int bytes, count = 0; size_t n = strlen(s), i;
    const char *utf8;
    if (cp < 32 || cp == 127) return;
    for (i = 0; i < n; i++) if (((unsigned char)s[i] & 0xc0) != 0x80) count++;
    utf8 = CodepointToUTF8(cp, &bytes);
    if (count < max_caracteres && n + (size_t)bytes < cap) { memcpy(s+n, utf8, (size_t)bytes); s[n+bytes] = 0; }
}
void texto_apagar(char *s) {
    size_t n = strlen(s); if (!n) return;
    do { n--; } while (n && ((unsigned char)s[n] & 0xc0) == 0x80);
    s[n] = 0;
}

