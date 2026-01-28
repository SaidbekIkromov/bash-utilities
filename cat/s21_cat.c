#include "s21_cat.h"

void InitOptions(CatOptions *opts) {
  opts->number_nonblank = false;
  opts->show_ends = false;
  opts->number_all = false;
  opts->squeeze_blank = false;
  opts->show_tabs = false;
  opts->show_nonprint = false;
}

int ParseArgs(int argc, char *argv[], CatOptions *opts) {
  static struct option long_options[] = {
      {"number-nonblank", no_argument, NULL, 'b'},
      {"number", no_argument, NULL, 'n'},
      {"squeeze-blank", no_argument, NULL, 's'},
      {NULL, 0, NULL, 0}};

  int opt;
  while ((opt = getopt_long(argc, argv, "beEnstTv", long_options, NULL)) !=
         -1) {
    switch (opt) {
      case 'b':
        opts->number_nonblank = true;
        break;
      case 'e':
        opts->show_ends = true;
        opts->show_nonprint = true;
        break;
      case 'E':
        opts->show_ends = true;
        break;
      case 'n':
        opts->number_all = true;
        break;
      case 's':
        opts->squeeze_blank = true;
        break;
      case 't':
        opts->show_tabs = true;
        opts->show_nonprint = true;
        break;
      case 'T':
        opts->show_tabs = true;
        break;
      case 'v':
        opts->show_nonprint = true;
        break;
      default:
        PrintUsage(argv[0]);
        return -1;
    }
  }

  // -b overrides -n
  if (opts->number_nonblank) {
    opts->number_all = false;
  }

  return optind;
}

void PrintChar(int ch, CatOptions *opts) {
  if (opts->show_nonprint) {
    if (ch == '\t' && !opts->show_tabs) {
      putchar(ch);
    } else if (ch == '\n') {
      putchar(ch);
    } else if (ch < 32) {
      putchar('^');
      putchar(ch + 64);
    } else if (ch == 127) {
      putchar('^');
      putchar('?');
    } else if (ch > 127 && ch < 160) {
      putchar('M');
      putchar('-');
      putchar('^');
      putchar(ch - 128 + 64);
    } else if (ch >= 160 && ch < 255) {
      putchar('M');
      putchar('-');
      putchar(ch - 128);
    } else if (ch == 255) {
      putchar('M');
      putchar('-');
      putchar('^');
      putchar('?');
    } else {
      putchar(ch);
    }
  } else {
    putchar(ch);
  }
}

void ProcessFile(FILE *file, CatOptions *opts, int *line_number,
                 bool *prev_blank) {
  int ch;
  bool at_line_start = true;

  while ((ch = fgetc(file)) != EOF) {
    bool is_blank_line = (ch == '\n' && at_line_start);

    // Handle squeeze blank lines
    if (opts->squeeze_blank && is_blank_line && *prev_blank) {
      continue;
    }

    // Print line number at the start of line
    if (at_line_start) {
      if (opts->number_all) {
        printf("%6d\t", (*line_number)++);
      } else if (opts->number_nonblank && !is_blank_line) {
        printf("%6d\t", (*line_number)++);
      }
    }

    // Handle tabs
    if (ch == '\t' && opts->show_tabs) {
      putchar('^');
      putchar('I');
    }
    // Handle end of line
    else if (ch == '\n') {
      if (opts->show_ends) {
        putchar('$');
      }
      putchar('\n');
    }
    // Handle other characters
    else {
      PrintChar(ch, opts);
    }

    *prev_blank = is_blank_line;
    at_line_start = (ch == '\n');
  }
}

void PrintUsage(const char *prog_name) {
  fprintf(stderr, "Usage: %s [OPTION]... [FILE]...\n", prog_name);
}

int main(int argc, char *argv[]) {
  CatOptions opts;
  InitOptions(&opts);

  int file_index = ParseArgs(argc, argv, &opts);
  if (file_index < 0) {
    return 1;
  }

  int line_number = 1;
  bool prev_blank = false;

  // If no files specified, read from stdin
  if (file_index >= argc) {
    ProcessFile(stdin, &opts, &line_number, &prev_blank);
  } else {
    for (int i = file_index; i < argc; i++) {
      FILE *file = fopen(argv[i], "r");
      if (file == NULL) {
        fprintf(stderr, "%s: %s: No such file or directory\n", argv[0],
                argv[i]);
        continue;
      }
      ProcessFile(file, &opts, &line_number, &prev_blank);
      fclose(file);
    }
  }

  return 0;
}
