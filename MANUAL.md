# Nasiyri Manual

Complete reference for using Nasiyri. For installation, see
[INSTALL.md](INSTALL.md).

- [1. GUI tour](#1-gui-tour)
- [2. Workflow](#2-workflow)
- [3. Algorithm](#3-algorithm)
- [4. Letter rules](#4-letter-rules)
- [5. Suffix table](#5-suffix-table)
- [6. Dictionary formats](#6-dictionary-formats)
- [7. File formats](#7-file-formats)
- [8. Performance](#8-performance)
- [9. Configuration](#9-configuration)
- [10. Keyboard shortcuts](#10-keyboard-shortcuts)
- [11. FAQ](#11-faq)

---

## 1. GUI tour

```
┌──────────────────────────────────────────────────────────────────┐
│ Файл   Төзәтү   Күренеш   Ярдәм                                   │  меню
├──────────────────────────────────────────────────────────────────┤
│ [Кертү] [Чыгару] │ [Хәрәкәтләр] [Тикшерү] │ [Күчерү] [Копия]   │  панель
├──────────────────────────────────────────────────────────────────┤
│ Кириллица (татар теле)                                            │
│ ┌──────────────────────────────────────────────────────────────┐ │
│ │ Син кем? Мин студент.                                        │ │
│ └──────────────────────────────────────────────────────────────┘ │
│ Иске имлә                                                         │
│ ┌──────────────────────────────────────────────────────────────┐ │
│ │ سين كەم؟ مين ستۈدەنت.                                        │ │
│ └──────────────────────────────────────────────────────────────┘ │
│ Орфографик хаталар                                                │
│ ┌──────────────────────────────────────────────────────────────┐ │
│ └──────────────────────────────────────────────────────────────┘ │
│ Сүзлектән охшаш сүзләр                                            │
│ ┌──────────────────────────────────────────────────────────────┐ │
│ └──────────────────────────────────────────────────────────────┘ │
├──────────────────────────────────────────────────────────────────┤
│ Әзер. Орфография: 0 хата. Хәрәкәтләр: КУШЫЛГАН.                  │  статус
└──────────────────────────────────────────────────────────────────┘
```

| Element | Language | Purpose |
| :--- | :--- | :--- |
| **Файл → Кертү…** | TT | Import a file |
| **Файл → Чыгару…** | TT | Export the result |
| **Файл → Чыгу** | TT | Quit |
| **Төзәтү** | TT | Cut / Copy / Paste / Clear input |
| **Күренеш → Хәрәкәтләр** | TT | Toggle harakat (synced with toolbar button) |
| **Күренеш → Орфографияне тикшерү** | TT | Toggle spell check |
| **Ярдәм → Программа турында** | TT | About dialog |
| **Кертү / Чыгару** | TT | Import / Export |
| **Хәрәкәтләр: КУШЫЛГАН** | TT | Harakat ON / OFF toggle |
| **Тикшерү: КУШЫЛГАН** | TT | Spell check ON / OFF toggle |
| **Иске имләгә күчерү** | TT | **Main action** — transliterate |
| **Күчереп алу** | TT | Copy result to clipboard |
| **Чистарту** | TT | Clear input pane |

---

## 2. Workflow

### Basic

1. Paste Cyrillic Tatar text into the top pane.
2. (Optional) toggle **Хәрәкәтләр** — with or without harakat.
3. (Optional) toggle **Тикшерү** — with or without spell check.
4. Click **Иске имләгә күчерү** (or `Ctrl+Enter`).
5. Read result in the RTL pane; errors and suggestions appear below.
6. **Күчереп алу** (`Ctrl+Shift+C`) copies the whole result.

### With a custom dictionary pack

1. Place `data/packs/mypack/` with `manifest.txt`, `trans.csv`, `spell.csv`.
2. Restart Nasiyri.
3. Words in the pack's `trans.csv` are now looked up first (after built-in
   `dict.csv`).

### With imported text

1. **Файл → Кертү…** → choose `.txt` / `.md` / `.tex` / `.odt` / `.rdf` / `.html`.
2. Text appears in the input pane, ready for transliteration.

### With export

1. Trans­literate.
2. **Файл → Чыгару…** → choose extension.
3. The extension determines the writer: `.odt` uses LibreOffice, `.html` uses
   `libnasiyri_html`, others use built-in writers.

---

## 3. Algorithm

Deterministic, linear per word. The order matters and is enforced by
`transliterate_word()`.

```
input text
    │
    ▼
[1] script detection ──────► all-Arabic word: return unchanged
    │                       mixed: transliterate Cyrillic parts only
    ▼
[2] tokenization ──────────► non-letter chars copied verbatim
    │
    ▼
[3] digit mapping ────────► 0–9 → ۰–۹
    │
    ▼
[4] punctuation mapping ──► , ; ? → ، ؛ ؟
    │
    ▼
[5] dictionary lookup ────► if found: return Arabic form
    │ (not found)
    ▼
[6] hardness detection ───► is_hard ∈ {true, false}
    │
    ▼
[7] suffix analysis ──────► if matched: stem + suffix block
    │
    ▼
[8] letter-by-letter ─────► vowels → consonants
    │
    ▼
[9] harakat insertion ────► optional
    │
    ▼
output İske İmlya
```

### Step 1 — Script detection

`script_detect.c` uses `g_unichar_get_script()`:

| Detected | Action |
| :--- | :--- |
| All-Arabic | Return as-is (already İske İmlya) |
| Mixed | Transliterate Cyrillic, keep Arabic |
| All-Cyrillic | Normal pipeline |
| Other | Return as-is |

### Step 5 — Dictionary priority

| Priority | Source |
| :---: | :--- |
| 100 | `data/dict.csv` (built-in) |
| from manifest | `data/packs/*` CSV packs |
| 80 | StarDict |
| 70 | Lingvo |
| 60 | MDict |
| 50 | Babylon |
| 40 | Zim |
| 30 | Hunspell (spell only, no translation) |
| — | Fallback: letter rules |

First non-`NULL` result wins.

### Step 6 — Hardness

```c
gboolean word_is_hard(const char *word);
/* TRUE if word contains а, о, у, or ы */
```

| Cyrillic | Hard | Soft |
| :---: | :---: | :---: |
| т | `ط` | `ت` |
| с | `ص` | `س` |
| к | `ق` | `ك` |
| г | `غ` | `گ` |

Examples: `таш` → `طاش`, `тимер` → `تيمر`.

### Step 7 — Suffix table

See [§5](#5-suffix-table).

### Step 8 — Letter-by-letter

| Library | Covers |
| :--- | :--- |
| `vowels.c` | 9 vowels × 3 positions × 2 modes |
| `rule_e.c` | Е (start/end → `ي`, middle → no letter) |
| `rule_y.c` | Ы (start → `ا`, end → `ئ`, middle → no letter) |
| `rules_base.c` | consonants (incl. `җ → ج`), `is_hard` for `т/с/к/г` |

### Step 9 — Harakat

| Vowel | Middle with harakat |
| :--- | :--- |
| Е | kasra `ِ` |
| Ы | kasra `ِ` |
| О / Ө | `وٓ` |
| Others | Precomposed at start: `آ`, `إي۟`, `اُو۟`, `اُوٓ۟` |

### Example pipeline

Input: `Син кем? Китап 2024.`

```
[1] script:        Cyrillic
[2] tokenization:  ["Син", "кем", "Китап", "2024"]
[3] digits:        2024 → ۲۰۲۴
[4] punctuation:   ? → ؟
[5] dict:          Китап → كتاب
[6] hardness:      Син = soft, кем = soft
[7] suffix:        none
[8] letters:       Син → سين, кем → كەم
[9] harakat:       كەم → كەم (е in middle = no letter, harakat only)
```

Output: `سين كەم؟ كتاب ۲۰۲۴.`

---

## 4. Letter rules

### Vowels (`vowels.c`)

| Cyrillic | Start (ВКЛ) | Start (ВЫКЛ) | Middle | End |
| :---: | :--- | :--- | :--- | :--- |
| **А** | `آ` | `ا` | `ا` | `ا` |
| **Ә** | `اَ` | `ا` | `اَ` | `ا` |
| **И** | `إي۟` | `اي` | `ي` | `ي` |
| **Ы** | `إ۟` | `ا` | *(none)* | `ي` |
| **Е** | `ي` | `ي` | *(none)* | `ي` |
| **У** | `اُو۟` | `او` | `و` | `و` |
| **Ү** | `اُو۟` | `او` | `و` | `و` |
| **О** | `اُوٓ۟` | `او` | `وٓ` | `وٓ` |
| **Ө** | `اُوٓ۟` | `او` | `وٓ` | `وٓ` |

### Consonants (`rules_base.c`)

| Cyrillic | İske İmlya | Notes |
| :--- | :---: | :--- |
| б | `ب` | |
| в | `و` | |
| г | `غ` / `گ` | hard / soft |
| д | `د` | |
| ж | `ژ` | |
| җ | `ج` | |
| з | `ز` | |
| й | `ي` | |
| к | `ق` / `ك` | hard / soft |
| л | `ل` | |
| м | `م` | |
| н | `ن` | |
| ң | `ڭ` | |
| п | `پ` | |
| р | `ر` | |
| с | `ص` / `س` | hard / soft |
| т | `ط` / `ت` | hard / soft |
| ф | `ف` | |
| х | `خ` | |
| һ | `ه` | |
| ц | `تس` | digraph |
| ч | `چ` | |
| ш | `ش` | |
| щ | `ش` | |
| ъ, ь | *(dropped)* | |

---

## 5. Suffix table

`find_suffix()` in `translit.c` checks these endings before letter-by-letter
translation. Matched suffixes are appended as single blocks.

| Cyrillic | İske İmlya | Chars |
| :--- | :---: | :---: |
| `-лар` | `لار` | 3 |
| `-ләр` | `لەر` | 3 |
| `-ның` | `نىڭ` | 3 |
| `-нең` | `نېڭ` | 3 |
| `-га` | `غا` | 2 |
| `-гә` | `گە` | 2 |
| `-да` | `دا` | 2 |
| `-дә` | `دە` | 2 |
| `-тан` | `تان` | 3 |
| `-тән` | `تەن` | 3 |
| `-нан` | `نان` | 3 |
| `-нән` | `نەن` | 3 |
| `-мын` | `مىن` | 3 |
| `-мен` | `مېن` | 3 |
| `-сы` | `سى` | 2 |
| `-се` | `سې` | 2 |

To add a suffix, edit `g_suffixes[]` in `translit.c`. The table is checked
longest-first, so overlapping endings resolve correctly.

---

## 6. Dictionary formats

### 6.1. Built-in CSV

**`data/dict.csv`** — `кириллица,иске_имля,тип`:

```csv
кириллица,иске_имля,тип
китап,كتاب,borrowed
ыр,ور,exception
```

**`data/spell_dict.csv`** — one word per line (with optional `word` header):

```csv
word
бар
китап
```

### 6.2. External CSV packs

```
data/packs/islam/
├── manifest.txt      # name=Ислам, version=1.0, priority=10
├── trans.csv         # кириллица,иске_имля,тип
└── spell.csv         # word
```

`manifest.txt`:

```ini
name=Ислам терминнары
version=1.0
priority=10
format=csv           # csv | stardict | lingvo | mdict | babylon | zim | hunspell
```

`format` is optional; Nasiyri auto-detects by file extension.

### 6.3. StarDict

```
data/packs/tatar-stardict/
├── manifest.txt
├── tatar.ifo
├── tatar.idx
└── tatar.dict.dz
```

Requires `libstardict` (gfxprim). `.dict.dz` (dictzip) is decompressed
transparently.

### 6.4. Lingvo

**`.dsl`** (plain text) — read directly.

**`.lsd`** (binary) — convert first:

```bash
lsd2dsl tatar.lsd tatar.dsl
```

Place `tatar.dsl` in the pack directory.

### 6.5. MDict

```
data/packs/mdict-tatar/
├── manifest.txt
└── tatar.mdx
```

Supports MDict v1.2, v2.0, v3.0. Needs `zlib`, `liblzma`, `libsodium`.

### 6.6. Babylon

```
data/packs/babylon-tatar/
├── manifest.txt
└── tatar.bgl
```

Blocks are gzip-compressed; parser derived from GoldenDict.

### 6.7. Zim

```
data/packs/zim-tatar/
├── manifest.txt
└── tatar.zim
```

Two modes:

- `linked` — direct API via `libzim`.
- `external` — `zimsearch` / `zimdump` via `popen()`.

Force with `NASIYRI_ZIM_MODE=linked|external`.

### 6.8. Hunspell

```
data/packs/hunspell-tatar/
├── manifest.txt
├── tatar.aff
└── tatar.dic
```

Hunspell provides **spell checking and morphology**, not translations. Its
`analyze()` output is used to split suffixes more accurately than the
heuristic table.

---

## 7. File formats

### Import

| Extension | Parser | Behaviour |
| :--- | :--- | :--- |
| `.txt` | built-in | UTF-8 plain text |
| `.md` | built-in | strips `#` headers, ` ``` ` code fences |
| `.tex` | built-in | strips `\section{…}`, `\textbf{…}`, `% comments` |
| `.odt` | LibreOffice | `soffice --headless --convert-to txt` |
| `.rdf` | built-in | reads `<nasiyri:body>` |
| `.html` | `libnasiyri_html` | tag stripping, entity decoding |

### Export

| Extension | Writer | Notes |
| :--- | :--- | :--- |
| `.txt` | built-in | UTF-8 |
| `.md` | built-in | text as-is |
| `.tex` | built-in | full document with `\usepackage{fontspec}` |
| `.odt` | LibreOffice | `soffice --headless --convert-to odt` |
| `.rdf` | built-in | RDF/XML with `<nasiyri:body>` |
| `.html` | `libnasiyri_html` | HTML5, RTL, Noto Naskh Arabic |

If LibreOffice is not installed, `.odt` export falls back to `.txt` with a
warning in the status line. If `libnasiyri_html.so` is missing, `.html` is
disabled; other formats are unaffected.

---

## 8. Performance

Benchmarked on a 4-core machine with a 10 000-word dictionary, 50-word input:

| Operation | Time |
| :--- | ---: |
| `transliterate_text` | 0.8 ms |
| `trans_dict_find` (×50) | 0.025 ms |
| `spell_check` (×50) | 4 ms |
| `suggest_find` (×50) | 5 ms |
| Startup (10 packs) | 0.4 s |

### Run the benchmark

```bash
make bench
./nasiyri --bench
```

Output:

```
translit: 0.80 ms/run
suggest:  5.00 ms/run
```

### What makes it fast

| Optimization | Effect |
| :--- | :--- |
| `GHashTable` index in `TransDict`/`SpellDict` | 100× lookup |
| Length bucketing + banded Levenshtein | 50–100× suggest/spell |
| Single `g_utf8_to_ucs4_fast` per word | 1.8× translit |
| `-O3 -flto -fno-plt` | 1.2–1.4× overall |
| Async dictionary loading (`GTask`) | 5–8× startup |
| `g_string_sized_new()` for output | reduces reallocs |

### Profile

```bash
perf record -g ./nasiyri --bench
perf report
```

or

```bash
valgrind --tool=callgrind ./nasiyri --bench
kcachegrind callgrind.out.*
```

---

## 9. Configuration

### Environment variables

| Variable | Default | Meaning |
| :--- | :--- | :--- |
| `NASIYRI_LIB_DIR` | `.` | Where to look for `libnasiyri_*.so` |
| `NASIYRI_DATA_DIR` | `data/` | Where to look for `dict.csv`, `packs/` |
| `NASIYRI_ZIM_MODE` | `auto` | `linked` / `external` / `auto` |
| `NASIYRI_LOG` | `0` | `1` = verbose logging to stderr |

### User files

| Path | Purpose |
| :--- | :--- |
| `~/.config/nasiyri/settings.ini` | Window size, last directory, toggles |
| `~/.local/share/nasiyri/packs/` | User-installed dictionary packs |

### Reset to defaults

```bash
rm -rf ~/.config/nasiyri ~/.local/share/nasiyri
```

---

## 10. Keyboard shortcuts

| Shortcut | Action |
| :--- | :--- |
| `Ctrl+Enter` | Transliterate |
| `Ctrl+Shift+C` | Copy whole result |
| `Ctrl+O` | Import file |
| `Ctrl+S` | Export file |
| `Ctrl+Q` | Quit |
| `Ctrl+Del` | Clear input |
| `Ctrl+X` / `Ctrl+C` / `Ctrl+V` | Cut / copy / paste selection |
| `Ctrl+Shift+H` | Toggle harakat |
| `Ctrl+Shift+K` | Toggle spell check |

---

## 11. FAQ

**Q: The Arabic text shows as `□□□`.**
Install an Arabic-capable font (Noto Naskh Arabic, Amiri, etc.). See
[INSTALL.md §1](INSTALL.md#1-requirements).

**Q: My `.odt` file is not imported.**
LibreOffice is required. Install `libreoffice-writer`, or export as `.txt`
first. See [INSTALL.md §9](INSTALL.md#9-troubleshooting).

**Q: A word is translated wrong.**
Add it to `data/dict.csv` (priority 100) or to a pack's `trans.csv`. The
dictionary always wins over rules.

**Q: How do I add a new suffix?**
Edit `g_suffixes[]` in `translit.c`, rebuild. The table is checked
longest-first.

**Q: Why is `Е` at the start of `егет` rendered as `ي` but `Е` in the middle
disappears?**
Rule from TZ §3.1.1. See [§4 Letter rules](#4-letter-rules).

**Q: Does Nasiyri do reverse transliteration (İske İmlya → Cyrillic)?**
No. It only detects Arabic input and passes it through unchanged. Reverse
transliteration is out of scope.

**Q: Can I use it on Windows?**
Yes, via MSYS2 / MinGW-w64. See [INSTALL.md §6](INSTALL.md#6-windows).

**Q: Is there a CLI?**
Not yet. Planned for v1.2 (`nasiyri --input file.txt --output out.tex`).
The `--bench` mode is already available.

**Q: Why GPL?**
Because Nasiyri links against `libzim` (GPL-2.0+) and GoldenDict's Babylon
parser (GPL-3.0+). See [README.md §License](README.md#license).

---

**Nasiyri 1.1** · [README](README.md) · [INSTALL](INSTALL.md) · GPL-3.0-or-later