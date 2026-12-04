# Nasiyri

A desktop tool for transliterating Tatar text from Cyrillic into the Arabic
script **İske İmlya** (иске имлә), with built-in spell checking, suffix
analysis, hardness detection, and optional vocalization (harakat).

---

## English

### Overview

**Nasiyri** (from *насыйри*, "Nasiri") converts modern Tatar text written in
the Cyrillic alphabet into the historical Arabic-based orthography known as
**İske İmlya**. The program is intentionally small and local: a minimal GTK+ 3
window, two CSV data files, and a set of isolated rule libraries. No network
access, no telemetry, no database server.

### Features

- Transliteration of Cyrillic Tatar → Arabic script (İske İmlya).
- Dictionary lookup for **borrowed** words and **exceptions** (fast path).
- Suffix/ending analysis using a single unified İske İmlya standard.
- Independent rule libraries for the letters **Е** and **Ы** (TZ §3.3).
- **Hardness / softness** detection per word, changing the mapping of
  **т, с, к, г** (`ط/ص/ق/غ` vs `ت/س/ك/گ`).
- Optional **harakat** (vowel diacritics) on the output.
- Built-in **spell checker** for Cyrillic input:
  `UNKNOWN_WORD`, `INVALID_CHAR`, `MIXED_SCRIPT`, with up to 3 suggestions
  via Levenshtein distance ≤ 2.
- Copy-to-clipboard, status line, RTL rendering of the Arabic pane.

### Requirements

- **GTK+ 3** development headers
- **GCC**, **make**, **pkg-config**
- An Arabic-capable font: *Noto Naskh Arabic*, *Amiri*, *Scheherazade New*,
  or *Traditional Arabic*.

Install on Debian/Ubuntu:

```bash
sudo apt install build-essential libgtk-3-dev pkg-config \
                 fonts-noto-core fonts-noto-arabic
```

### Building

```bash
make            # produces ./nasiyri
./nasiyri       # run from the project root (needs data/*.csv)
```

### Usage

1. Type or paste Cyrillic Tatar text in the top pane.
2. Toggle **Добавлять огласовки** ("Add harakat") and
   **Проверять орфографию** ("Check spelling") as needed.
3. Press **Транслитерировать** ("Transliterate").
4. The İske İmlya output appears in the RTL pane; any spelling issues are
   listed below it.
5. Use **Копировать** ("Copy") to copy the result.

### How It Works — Algorithm

The transliteration pipeline is linear and deterministic:

```
input text
    │
    ▼
[1] tokenization ─────────────────────────► non-word chars copied verbatim
    │
    ▼
[2] spell checking (optional) ────────────► list of errors (does not block)
    │
    ▼
[3] dictionary lookup ────────────────────► if found: take Arabic form, done
    │ (not found)
    ▼
[4] hardness detection  ──► is_hard ∈ {true,false}
    │
    ▼
[5] suffix analysis ──────► if suffix matched: transliterate stem only
    │                       and append the Arabic suffix as one unit
    ▼
[6] letter-by-letter transliteration
    │   ├─ Е   → rules_E(pos)          (rule_e.c)
    │   ├─ Ы   → rules_Y(pos)          (rule_y.c)
    │   └─ other → rules_base(c, is_hard)   (rules_base.c)
    │
    ▼
[7] harakat insertion (optional)
    │
    ▼
output İske İmlya
```

#### Step 1 — Tokenization

The input is scanned with `g_utf8_get_char` / `g_utf8_next_char`; every maximal
run of letters is treated as a word. Everything else (spaces, digits,
punctuation) is copied unchanged to the output.

#### Step 2 — Spell checking (optional)

For each word, `spell_check()` (in `spellchecker.c`) tries to classify it as:

| Code            | Meaning                                                    |
|-----------------|------------------------------------------------------------|
| `MIXED_SCRIPT`  | Cyrillic + Latin/Arabic mixed in one token                 |
| `INVALID_CHAR`  | Character outside the Tatar Cyrillic alphabet              |
| `UNKNOWN_WORD`  | Word absent from `data/spell_dict.csv`                     |

