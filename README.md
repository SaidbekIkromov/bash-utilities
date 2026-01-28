# Simple Bash Utils — `s21_cat` / `s21_grep`

Educational re-implementation of two classic Unix text utilities in **C (C11)**:

- `s21_cat` — аналог `cat`
- `s21_grep` — аналог `grep` (POSIX regex)

This project was created as part of the School 21 curriculum to practice structured programming, CLI argument parsing, file I/O, and regular expressions.

---

## Project Structure

- `src/cat/` — sources + Makefile for `s21_cat`
- `src/grep/` — sources + Makefile for `s21_grep`
- `src/.clang-format` — Google-based formatting configuration

---

## Build

### Build `s21_cat`

```bash
cd src/cat
make clean
make
```

### Build `s21_grep`

```bash
cd src/grep
make clean
make
```

---

## Usage

## `s21_cat`

```bash
./s21_cat [OPTION]... [FILE]...
```

Supported flags:
- `-b`, `--number-nonblank` — number non-empty lines
- `-n`, `--number` — number all lines
- `-s`, `--squeeze-blank` — squeeze multiple blank lines
- `-e` — show `$` at line ends (implies `-v`)
- `-E` — show `$` at line ends (no `-v`)
- `-t` — show tabs as `^I` (implies `-v`)
- `-T` — show tabs as `^I` (no `-v`)
- `-v` — show non-printable characters

Examples:

```bash
./s21_cat file.txt
./s21_cat -n file.txt
./s21_cat -bE file.txt
./s21_cat --squeeze-blank file.txt
```

---

## `s21_grep`

```bash
./s21_grep [OPTION]... PATTERN [FILE]...
```

Supported flags:
- `-e pattern` — pattern (can be used multiple times)
- `-f file` — take patterns from a file
- `-i` — ignore case
- `-v` — invert match
- `-c` — print count of matching lines
- `-l` — print matching filenames only
- `-n` — print line numbers
- `-h` — suppress filename prefix
- `-s` — suppress error messages
- `-o` — print only matching parts (not together with `-v`)

Examples:

```bash
./s21_grep "foo" file.txt
./s21_grep -in "hello" file1.txt file2.txt
./s21_grep -e "foo" -e "bar" file.txt
./s21_grep -f patterns.txt file.txt
./s21_grep -o "foo" file.txt
```

---

## How to Test (compare with system utilities)

The easiest way to demonstrate correctness is to compare output with the real `cat`/`grep`.

### `cat` comparison

```bash
diff <(cat -n file.txt) <(./src/cat/s21_cat -n file.txt)
diff <(cat -s file.txt) <(./src/cat/s21_cat -s file.txt)
```

### `grep` comparison (disable color)

GNU `grep` may highlight matches by default. Disable color for a fair comparison:

```bash
diff <(grep --color=never -in "hello" file.txt) <(./src/grep/s21_grep -in "hello" file.txt)
diff <(grep --color=never -c "foo" file.txt) <(./src/grep/s21_grep -c "foo" file.txt)
```

---

## Style (clang-format)

This repo uses Google-based formatting via `src/.clang-format`.

Check formatting:

```bash
clang-format -n src/cat/s21_cat.c src/cat/s21_cat.h
clang-format -n src/grep/s21_grep.c src/grep/s21_grep.h
```

Format files in-place:

```bash
clang-format -i src/cat/s21_cat.c src/cat/s21_cat.h
clang-format -i src/grep/s21_grep.c src/grep/s21_grep.h
```

---

## Tech

- Language: **C (C11)**
- Compiler: `gcc`
- Regex: **POSIX regex** (`<regex.h>`)
- Build: Makefiles in `src/cat` and `src/grep`

---

## Disclaimer

Educational project. Not a full replacement for GNU `cat` / `grep`.


