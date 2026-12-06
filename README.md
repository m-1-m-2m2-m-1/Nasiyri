# Nasiyri

**Tatar Cyrillic → İske İmlya transliterator with dictionaries, spell checking, and multi-format I/O.**

Nasiyri converts modern Tatar text written in Cyrillic into the historical
Arabic-based orthography **İske İmlya** (иске имлә). It combines rule-based
transliteration with dictionary lookup, morphological analysis (via Hunspell),
and support for six external dictionary formats. The GUI is intentionally
minimal: a single GTK+ 3 window, one toolbar, four panes, one status line.

> **License:** GPL-3.0-or-later. See [`LICENSE`](LICENSE) and [`COPYING`](COPYING).
> **Version:** 1.1 (2026)
> **Languages:** English · [Татарча](#татарча)

---

## Table of contents

1. [Features](#1-features)
2. [Requirements](#2-requirements)
3. [Installation](#3-installation)
4. [Building from source](#4-building-from-source)
5. [Usage](#5-usage)
6. [How it works — algorithm](#6-how-it-works--algorithm)
7. [Dictionary formats](#7-dictionary-formats)
8. [File formats](#8-file-formats)
9. [Configuration](#9-configuration)
10. [Project structure](#10-project-structure)
11. [Troubleshooting](#11-troubleshooting)
12. [License & third-party](#12-license--third-party)
13. [Contributing](#13-contributing)
14. [Татарча](#татарча)

---

## 1. Features

### Transliteration
- Rule-based Cyrillic → İske İmlya conversion.
- **Vowel library** — all 9 Tatar vowels (`а ә и ы е у ү о ө`) in three
  positions (start / middle / end) and two modes (with / without harakat).
- **Hardness detection** — words containing `а, о, у, ы` are *hard*
  (`т→ط, с→ص, к→ق, г→غ`); otherwise *soft* (`т→ت, с→س, к→ك, г→گ`).
- **Suffix analysis** — unified İske İmlya standard for `-лар/-ләр`,
  `-ның/-нең`, `-га/-гә`, `-да/-дә`, `-тан/-тән`, `-сы/-се`, …
- **Җ → ج** and all base consonants.
- **Digits** `0–9` → Eastern Arabic-Indic `۰–۹`.
- **Punctuation** `, ; ?` → `، ؛ ؟`.

### Dictionary & spell checking
- Built-in CSV dictionaries (`data/dict.csv`, `data/spell_dict.csv`).
- **External dictionary formats:**
  - **StarDict** (`.ifo` / `.idx` / `.dict[.dz]`)
  - **ABBYY Lingvo** (`.dsl`, `.lsd` via `lsd2dsl`)
  - **MDict** (`.mdx`)
  - **Babylon** (`.bgl`)
  - **Zim** (`.zim`, via `libzim` or `zimsearch`)
  - **Hunspell** (`.aff` + `.dic`) — spell checking and morphology
- **Spell checker** — flags `UNKNOWN_WORD`, `INVALID_CHAR`, `MIXED_SCRIPT`
  with up to 3 Levenshtein ≤ 2 suggestions.
- **Similar words** — finds near-matches in the dictionaries and shows their
  İske İmlya forms.
- **Script detection** — uses `g_unichar_get_script()` to distinguish
  Cyrillic / Arabic / mixed words; Arabic words pass through unchanged.

### File I/O
- **Read / write:** TXT, Markdown, LaTeX, RDF/XML, HTML
- **Read / write:** ODT (via LibreOffice headless)
- **Read:** StarDict / Lingvo / MDict / Babylon / Zim / Hunspell
  (see §7)

### GUI
- Menus: **Файл · Төзәтү · Күренеш · Ярдәм**
- Toolbar: **Кертү · Чыгару · Хәрәкәтләр · Тикшерү · Иске имләгә күчерү ·
  Күчереп алу · Чистарту**
- Four panes: input (Cyrillic), output (RTL İske İmlya), spelling errors,
  similar words.
- Toggle harakat on/off from button, menu, or both.

---

## 2. Requirements

### Runtime
- **GTK+ 3** (≥ 3.22)
- **GLib** (≥ 2.56, includes `GModule`)
- An Arabic-capable font:
  - **Noto Naskh Arabic** (recommended), or
  - **Amiri**, **Scheherazade New**, or **Traditional Arabic**

### Optional (enabled at build time if present)
| Dependency | Purpose | Typical package |
| :--- | :--- | :--- |
| `libhunspell` | morphology / spell checking | `libhunspell-dev` |
| `libzim` | Zim reader | `libzim-dev` |
| `libstardict` (gfxprim) | StarDict reader | build from source |
| `libreoffice` | ODT read/write | `libreoffice-writer` |
| `lsd2dsl` | `.lsd` → `.dsl` conversion | build from source |

### Build
- GCC (C11) or Clang
- `make`, `pkg-config`
- `zlib`, `liblzma` (MDict), `libsodium` (MDict encryption) — optional

### Install commands

**Debian / Ubuntu:**

```bash
sudo apt install build-essential pkg-config \
                 libgtk-3-dev libglib2.0-dev \
                 fonts-noto-core fonts-noto-arabic
# optional:
sudo apt install libhunspell-dev libzim-dev libreoffice-writer
```

**Fedora:**

```bash
sudo dnf install gcc make pkg-config gtk3-devel glib2-devel \
                 google-noto-sans-arabic-fonts
# optional:
sudo dnf install hunspell-devel zimlib-devel libreoffice-writer
```

**macOS (Homebrew):**

```bash
brew install gtk+3 glib pkg-config hunspell
# optional:
brew install zim-tools
```

**Windows (MSYS2 / MinGW-w64):**

```bash
pacman -S mingw-w64-x86_64-gtk3 mingw-w64-x86_64-toolchain \
          mingw-w64-x86_64-pkg-config
```

---

## 3. Installation

### From source (recommended)

```bash
git clone https://example.org/nasiyri.git
cd nasiyri
make                       # builds ./nasiyri
sudo make install          # installs to /usr/local/bin/nasiyri
```

`make install` copies the binary, `LICENSE`, and `COPYING` to
`/usr/local/share/doc/nasiyri/`.

### Pre-built packages

Download `nasiyri-1.1-x86_64.AppImage` (or `.deb`, `.rpm`, `.exe`) from the
release page. The AppImage bundles all non-system dependencies; the `.deb`
declares them via `Depends:`.

For self-contained builds:

```bash
make static                # builds ./nasiyri (static GLib/GTK is not recommended)
```

---

## 4. Building from source

### Default build (dynamic)

```bash
make
```

This produces `./nasiyri` and links against the GTK/GLib shared libraries.

### Build with optional backends

Each backend is auto-detected via `pkg-config` or header presence:

```bash
make HAVE_HUNSPELL=1 HAVE_ZIM=1
```

Or edit `Makefile` to force a backend on/off:

```makefile
HAVE_HUNSPELL := 1
HAVE_ZIM      := 0
```

### Debug build

```bash
make CFLAGS="-std=c11 -Wall -Wextra -O0 -g"
```

### Clean

```bash
make clean
```

### Build a distribution tarball

```bash
make dist                  # nasiyri-1.1-src.tar.gz
```

The tarball contains all sources, headers, `Makefile`, `LICENSE`, `COPYING`,
`THIRD_PARTY_LICENSES.md`, `README.md`, and `data/`.

---

## 5. Usage

### GUI

```bash
./nasiyri
```

1. Type or paste Tatar Cyrillic text into the top pane.
2. Toggle **Хәрәкәтләр** (harakat) and **Тикшерү** (spell checking) as
   needed — the buttons and the **Күренеш** menu stay in sync.
3. Click **Иске имләгә күчерү** (or press `Ctrl+Enter`).
4. The İske İmlya result appears in the RTL pane; spelling issues and
   dictionary suggestions are shown below.
5. **Күчереп алу** (or `Ctrl+Shift+C`) copies the whole result to the
   clipboard.

### Menu reference

| Menu | Item | Shortcut | Action |
| :--- | :--- | :--- | :--- |
| **Файл** | Кертү… | `Ctrl+O` | Import TXT/MD/TEX/ODT/RDF/HTML |
| | Чыгару… | `Ctrl+S` | Export to the chosen format |
| | Чыгу | `Ctrl+Q` | Quit |
| **Төзәтү** | Кисеп алу | `Ctrl+X` | Cut |
| | Күчереп алу | `Ctrl+C` | Copy selection |
| | Куеп кую | `Ctrl+V` | Paste |
| | Кертүне чистарту | `Ctrl+Del` | Clear input pane |
| **Күренеш** | Хәрәкәтләр | — | Toggle harakat |
| | Орфографияне тикшерү | — | Toggle spell check |
| **Ярдәм** | Программа турында | — | About dialog |

### Command line (planned in v1.2)

```bash
nasiyri --input file.txt --output out.tex --no-harakat
nasiyri --file input.odt --to html
```

---

## 6. How it works — algorithm

The pipeline is linear and deterministic. Every word goes through the same
steps; the order matters.

```
input text
    │
    ▼
[1] script detection ──────► Arabic word: pass through unchanged
    │                       Cyrillic / mixed: continue
    ▼
[2] tokenization ──────────► non-word chars copied verbatim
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
[7] suffix analysis ──────► if matched: transliterate stem only,
    │                       append Arabic suffix as one block
    ▼
[8] letter-by-letter
    │   ├─ vowel (а ә и ы е у ү о ө) → vowels.c
    │   ├─ Е in start/end → rule_e.c
    │   ├─ Ы in start/end → rule_y.c
    │   └─ other consonants → rules_base.c (with is_hard)
    │
    ▼
[9] harakat insertion (optional)
    │
    ▼
output İske İmlya
```

### Step 1 — Script detection

`script_detect.c` uses `g_unichar_get_script()`:

- All-Arabic word → return as-is (already İske İmlya).
- Mixed Cyrillic + Arabic → transliterate only Cyrillic parts.
- All-Cyrillic → normal pipeline.

### Step 5 — Dictionary lookup

Priority order:

1. Built-in `data/dict.csv` — **priority 100**
2. External CSV packs in `data/packs/*` — from `manifest.txt`
3. StarDict — 80
4. Lingvo — 70
5. MDict — 60
6. Babylon — 50
7. Zim — 40
8. Hunspell — *spell check only*, no translation

If no dictionary finds the word, the rules handle it.

### Step 6 — Hardness

```c
gboolean word_is_hard(const char *word);
/* TRUE if the word contains а, о, у, or ы */
```

| Cyrillic | Hard | Soft |
| :---: | :---: | :---: |
| т | `ط` | `ت` |
| с | `ص` | `س` |
| к | `ق` | `ك` |
| г | `غ` | `گ` |

Example: `таш` → `طاش` (hard), `тимер` → `تيمر` (soft).

### Step 7 — Suffixes

Before letter-by-letter conversion, `find_suffix()` (in `translit.c`) checks
whether the word ends with one of the standardized suffixes:

| Suffix | İske İmlya |
| :--- | :--- |
| `-лар` | `لار` |
| `-ләр` | `لەر` |
| `-ның` | `نىڭ` |
| `-нең` | `نېڭ` |
| `-га` | `غا` |
| `-гә` | `گە` |
| `-да` | `دا` |
| `-дә` | `دە` |
| `-тан` | `تان` |
| `-тән` | `تەن` |
| `-нан` | `نان` |
| `-нән` | `نەن` |
| `-мын` | `مىن` |
| `-мен` | `مېن` |
| `-сы` | `سى` |
| `-се` | `سې` |

If matched, the stem is transliterated letter-by-letter and the Arabic suffix
is appended as a single block.

### Step 8 — Letter-by-letter

Three independent rule libraries:

- `vowels.c` — 9 vowels × 3 positions × 2 modes (with / without harakat).
- `rule_e.c` — **Е**: `ي` at start/end, no letter in the middle.
- `rule_y.c` — **Ы**: `ا` at start, `ئ` at end, no letter in the middle.
- `rules_base.c` — consonants, `is_hard` for `т/с/к/г`, `җ→ج`.

Position (`POS_START`, `POS_MIDDLE`, `POS_END`, `POS_SINGLE`) is determined
once from word length.

### Step 9 — Harakat (optional)

- **Е** in the middle → kasra (`U+0650`).
- **Ы** in the middle → kasra.
- **О / Ө** in the middle → `وٓ`.
- Other vowels in start position have precomposed forms
  (`آ`, `إي۟`, `اُو۟`, …).

Turn off harakat to get the skeleton-only output.

### Example pipeline

Input: `Син кем? Китап 2024.`

```
[1] script:        Cyrillic (all words)
[2] tokenization:  ["Син", "кем", "Китап", "2024"]
[3] digits:        2024 → ۲۰۲۴
[4] punctuation:   ? → ؟ , . → .
[5] dict:          Китап → كتاب (from dict.csv)
[6] hardness:      Син = soft, кем = soft
[7] suffix:        нет
[8] letters:       Син → سين, кем → كەم
[9] harakat:       كەم stays كەم (е in middle)
```

Output: `سين كەم؟ كتاب ۲۰۲۴.`

---

## 7. Dictionary formats

### 7.1. Built-in CSV

**`data/dict.csv`** — `кириллица,иске_имля,тип`

```csv
кириллица,иске_имля,тип
китап,كتاب,borrowed
ыр,ور,exception
```

**`data/spell_dict.csv`** — one word per line:

```csv
word
бар
юк
китап
```

### 7.2. External CSV packs

`data/packs/<name>/`:

```
data/packs/islam/
├── manifest.txt      # name=Ислам, version=1.0, priority=10
├── trans.csv         # кириллица,иске_имля,тип
└── spell.csv         # word
```

### 7.3. StarDict (`.ifo` / `.idx` / `.dict[.dz]`)

Place a StarDict dictionary in `data/packs/<name>/`:

```
data/packs/tatar-stardict/
├── manifest.txt      # format=stardict, priority=80
├── tatar.ifo
├── tatar.idx
└── tatar.dict.dz
```

Requires `libstardict` (gfxprim). `.dict.dz` (dictzip) is decompressed
transparently via `zlib`.

### 7.4. ABBYY Lingvo (`.dsl` / `.lsd`)

**`.dsl`** — plain text, read directly:

```
data/packs/lingvo-tatar/
├── manifest.txt
└── tatar.dsl         # UTF-16LE or UTF-8, BOM-aware
```

**`.lsd`** — binary. Convert first:

```bash
lsd2dsl tatar.lsd tatar.dsl
```

Then place `tatar.dsl` in the pack directory. Automatic `.lsd` conversion is
planned for v1.2 (requires `lsd2dsl` in `PATH`).

### 7.5. MDict (`.mdx`)

```
data/packs/mdict-tatar/
├── manifest.txt
└── tatar.mdx
```

Requires `zlib`, `liblzma` (LZMA compression), `libsodium` (encryption).
MDict v1.2, v2.0, v3.0 are supported; encrypted dictionaries need
`libsodium`.

### 7.6. Babylon (`.bgl`)

```
data/packs/babylon-tatar/
├── manifest.txt
└── tatar.bgl
```

Signature `0x12340001` / `0x12340002`; blocks are gzip-compressed.
Parser derived from GoldenDict's `bgl_babylon.cc` (GPL-3.0+).

### 7.7. Zim (`.zim`)

```
data/packs/zim-tatar/
├── manifest.txt
└── tatar.zim
```

Two modes:

- **Linked** with `libzim` (GPL-2.0+) — direct API calls, fast.
- **Fallback** — external `zimsearch` / `zimdump` via `popen()`.

Set `NASIYRI_ZIM_MODE=linked` or `NASIYRI_ZIM_MODE=external` to force.

### 7.8. Hunspell (`.aff` + `.dic`)

```
data/packs/hunspell-tatar/
├── manifest.txt
├── tatar.aff
└── tatar.dic
```

Hunspell provides **spell checking and morphological analysis**, not
translations. Its `analyze()` output is used in `translit.c` to split
suffixes more accurately than the heuristic table.

### 7.9. `manifest.txt`

```ini
name=Ислам терминнары
version=1.0
priority=10
format=csv            # csv | stardict | lingvo | mdict | babylon | zim | hunspell
```

If `format` is omitted, Nasiyri auto-detects by file extension.

### 7.10. Priority table

| Source | Priority |
| :--- | :---: |
| `data/dict.csv` | 100 |
| CSV packs | from manifest |
| StarDict | 80 |
| Lingvo | 70 |
| MDict | 60 |
| Babylon | 50 |
| Zim | 40 |
| Hunspell | 30 (spell only) |

The first dictionary that returns a non-`NULL` result wins.

---

## 8. File formats

### Import

| Extension | Parser | Notes |
| :--- | :--- | :--- |
| `.txt` | UTF-8 | plain text |
| `.md` | own | strips `#` headers, ```code fences``` |
| `.tex` | own | strips `\section{…}`, `\textbf{…}`, `% comments` |
| `.odt` | LibreOffice | `soffice --headless --convert-to txt` |
| `.rdf` | own | reads `<nasiyri:body>` |
| `.html` | `libnasiyri_html` | tag stripping, entity decoding |

### Export

| Extension | Writer | Notes |
| :--- | :--- | :--- |
| `.txt` | own | UTF-8 |
| `.md` | own | text as-is |
| `.tex` | own | full document with `\usepackage{fontspec}` |
| `.odt` | LibreOffice | `soffice --headless --convert-to odt` |
| `.rdf` | own | RDF/XML with `<nasiyri:body>` |
| `.html` | `libnasiyri_html` | HTML5, RTL, Noto Naskh Arabic |

If LibreOffice is not installed, `.odt` export falls back to `.txt` with a
warning in the status line.

If `libnasiyri_html.so` is not present, `.html` is disabled; other formats
work as usual.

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

---

## 10. Project structure

```
nasiyri/
├── Makefile
├── README.md
├── LICENSE
├── COPYING
├── THIRD_PARTY_LICENSES.md
├── CONTRIBUTORS.md
│
├── main.c                    – GTK+ 3 UI
├── translit.c / .h           – pipeline
├── script_detect.c / .h      – Cyrillic / Arabic detection
├── types.h                   – LetterPos, HARAKAT_*
│
├── rules_base.c              – consonants (is_hard, җ→ج)
├── rule_e.c                  – Е rule
├── rule_y.c                  – Ы rule
├── vowels.c / .h             – 9 vowels × 3 positions × 2 modes
├── hardness.c / .h           – word_is_hard()
│
├── dict.c / .h               – built-in CSV loader
├── spellchecker.c / .h       – UNKNOWN_WORD / INVALID_CHAR / MIXED_SCRIPT
├── suggest.c / .h            – Levenshtein ≤ 2
│
├── digits.c / .h             – 0–9 → ۰–۹
├── punct.c / .h              – , ; ? → ، ؛ ؟
│
├── formats.c / .h            – TXT/MD/TEX/ODT/RDF/HTML
├── loader.c / .h             – GModule loader (legacy)
│
├── dict_manager.c            – unified backend manager
├── dict_backend.h            – backend interface
├── backend_stardict.c        – StarDict
├── backend_lingvo.c          – ABBYY Lingvo
├── backend_mdict.c           – MDict
├── backend_babylon.c         – Babylon
├── backend_zim.c             – Zim
├── backend_hunspell.c        – Hunspell
│
├── nasiyri_html.c / .h       – HTML shared library
├── nasiyri_dicts.c / .h      – CSV packs shared library
│
├── scripts/
│   └── add-spdx.sh           – bulk SPDX header inserter
│
└── data/
    ├── dict.csv              – built-in dictionary
    ├── spell_dict.csv        – built-in spell dictionary
    └── packs/                – external dictionary packs
        ├── islam/
        ├── tarihi/
        ├── hunspell-tatar/
        ├── stardict-tatar/
        └── ...
```

---

## 11. Troubleshooting

### Arabic text renders as tofu (`□□□`)

Install an Arabic-capable font:

```bash
sudo apt install fonts-noto-core fonts-noto-arabic
# or
sudo apt install fonts-amiri
```

The CSS in `main.c` already prefers *Noto Naskh Arabic*, *Amiri*,
*Scheherazade New*, *Traditional Arabic* in that order.

### ODT import/export fails

```bash
sudo apt install libreoffice-writer
which soffice                 # should print a path
```

If `soffice` is not on `PATH`, set it explicitly:

```bash
export PATH="/opt/libreoffice/program:$PATH"
```

### Hunspell not detected

```bash
pkg-config --exists hunspell && echo OK
sudo apt install libhunspell-dev
make clean && make HAVE_HUNSPELL=1
```

### Dictionaries are not loaded

```bash
NASIYRI_LOG=1 ./nasiyri         # verbose logging
ls data/packs/                   # each pack must have manifest.txt
```

A pack without `manifest.txt` is loaded with `priority=0` if it contains
`trans.csv` and/or `spell.csv`.

### Segmentation fault on startup

Make sure `data/dict.csv` exists or is empty:

```bash
touch data/dict.csv data/spell_dict.csv
./nasiyri
```

Nasiyri prints warnings for missing dictionaries but should not crash.

### `make` fails with "gtk+-3.0 not found"

```bash
pkg-config --cflags gtk+-3.0     # should print include flags
```

If empty — the development package is missing (see §2).

---

## 12. License & third-party

Nasiyri is **free software**: you can redistribute it and/or modify it under
the terms of the **GNU General Public License**, version 3 or later.

- Short notice: [`LICENSE`](LICENSE)
- Full text: [`COPYING`](COPYING)
- Third-party components and their licenses: [`THIRD_PARTY_LICENSES.md`](THIRD_PARTY_LICENSES.md)

GPL-3.0-or-later was chosen because Nasiyri links directly against
GPL-licensed libraries (`libzim`, GoldenDict's Babylon parser) and because
we want to keep the project — and every fork of it — open.

If you distribute **binaries**, you must also make the source code available.
`make dist` produces `nasiyri-1.1-src.tar.gz`, which satisfies this
requirement.

---

## 13. Contributing

1. Fork the repository.
2. Create a branch: `git checkout -b feature/your-feature`.
3. Add SPDX headers to new files (see `scripts/add-spdx.sh`).
4. Add tests under `tests/` (planned in v1.2).
5. Sign off your commits (`git commit -s`).
6. Open a pull request.

By submitting a pull request, you agree to license your contribution under
GPL-3.0-or-later and to the terms in [`CONTRIBUTORS.md`](CONTRIBUTORS.md).

---

## Татарча

**Nasiyri** — татар телендәге кирилл текстны **иске имлә** гарәп
графикасына күчерү өчен өстәл программасы. Программа бушлай тарала,
**GPL-3.0-or-later** лицензиясе астында.

### Мөмкинлекләр

- Кирилл → иске имлә күчерү (кагыйдәләр + сүзлекләр).
- Барлык 9 сузык (`а ә и ы е у ү о ө`) — өч урында, хәрәкәтле яки хәрәкәтсез.
- Катылык / йомшаклык: `т/с/к/г` → `ط/ص/ق/غ` яки `ت/س/ك/گ`.
- Кушымчаларны анализлау (`-лар/-ләр`, `-ның/-нең`, …).
- Цифрлар: `0–9` → `۰–۹`. Тыныш билгеләре: `, ; ?` → `، ؛ ؟`.
- **Сүзлек форматлары:** StarDict, Lingvo, MDict, Babylon, Zim, Hunspell.
- **Орфография тикшерү** һәм сүзлектән охшаш сүзләр табу.
- **Файл форматлары:** TXT, MD, TEX, ODT, RDF, HTML.

### Куллану

```bash
make
./nasiyri
```

Кирилл текстны өске кырга языгыз → **«Иске имләгә күчерү»** төймәсенә
басыгыз → нәтиҗә уңнан-сулга тәрәзәдә күренә.

### Хаталар турында

- Гарәп хәрефләре «квадрат» булып күренсә — `fonts-noto-arabic` куегыз.
- ODT эшләмәсә — `libreoffice-writer` куегыз.
- Сүзлекләр йөкләнмәсә — `NASIYRI_LOG=1 ./nasiyri`.

### Лицензия

Nasiyri — бушлай программа: **GPL-3.0-or-later**. Тулы текст:
[`COPYING`](COPYING). Өченче як китапханәләре:
[`THIRD_PARTY_LICENSES.md`](THIRD_PARTY_LICENSES.md).

---

**Nasiyri 1.1** · 2026 · GPL-3.0-or-later