#ifndef S21_GREP_H_
#define S21_GREP_H_

#include <getopt.h>
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERNS 1024
#define MAX_LINE_LENGTH 8192

typedef struct {
  bool use_pattern;    // -e
  bool ignore_case;    // -i
  bool invert_match;   // -v
  bool count_only;     // -c
  bool files_only;     // -l
  bool line_numbers;   // -n
  bool no_filename;    // -h
  bool suppress_err;   // -s
  bool pattern_file;   // -f
  bool only_matching;  // -o
  char *patterns[MAX_PATTERNS];
  int pattern_count;
} GrepOptions;

void InitOptions(GrepOptions *opts);
int ParseArgs(int argc, char *argv[], GrepOptions *opts);
int AddPattern(GrepOptions *opts, const char *pattern);
int LoadPatternsFromFile(GrepOptions *opts, const char *filename);
int CompileRegex(regex_t *regex, GrepOptions *opts);
bool ProcessFile(const char *filename, FILE *file, GrepOptions *opts,
                 regex_t *regex, int file_count);
void FreePatterns(GrepOptions *opts);
void PrintUsage(const char *prog_name);

#endif  // S21_GREP_H_
