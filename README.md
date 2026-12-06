# Nasiyri

**Tatar Cyrillic → İske İmlya transliterator.**

Rule-based converter with dictionaries (StarDict, Lingvo, MDict, Babylon, Zim,
Hunspell), spell checking, script detection, and multi-format I/O. One GTK+ 3
window, no network, no telemetry.

```
Син кем? Мин студент. Минем 2 китабым бар.
        ↓
سين كەم؟ مين ستۈدەنت. مينەم ۲ كتابىم بار.
```

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)
[![Version](https://img.shields.io/badge/version-1.1-green.svg)](CHANGELOG.md)

---

## Quick start

```bash
# Ubuntu / Debian
sudo apt install build-essential pkg-config libgtk-3-dev \
                 fonts-noto-core fonts-noto-arabic
make && ./nasiyri
```

Other platforms → **[INSTALL.md](INSTALL.md)** (Fedora, Arch, macOS, Windows, Docker).

Usage, shortcuts, algorithm, dictionary formats → **[MANUAL.md](MANUAL.md)**.

---

## Features

| Category | What it does |
| :--- | :--- |
| **Transliteration** | 9 vowels × 3 positions × 2 modes (harakat on/off). Hardness detection: `т/с/к/г → ط/ص/ق/غ` vs `ت/س/ك/گ`. Җ → ج. |
| **Suffixes** | 16 standardized endings (`-лар/-ләр`, `-ның/-нең`, `-га/-гә`, …) translated as blocks. |
| **Dictionaries** | Built-in CSV + external packs in 6 formats: **StarDict**, **Lingvo** (`.dsl`/`.lsd`), **MDict** (`.mdx`), **Babylon** (`.bgl`), **Zim** (`.zim`), **Hunspell** (`.aff`/`.dic`). |
| **Spell check** | `UNKNOWN_WORD`, `INVALID_CHAR`, `MIXED_SCRIPT` + up to 3 Levenshtein ≤ 2 suggestions. |
| **Script detection** | Distinguishes Cyrillic / Arabic / mixed per word. Arabic words pass through unchanged. |
| **Digits & punctuation** | `0–9 → ۰–۹`, `, ; ? → ، ؛ ؟`. |
| **File I/O** | Read: TXT, MD, TEX, ODT, RDF, HTML. Write: same + ODT via LibreOffice. |
| **Performance** | Hash-indexed dictionaries, banded Levenshtein, LTO. `translit_text` ~0.8 ms per 50-word text on a 10k-word dictionary. |

Full specification → **[MANUAL.md §3](MANUAL.md#3-algorithm)**.

---

## Documentation map

| File | Purpose |
| :--- | :--- |
| **[INSTALL.md](INSTALL.md)** | Per-platform installation, dependencies, build options, verification, uninstall. |
| **[MANUAL.md](MANUAL.md)** | GUI tour, algorithm, all rules, dictionary formats, config, performance, FAQ. |
| **[THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md)** | Every external library and its license. |
| **[CONTRIBUTORS.md](CONTRIBUTORS.md)** | Authors, upstream credits, contribution terms. |
| **[CHANGELOG.md](CHANGELOG.md)** | Version history. |

---

## Performance

Nasiyri is optimized for typical Tatar texts (50–500 words). Benchmarked with a
10 000-word dictionary on a 4-core machine:

| Operation | Time |
| :--- | ---: |
| `transliterate_text` (50 words) | 0.8 ms |
| Dictionary lookup (×50) | 0.025 ms |
| Spell check (×50) | 4 ms |
| Similar-words search (×50) | 5 ms |
| Startup (10 external packs) | 0.4 s |

Run locally: `make bench && ./nasiyri --bench`. Details → [MANUAL.md §8](MANUAL.md#8-performance).

---

## License

**GPL-3.0-or-later**. See [LICENSE](LICENSE) (short notice) and [COPYING](COPYING)
(full text). Third-party components in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

Because Nasiyri links against GPL-licensed libraries (`libzim`, GoldenDict's
Babylon parser), the whole project is GPL. If you distribute binaries, you
must also make sources available — `make dist` produces
`nasiyri-1.1-src.tar.gz`, which satisfies this requirement.

---

## Contributing

1. Fork → branch → PR.
2. New files need SPDX headers (`scripts/add-spdx.sh`).
3. Sign off commits (`git commit -s`).

See [CONTRIBUTORS.md](CONTRIBUTORS.md).

---

## Татарча

**Nasiyri** — татар телендәге кирилл текстны **иске имлә** гарәп графикасына
күчерү өчен программа. Бушлай, **GPL-3.0-or-later** лицензиясе астында.

**Тиз башлау:**

```bash
sudo apt install build-essential libgtk-3-dev fonts-noto-arabic
make && ./nasiyri
```

**Мөмкинлекләр:** 9 сузык × 3 урын, катылык/йомшаклык, кушымчалар, 6 сүзлек
форматы, орфография тикшерү, файл форматлары (TXT/MD/TEX/ODT/RDF/HTML).

**Тулы кулланма:** [MANUAL.md](MANUAL.md). **Урнаштыру:** [INSTALL.md](INSTALL.md).

---

**Nasiyri 1.1** · 2026 · [github.com/example/nasiyri](https://github.com/example/nasiyri)