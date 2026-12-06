#include "hardness.h"

static gboolean is_back_vowel(gunichar c) {
    switch (c) {
        case 'а': case 'А':
        case 'о': case 'О':
        case 'у': case 'У':
        case 'ы': case 'Ы':
            return TRUE;
        default:
            return FALSE;
    }
}

gboolean word_is_hard(const char *word) {
    for (const char *p = word; *p; ) {
        gunichar c = g_utf8_get_char(p);
        if (is_back_vowel(c)) return TRUE;
        p = g_utf8_next_char(p);
    }
    return FALSE;
}