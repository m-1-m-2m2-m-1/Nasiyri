#ifndef HARDNESS_H
#define HARDNESS_H
#include <glib.h>

/* TZ: слово твёрдое, если содержит гласные а, о, у, ы.
   Возвращает TRUE для твёрдого слова, FALSE для мягкого. */
gboolean word_is_hard(const char *word);

#endif