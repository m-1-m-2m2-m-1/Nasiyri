/* rules.h — изменена только одна строка */

/* Base letter lookup for all other letters (consonants + other vowels).
   is_hard — TRUE для твёрдого слова, FALSE для мягкого.
   Returns replacement string, "" for explicit drop, or NULL if unknown. */
const char *rules_base_lookup(gunichar c, gboolean is_hard,
                              int harakat_on, char harakat_buf[8]);