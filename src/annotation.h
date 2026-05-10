#ifndef ANNOTATION_H
#define ANNOTATION_H

typedef struct {
  char *label;
  char *arg;
  char *filename;
  size_t line;
  size_t col;
} Annotation;

void free_annotation(Annotation *ann);

int read_annotation(FILE *f, char *prefix, Annotation *out);

#endif