For `UNKNOWN_WORD`, up to three candidates are returned whose Levenshtein
distance (computed on Unicode code points) is ≤ 2. Errors are shown in the
GUI but **never block** the transliteration.

#### Step 3 — Dictionary lookup

If the word is found in `data/dict.csv`, its Arabic form is returned directly
and steps 4–6 are skipped. This implements the priority of the dictionary over
general rules for **borrowed** words and **exceptions** (TZ §3.4).

CSV format:

```csv
кириллица,иске_имля,тип
китап,كتاب,borrowed
ыр,ور,exception
```

#### Step 4 — Hardness detection

`word_is_hard()` (in `hardness.c`) scans the word:

- If it contains any of **а, о, у, ы** → **hard** (`is_hard = true`).
- Otherwise → **soft** (`is_hard = false`).

The result changes how four consonants are transliterated:

| Cyrillic | Hard (твёрдое) | Soft (мягкое) |
|----------|----------------|----------------|
| **т**    | `ط`            | `ت`            |
| **с**    | `ص`            | `س`            |
| **к**    | `ق`            | `ك`            |
| **г**    | `غ`            | `گ`            |

Example: `таш` → `طاش` (hard), `тимер` → `تيمر` (soft).

#### Step 5 — Suffix analysis

Before transliterating letter-by-letter, `find_suffix()` in `translit.c`
checks whether the word ends with one of the standardized suffixes
(`-лар/-ләр`, `-ның/-нең`, `-га/-гә`, `-да/-дә`, `-тан/-тән`, `-сы/-се`, …).
If a suffix matches, the stem is transliterated letter-by-letter and the
Arabic suffix form is appended as a single block. This prevents the same
suffix from being re-derived by letter rules in different words.

#### Step 6 — Letter-by-letter transliteration

Each remaining character is translated by one of three independent libraries:

- `rule_e.c` — **Е** (TZ §3.1.1)
- `rule_y.c` — **Ы** (TZ §3.1.2)
- `rules_base.c` — all other letters; for `т, с, к, г` consult `is_hard`

Position within the word (`POS_START`, `POS_MIDDLE`, `POS_END`,
`POS_SINGLE`) is determined once from the word length, and passed to the
rule function so that context-sensitive letters can behave correctly.

#### Step 7 — Harakat insertion (optional)

When "Добавлять огласовки" is enabled, mid-word **Е** and **Ы** produce no
consonant letter but a *kasra* (`U+0650`) instead, restoring the vowel on the
preceding consonant. Harakat are UTF-8 byte sequences, and can be extended to
other vowels by editing the corresponding rule files.

### Letter Rules

#### `rule_e.c` — the letter **Е** (TZ §3.1.1)

| Position | Output                       |
|----------|------------------------------|
| start    | `ي`                          |
| end      | `ي`                          |
| single   | `ي`                          |
| middle   | *(no letter; harakat only)*  |

#### `rule_y.c` — the letter **Ы** (TZ §3.1.2)

| Position | Output                       |
|----------|------------------------------|
| start    | `ا`                          |
| end      | `ئ`                          |
| single   | `ا`                          |
| middle   | *(no letter; harakat only)*  |

#### `rules_base.c` — remaining letters

Consonants are mapped one-to-one (`б→ب`, `д→د`, `ж→ژ`, `ң→ڭ`, …); the four
"contextual" consonants (`т, с, к, г`) consult `is_hard`. Vowels:
`а/ә/э→ا`, `о/ө/у/ү→و`, `и→ي`, `ю→يو`, `я→يا`, `ё→يو`.

### Data Files

| File                    | Purpose                                              |
|-------------------------|------------------------------------------------------|
| `data/dict.csv`         | Dictionary: `cyrillic,arabic,type`                   |
| `data/spell_dict.csv`   | One Cyrillic word per line (with optional header)    |

Both are plain UTF-8 CSV and can be extended by hand without recompiling.

### Project Structure

