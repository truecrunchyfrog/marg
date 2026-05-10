#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "annotation.h"

int main(int argc, char **args) {
  size_t cap = 100;
  size_t len = 0;
  
  Annotation *anns = malloc(cap * sizeof *anns);
  if (!anns) return 1;

  char *prefix = NULL;
  
  for (int i = 1; i < argc; i++) {
    if (
        strcmp(args[i], "-p") == 0 ||
        strcmp(args[i], "--prefix") == 0
    ) {
      if (i + 1 >= argc) {
        fputs("--prefix (-p) missing value", stderr);
        return 1;
      }

      prefix = args[++i];
      continue;
    }
    
    FILE *f = fopen(args[i], "r");
    if (!f) {
      fprintf(stderr, "%s: %s\n", args[i], strerror(errno));
      return 1;
    }

    Annotation ann = {0};
    while (read_annotation(f, prefix != NULL ? prefix : "^^", &ann)) {
      if (len == cap) {
        cap *= 2;
        Annotation *tmp = realloc(anns, cap * sizeof *anns);
        if (!tmp) {
          free(anns);
          return 1;
        }
        anns = tmp;
      }

      size_t n = strlen(args[i]) + 1;
      char *p = malloc(n);
      if (!p) {
        perror("malloc");
        free(anns);
        return 1;
      }
      memcpy(p, args[i], n);

      ann.filename = p;

      anns[len++] = ann;
    }
  }

  for (size_t i = 0; i < len; i++) {
    printf(
           "%s: %s @ %s:%lu:%lu\n",
           anns[i].label,
           anns[i].arg,
           anns[i].filename,
           anns[i].line,
           anns[i].col);
    free_annotation(&anns[i]);
  }

  free(anns);
  
  return 0;
}
