#define _POSIX_C_SOURCE 200809L

#include "s21_grep.h"

void InitOptions(GrepOptions *opts) {
  opts->use_pattern = false;
  opts->ignore_case = false;
  opts->invert_match = false;
  opts->count_only = false;
  opts->files_only = false;
  opts->line_numbers = false;
  opts->no_filename = false;
  opts->suppress_err = false;
  opts->pattern_file = false;
  opts->only_matching = false;
  opts->pattern_count = 0;
  for (int i = 0; i < MAX_PATTERNS; i++) {
    opts->patterns[i] = NULL;
  }
}

int AddPattern(GrepOptions *opts, const char *pattern) {
  if (opts->pattern_count >= MAX_PATTERNS) {
    return -1;
  }
  opts->patterns[opts->pattern_count] = strdup(pattern);
  if (opts->patterns[opts->pattern_count] == NULL) {
    return -1;
  }
  opts->pattern_count++;
  return 0;
}

int LoadPatternsFromFile(GrepOptions *opts, const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    if (!opts->suppress_err) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    }
    return -1;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, sizeof(line), file) != NULL) {
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }
    if (AddPattern(opts, line) != 0) {
      fclose(file);
      return -1;
    }
  }

  fclose(file);
  return 0;
}

int ParseArgs(int argc, char *argv[], GrepOptions *opts) {
  int opt;
  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (opt) {
      case 'e':
        opts->use_pattern = true;
        if (AddPattern(opts, optarg) != 0) {
          return -1;
        }
        break;
      case 'i':
        opts->ignore_case = true;
        break;
      case 'v':
        opts->invert_match = true;
        break;
      case 'c':
        opts->count_only = true;
        break;
      case 'l':
        opts->files_only = true;
        break;
      case 'n':
        opts->line_numbers = true;
        break;
      case 'h':
        opts->no_filename = true;
        break;
      case 's':
        opts->suppress_err = true;
        break;
      case 'f':
        opts->pattern_file = true;
        if (LoadPatternsFromFile(opts, optarg) != 0) {
          return -1;
        }
        break;
      case 'o':
        opts->only_matching = true;
        break;
      default:
        PrintUsage(argv[0]);
        return -1;
    }
  }

  return optind;
}

int CompileRegex(regex_t *regex, GrepOptions *opts) {
  // Build combined pattern with alternation
  size_t total_len = 0;
  for (int i = 0; i < opts->pattern_count; i++) {
    total_len += strlen(opts->patterns[i]) + 3;  // +3 for "\\|" or "()"
  }
  total_len += 10;  // Extra padding

  char *combined = malloc(total_len);
  if (combined == NULL) {
    return -1;
  }

  combined[0] = '\0';
  for (int i = 0; i < opts->pattern_count; i++) {
    if (i > 0) {
      strcat(combined, "\\|");
    }
    strcat(combined, opts->patterns[i]);
  }

  int flags = REG_NEWLINE;
  if (opts->ignore_case) {
    flags |= REG_ICASE;
  }

  int result = regcomp(regex, combined, flags);
  free(combined);
  return result;
}

bool ProcessFile(const char *filename, FILE *file, GrepOptions *opts,
                 regex_t *regex, int file_count) {
  char line[MAX_LINE_LENGTH];
  int line_number = 0;
  int match_count = 0;
  bool file_matched = false;

  while (fgets(line, sizeof(line), file) != NULL) {
    line_number++;

    size_t len = strlen(line);
    bool has_newline = (len > 0 && line[len - 1] == '\n');
    if (has_newline) {
      line[len - 1] = '\0';
      len--;
    }

    regmatch_t match;
    int matched = (regexec(regex, line, 1, &match, 0) == 0);

    if (opts->invert_match) {
      matched = !matched;
    }

    if (matched) {
      match_count++;
      file_matched = true;

      if (opts->files_only) {
        continue;
      }

      if (!opts->count_only && !opts->files_only) {
        if (opts->only_matching && !opts->invert_match) {
          // Print only matched parts
          char *ptr = line;
          while (regexec(regex, ptr, 1, &match, 0) == 0) {
            if (file_count > 1 && !opts->no_filename) {
              printf("%s:", filename);
            }
            if (opts->line_numbers) {
              printf("%d:", line_number);
            }
            printf("%.*s\n", (int)(match.rm_eo - match.rm_so),
                   ptr + match.rm_so);
            ptr += match.rm_eo;
            if (*ptr == '\0' || match.rm_eo == 0) {
              break;
            }
          }
        } else {
          if (file_count > 1 && !opts->no_filename) {
            printf("%s:", filename);
          }
          if (opts->line_numbers) {
            printf("%d:", line_number);
          }
          printf("%s", line);
          if (has_newline || len > 0) {
            printf("\n");
          }
        }
      }
    }
  }

  if (opts->files_only && file_matched) {
    printf("%s\n", filename);
  } else if (opts->count_only) {
    if (file_count > 1 && !opts->no_filename) {
      printf("%s:", filename);
    }
    printf("%d\n", match_count);
  }

  return file_matched;
}

void FreePatterns(GrepOptions *opts) {
  for (int i = 0; i < opts->pattern_count; i++) {
    if (opts->patterns[i] != NULL) {
      free(opts->patterns[i]);
      opts->patterns[i] = NULL;
    }
  }
  opts->pattern_count = 0;
}

void PrintUsage(const char *prog_name) {
  fprintf(stderr, "Usage: %s [OPTION]... PATTERN [FILE]...\n", prog_name);
}

int main(int argc, char *argv[]) {
  GrepOptions opts;
  InitOptions(&opts);

  int file_index = ParseArgs(argc, argv, &opts);
  if (file_index < 0) {
    FreePatterns(&opts);
    return 1;
  }

  // If no -e or -f pattern, first non-option arg is the pattern
  if (opts.pattern_count == 0) {
    if (file_index >= argc) {
      PrintUsage(argv[0]);
      FreePatterns(&opts);
      return 1;
    }
    if (AddPattern(&opts, argv[file_index]) != 0) {
      FreePatterns(&opts);
      return 1;
    }
    file_index++;
  }

  // Compile regex
  regex_t regex;
  if (CompileRegex(&regex, &opts) != 0) {
    fprintf(stderr, "s21_grep: Invalid regular expression\n");
    FreePatterns(&opts);
    return 1;
  }

  int file_count = argc - file_index;
  int return_code = 0;
  bool any_match = false;

  // If no files specified, read from stdin
  if (file_count == 0) {
    any_match = ProcessFile("(standard input)", stdin, &opts, &regex, 1);
  } else {
    for (int i = file_index; i < argc; i++) {
      FILE *file = fopen(argv[i], "r");
      if (file == NULL) {
        if (!opts.suppress_err) {
          fprintf(stderr, "s21_grep: %s: No such file or directory\n", argv[i]);
        }
        return_code = 1;
        continue;
      }
      if (ProcessFile(argv[i], file, &opts, &regex, file_count)) {
        any_match = true;
      }
      fclose(file);
    }
  }

  regfree(&regex);
  FreePatterns(&opts);

  // Return 1 if no matches found (unless there was a file error)
  if (!any_match && return_code == 0) {
    return_code = 1;
  }

  return return_code;
}