```
nasiyri/
├── Makefile
├── main.c            – GTK+ 3 UI and glue
├── translit.c/.h     – pipeline: dict → hardness → suffix → letters
├── rules_base.c      – base letter table (context-sensitive т/с/к/г)
├── rule_e.c          – rule library for Е
├── rule_y.c          – rule library for Ы
├── hardness.c/.h     – word_is_hard()
├── dict.c/.h         – CSV dictionary loader
├── spellchecker.c/.h – spell checking and suggestions
├── types.h           – position enum, harakat macros
├── data/
│   ├── dict.csv
│   └── spell_dict.csv
└── README.md
```

### Limitations

- Only Cyrillic → İske İmlya; reverse transliteration is out of scope.
- Harakat are currently emitted only for mid-word Е and Ы; other vowels
  remain unvocalized.
- Classification (borrowed / Tatar / exception) relies entirely on the CSV
  dictionaries; no morphological analyzer is implemented.
- The transliteration of historical orthography is intentionally rule-based;
  lexical precision depends on the quality of `data/dict.csv`.

---

## Татарча

### Кереш

**Nasiyri** — татар телендәге кирилл текстны **иске имлә** дип аталган
гарәп графикасына күчерү өчен кечкенә өстәл программасы. Программа
локал рәвештә эшли: GTK+ 3 нигезендәге минималь тәрәзә, ике CSV
мәгълүмат файлы һәм аерым кагыйдәләр китапханәләре. Челтәргә керү,
телеметрия, мәгълүмат базасы — юк.

### Мөмкинлекләр

- Кирилл татар текстны гарәп графикасына (иске имлә) күчерү.
- **Керем** сүзләр һәм **искәрмә** сүзләр өчен сүзлектән эзләү (тиз юл).
- Бердәм иске имлә стандарты буенча **кушымчаларны** анализлау.
- **Е** һәм **Ы** хәрефләре өчен аерым кагыйдә китапханәләре (ТЗ §3.3).
- Һәр сүз өчен **катылык / йомшаклык** билгеләү: **т, с, к, г** хәрефләренең
  язылышы үзгәрә (`ط/ص/ق/غ` яки `ت/س/ك/گ`).
- Чыгышта **огласовкалар** (харакатлар) кую мөмкинлеге (өстәмә).
- Керем текстны тикшерү өчен **орфография тикшерүче**:
  `UNKNOWN_WORD`, `INVALID_CHAR`, `MIXED_SCRIPT` хаталары, Левинштейн
  ераклыгы ≤ 2 булган 3 вариантка кадәр тәкъдим.
- Нәтиҗәне буферга күчерү, халәт юлы, гарәп тәрәзәсендә RTL күрсәтү.

### Таләпләр

- **GTK+ 3** өчен development башлыклары
- **GCC**, **make**, **pkg-config**
- Гарәп язуын күрсәтә торган шрифт: *Noto Naskh Arabic*, *Amiri*,
  *Scheherazade New* яки *Traditional Arabic*.

Debian/Ubuntu өчен урнаштыру:

```bash
sudo apt install build-essential libgtk-3-dev pkg-config \
                 fonts-noto-core fonts-noto-arabic
```

### Җыю

```bash
make            # ./nasiyri файлын булдыра
./nasiyri       # проектның тамырыннан эшләтеп җибәрергә (data/*.csv кирәк)
```

### Куллану

1. Өске кырга кирилл татар текстны языгыз яки өстәгез.
2. Кирәк булса, **«Добавлять огласовки»** (харакатлар кушу) һәм
   **«Проверять орфографию»** (орфография тикшерү) флажокларын көйләгез.
3. **«Транслитерировать»** төймәсенә басыгыз.
4. Иске имлә нәтиҗәсе уңнан-сулга тәрәзәдә күренә; орфография хаталары
   астындагы өлкәдә күрсәтелә.
5. **«Копировать»** төймәсе белән нәтиҗәне буферга күчерегез.

### Эшләү принцибы — Алгоритм

Күчерү процессы сызыклы һәм детерминистик:

