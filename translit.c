#include "translit.h"
#include "rules.h"
#include "hardness.h"        /* <<< новый include */
#include "types.h"
#include <string.h>

static void append_letter(GString *out, gunichar c, LetterPos pos,
                          gboolean is_hard, int harakat_on) {   /* <<< новый параметр */
    char hb[8] = {0};
    const char *s = NULL;

    if (c == 'е' || c == 'Е')       s = rule_e_apply(pos, harakat_on, hb);
    else if (c == 'ы' || c == 'Ы')  s = rule_y_apply(pos, harakat_on, hb);
    else                            s = rules_base_lookup(c, is_hard, harakat_on, hb);

    if (s) {
        if (*s) g_string_append(out, s);
        if (*hb) g_string_append(out, hb);
    } else {
        g_string_append_unichar(out, c);
    }
}

/* Таблица суффиксов не меняется */
static const struct { const char *cyr; const char *arab; } g_suffixes[] = {
    {"лар", "لار"}, {"ләр", "ләр"},
    {"ның", "نىڭ"}, {"нең", "نېڭ"},
    {"га", "غا"}, {"гә", "گە"},
    {"да", "دا"}, {"дә", "دە"},
    {"тан", "تان"}, {"тән", "تەن"},
    {"нан", "نان"}, {"нән", "нән"},
    {"мын", "مىن"}, {"мен", "مېن"},
    {"сы", "سى"}, {"се", "سې"},
    {NULL, NULL}
};

static int find_suffix(const char *word, const char **arab_out) { /* без изменений */ }

static void translit_stem(GString *out, const char *stem,
                          gboolean is_hard, int harakat_on) {   /* <<< новый параметр */
    glong len = 0;
    gunichar *chars = g_utf8_to_ucs4_fast(stem, -1, &len);
    for (glong i = 0; i < len; i++) {
        LetterPos pos = (len == 1)      ? POS_SINGLE
                      : (i == 0)        ? POS_START
                      : (i == len - 1)  ? POS_END
                                        : POS_MIDDLE;
        append_letter(out, chars[i], pos, is_hard, harakat_on);
    }
    g_free(chars);
}

char *transliterate_word(const char *word, TranslitCtx *ctx) {
    /* 1. Словарный поиск — как раньше */
    if (ctx->trans_dict) {
        const TransEntry *e = trans_dict_find(ctx->trans_dict, word);
        if (e) return g_strdup(e->arab);
    }

    GString *out = g_string_new(NULL);

    /* 2. Твёрдость/мягкость — считается один раз на слово */
    gboolean is_hard = word_is_hard(word);   /* <<< новое */

    /* 3. Суффиксный анализ — как раньше */
    const char *suff_arab = NULL;
    int suff_len = find_suffix(word, &suff_arab);
    if (suff_len > 0) {
        char *stem = g_strndup(word, strlen(word) - suff_len);
        translit_stem(out, stem, is_hard, ctx->add_harakat);
        g_string_append(out, suff_arab);
        g_free(stem);
    } else {
        translit_stem(out, word, is_hard, ctx->add_harakat);
    }

    char *r = g_strdup(out->str);
    g_string_free(out, TRUE);
    return r;
}

/* transliterate_text — без изменений */