#pragma once
#include <stddef.h>
#include <string.h>
static inline int b64v_(unsigned char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    return c == '+' ? 62 : c == '/' ? 63 : -1;
}
// Decoder good enough for the simulator's album art lines (album art streams through "art" messages).
static inline int mbedtls_base64_decode(unsigned char *d, size_t dl, size_t *o, const unsigned char *s, size_t sl)
{
    size_t n = 0;
    unsigned acc = 0;
    int bits = 0;
    for (size_t i = 0; i < sl; i++) {
        int v = b64v_(s[i]);
        if (v < 0) continue;
        acc = (acc << 6) | (unsigned)v;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            if (n >= dl) return -1;
            d[n++] = (unsigned char)(acc >> bits);
        }
    }
    *o = n;
    return 0;
}
static inline int mbedtls_base64_encode(unsigned char *d, size_t dl, size_t *o, const unsigned char *s, size_t sl) { (void)d;(void)dl;(void)s;(void)sl; *o = 0; return 0; }