```
керем текст
    │
    ▼
[1] токенлаштыру ─────────────────────────► сүз булмаган символлар турыдан-туры
    │
    ▼
[2] орфография тикшерү (өстәмә) ──────────► хаталар исемлеге (блокламый)
    │
    ▼
[3] сүзлектән эзләү ──────────────────────► табылса: гарәп формасын алабыз, тәмам
    │ (табылмады)
    ▼
[4] катылык/йомшаклык билгеләү ──► is_hard ∈ {true,false}
    │
    ▼
[5] кушымчаларны анализлау ──────► кушымча табылса: нигезне генә күчерәбез,
    │                              гарәп кушымчасын бер блок итеп өстибез
    ▼
[6] хәрефләп күчерү
    │   ├─ Е   → rules_E(pos)          (rule_e.c)
    │   ├─ Ы   → rules_Y(pos)          (rule_y.c)
    │   └─ калганнары → rules_base(c, is_hard)   (rules_base.c)
    │
    ▼
[7] харакатлар кую (өстәмә)
    │
    ▼
чыгыш иске имлә
```

#### 1 нче адым — Токенлаштыру

Керем `g_utf8_get_char` / `g_utf8_next_char` белән укыла; хәрефләрнең һәр
тоташ өлеше бер сүз дип карала. Калганнары (буш урыннар, саннар,
тыныш билгеләре) чыгышка үзгәрмичә күчерелә.

#### 2 нче адым — Орфография тикшерү (өстәмә)

`spellchecker.c` эчендәге `spell_check()` һәр сүзне болай бүлә:

| Код             | Мәгънәсе                                              |
|-----------------|--------------------------------------------------------|
| `MIXED_SCRIPT`  | Бер сүздә кирилл + латин/гарәп хәрефләре кушылган     |
| `INVALID_CHAR`  | Татар кирилл әлифбасына кермәгән символ               |
| `UNKNOWN_WORD`  | Сүз `data/spell_dict.csv` эчендә юк                    |

`UNKNOWN_WORD` өчен Unicode код нокталары нигезендә Левинштейн ераклыгы
≤ 2 булган 3 вариантка кадәр тәкъдим ителә. Хаталар GUI-да күрсәтелә,
ләкин күчерүне **һич тоткарламый**.

#### 3 нче адым — Сүзлектән эзләү

Әгәр сүз `data/dict.csv` эчендә табылса, аның гарәп формасы турыдан-туры
кайтарыла, 4–6 нчы адымнар үткәрелми. Бу — **керем** сүзләр һәм
**искәрмәләр** өчен сүзлекнең гомуми кагыйдәләрдән өстенлеге (ТЗ §3.4).

CSV форматы:

```csv
кириллица,иске_имля,тип
китап,كتاب,borrowed
ыр,ور,exception
```

#### 4 нче адым — Катылык / йомшаклык билгеләү

`hardness.c` эчендәге `word_is_hard()` сүзне тикшерә:

- Эчендә **а, о, у, ы** булса → **каты** (`is_hard = true`).
- Юк икән → **йомшак** (`is_hard = false`).

Нәтиҗә дүрт тартыкның язылышын үзгәртә:

| Кирилл | Каты сүз | Йомшак сүз |
|--------|----------|-------------|
| **т**  | `ط`      | `ت`         |
| **с**  | `ص`      | `س`         |
| **к**  | `ق`      | `ك`         |
| **г**  | `غ`      | `گ`         |

Мисал: `таш` → `طاش` (каты), `тимер` → `تيمر` (йомшак).

#### 5 нче адым — Кушымчаларны анализлау

Хәрефләп күчерү алдыннан `translit.c` эчендәге `find_suffix()` сүзнең
стандарт кушымчаларның берсе белән тәмамлануын тикшерә
(`-лар/-ләр`, `-ның/-нең`, `-га/-гә`, `-да/-дә`, `-тан/-тән`, `-сы/-се`, …).
Кушымча табылса, нигез хәрефләп күчерелә, ә гарәп кушымчасы бер блок
итеп өстәлә. Бу кушымчаның төрле сүзләрдә төрлечә язылуын булдырмый.

#### 6 нчы адым — Хәрефләп күчерү

Калган һәр хәреф өч мөстәкыйль китапханәнең берсе белән күчерелә:

