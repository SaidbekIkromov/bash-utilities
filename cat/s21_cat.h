#ifndef S21_CAT_H_
#define S21_CAT_H_

#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool number_nonblank;  // -b
  bool show_ends;        // -e, -E
  bool number_all;       // -n
  bool squeeze_blank;    // -s
  bool show_tabs;        // -t, -T
  bool show_nonprint;    // -v
} CatOptions;

void InitOptions(CatOptions *opts);
int ParseArgs(int argc, char *argv[], CatOptions *opts);
void ProcessFile(FILE *file, CatOptions *opts, int *line_number,
                 bool *prev_blank);
void PrintChar(int ch, CatOptions *opts);
void PrintUsage(const char *prog_name);

#endif  // S21_CAT_H_
