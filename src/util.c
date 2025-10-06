#include "util.h"
#include <ctype.h>
#include <string.h>

char *util_trim(char *s) {
    if(!s) return s;
    size_t len = strlen(s);
    while(len>0 && (s[len-1]=='\n' || s[len-1]=='\r' || isspace((unsigned char)s[len-1]))) {
        s[--len] = '\0';
    }
    while(*s && isspace((unsigned char)*s)) s++;
    return s;
}

int util_stricmp(const char *a, const char *b) {
    unsigned char ca, cb;
    while(*a && *b) {
        ca = (unsigned char)tolower((unsigned char)*a);
        cb = (unsigned char)tolower((unsigned char)*b);
        if(ca != cb) return (int)ca - (int)cb;
        a++; b++;
    }
    return (int)(unsigned char)tolower((unsigned char)*a) - (int)(unsigned char)tolower((unsigned char)*b);
}

void util_strlower(char *s) {
    while(s && *s) { *s = (char)tolower((unsigned char)*s); s++; }
}