- `rule_e.c` — **Е** (ТЗ §3.1.1)
- `rule_y.c` — **Ы** (ТЗ §3.1.2)
- `rules_base.c` — калган хәрефләр; `т, с, к, г` өчен `is_hard` кулланыла

Сүздәге урын (`POS_START`, `POS_MIDDLE`, `POS_END`, `POS_SINGLE`) сүз
озынлыгыннан бер тапкыр билгеләнә һәм кагыйдә функциясенә тапшырыла —
шуннан контекстка бәйле хәрефләр дөрес эшли.

#### 7 нче адым — Харакатлар кую (өстәмә)

«Добавлять огласовки» кушылган булса, сүз уртасындагы **Е** һәм **Ы**
тартык хәреф бирми, ә *кәсрә* (`U+0650`) бирә — бу алдагы тартыкта
сузыкны торгыза. Харакатлар — UTF-8 байт эзлеклелекләре; аларны башка
сузыкларга да җәелдерергә мөмкин (тиешле кагыйдә файлын үзгәртеп).

### Хәреф кагыйдәләре

#### `rule_e.c` — **Е** хәрефе (ТЗ §3.1.1)

| Урыны    | Нәтиҗә                        |
|----------|--------------------------------|
| башы     | `ي`                            |
| ахыры    | `ي`                            |
| берүзе   | `ي`                            |
| уртасы   | *(хәреф юк; бары тик харакат)* |

#### `rule_y.c` — **Ы** хәрефе (ТЗ §3.1.2)

| Урыны    | Нәтиҗә                        |
|----------|--------------------------------|
| башы     | `ا`                            |
| ахыры    | `ئ`                            |
| берүзе   | `ا`                            |
| уртасы   | *(хәреф юк; бары тик харакат)* |

#### `rules_base.c` — калган хәрефләр

Тартыклар бер-берсенә туры килә (`б→ب`, `д→د`, `ж→ژ`, `ң→ڭ`, …); дүрт
«контекстлы» тартык (`т, с, к, г`) `is_hard` карый. Сузыклар:
`а/ә/э→ا`, `о/ө/у/ү→و`, `и→ي`, `ю→يو`, `я→يا`, `ё→يو`.

### Мәгълүмат файллары

| Файл                    | Максаты                                              |
|-------------------------|-------------------------------------------------------|
| `data/dict.csv`         | Сүзлек: `кириллица,гарәп,тип`                         |
| `data/spell_dict.csv`   | Бер юлда бер кирилл сүз (өстәмә башлык рөхсәт ителә)   |

Икесе дә — гади UTF-8 CSV; коды кабат төзмыйча кулдан тулыландырырга мөмкин.

### Проект төзелеше

```
nasiyri/
├── Makefile
├── main.c            – GTK+ 3 интерфейсы һәм бәйләнеш
├── translit.c/.h     – төп процесс: сүзлек → катылык → кушымча → хәрефләр
├── rules_base.c      – төп хәреф таблицасы (т/с/к/г контекстлы)
├── rule_e.c          – Е өчен кагыйдә китапханәсе
├── rule_y.c          – Ы өчен кагыйдә китапханәсе
├── hardness.c/.h     – word_is_hard()
├── dict.c/.h         – CSV сүзлек йөкләгеч
├── spellchecker.c/.h – орфография тикшерү һәм тәкъдимнәр
├── types.h           – урын санамы, харакат макрослары
├── data/
│   ├── dict.csv
│   └── spell_dict.csv
└── README.md
```

### Чикләүләр

- Бары тик кириллдан иске имләгә; кире күчерү каралмаган.
- Харакатлар хәзерге вакытта бары тик сүз уртасындагы Е һәм Ы өчен генә
  куела; калган сузыклар огласовкасыз кала.
- Классификация (керем / татар / искәрмә) тулысынча CSV сүзлекләргә
  таяна; морфологик анализатор тормышка ашырылмаган.
- Тарихи орфографияне күчерү кагыйдәләргә нигезләнгән; лексик төгәллек
  `data/dict.csv` сыйфатына бәйле.