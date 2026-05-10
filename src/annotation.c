#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "annotation.h"

void free_annotation(Annotation *ann) {
  if (ann->label) {
    free(ann->label);
    ann->label = NULL;
  }

  if (ann->arg) {
    free(ann->arg);
    ann->arg = NULL;
  }

  if (ann->filename) {
    free(ann->filename);
    ann->filename = NULL;
  }
}

char *read_until(FILE *f, size_t init_cap, int (*stop)(int)) {
  size_t cap = init_cap;
  size_t len = 0;
  char *buf = malloc(cap);

  int c;

  while ((c = fgetc(f)) != EOF) {
    if (stop(c)) {
      ungetc(c, f);
      break;
    }

    if (len == cap) {
      cap += init_cap;
      char *tmp = realloc(buf, cap);
      if (!tmp) {
        free(buf);
        return NULL;
      }
      buf = tmp;
    }

    buf[len++] = (char)c;
  }

  buf[len] = '\0';
  return buf;
}

int is_newline(int c) {
  return c == '\n';
}

int is_boundary(int c) {
  return c == '`';
}

void skip_spaces(FILE *f) {
    int c;
    while ((c = fgetc(f)) == ' ');
    ungetc(c, f);
}

int read_annotation(FILE *f, char *prefix, Annotation *out) {
  if (!f || !out) return 0;

  size_t i = 0;
  while (i < strlen(prefix)) {
    int c = fgetc(f);

    if (c == EOF)
      return 0;

    if (c == prefix[i]) {
      i++;
    } else {
      i = 0;
      if (c == prefix[0])
        ungetc(c, f);
    }
  }

  skip_spaces(f);

  char *label = read_until(f, 4, isspace);
  if (!label) return 0;
  out->label = label;

  skip_spaces(f);

  int (*end_arg)(int);

  int c1_arg = fgetc(f);
  if (is_boundary(c1_arg)) {
    end_arg = is_boundary;
  } else {
    end_arg = is_newline;
    ungetc(c1_arg, f);
  }

  char *arg = read_until(f, 16, end_arg);
  if (!arg) return 0;
  out->arg = arg;

  return 1;
}
