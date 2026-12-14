#ifndef INPUT_H
#define INPUT_H

int read_line(const char *prompt,
              char *buffer,
              unsigned long size);

int read_int(const char *prompt, int *value);

#endif