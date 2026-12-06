#include "rules.h"
#include <string.h>

const char *rules_base_lookup(gunichar c, gboolean is_hard,
                              int harakat_on, char harakat_buf[8]) {
    (void)harakat_on;
    harakat_buf[0] = '\0';
    switch (c) {
        /* ===== Новые контекстно-зависимые буквы ===== */
        case 'т': case 'Т': return is_hard ? "ط" : "ت";
        case 'с': case 'С': return is_hard ? "ص" : "س";
        case 'к': case 'К': return is_hard ? "ق" : "ك";
        case 'г': case 'Г': return is_hard ? "غ" : "گ";

        /* ===== Остальные согласные ===== */
        case 'б': case 'Б': return "ب";
        case 'в': case 'В': return "و";
        case 'д': case 'Д': return "د";
        case 'ж': case 'Ж': return "ژ";
        case 'з': case 'З': return "ز";
        case 'й': case 'Й': return "ي";
        case 'л': case 'Л': return "ل";
        case 'м': case 'М': return "م";
        case 'н': case 'Н': return "ن";
        case 0x04A3: case 0x04A2: return "ڭ";      /* ң, Ң */
        case 'п': case 'П': return "پ";
        case 'р': case 'Р': return "ر";
        case 'ф': case 'Ф': return "ف";
        case 'х': case 'Х': return "خ";
        case 0x04BB: case 0x04BA: return "ه";      /* һ, Һ */
        case 'ц': case 'Ц': return "تس";
        case 'ч': case 'Ч': return "چ";
        case 'ш': case 'Ш': return "ش";
        case 'щ': case 'Щ': return "ش";
        case 'ъ': case 'Ъ': return "";
        case 'ь': case 'Ь': return "";

        /* ===== Прочие гласные ===== */
        case 'а': case 'А':
        case 0x04D9: case 0x04D8: /* ә, Ә */
        case 'э': case 'Э':
            return "ا";
        case 'о': case 'О':
        case 0x04E9: case 0x04E8: /* ө, Ө */
        case 'у': case 'У':
        case 0x04AF: case 0x04AE: /* ү, Ү */
            return "و";
        case 'и': case 'И': return "ي";
        case 'ю': case 'Ю': return "يو";
        case 'я': case 'Я': return "يا";
        case 'ё': case 'Ё': return "يو";
    }
    return NULL;
}