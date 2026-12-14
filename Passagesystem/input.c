#include "input.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

int read_line(const char *prompt,
              char *buffer,
              unsigned long size)
{
    if (size < 2) {
        return 0;
    }

    while (1) {
        printf("%s", prompt);

        if (fgets(buffer, (int)size, stdin) == NULL) {
            return 0;
        }

        char *newline = strchr(buffer, '\n');

        if (newline != NULL) {
            *newline = '\0';
        } else {
            int ch = getchar();

            if (ch != '\n' && ch != EOF) {
                while (ch != '\n' && ch != EOF) {
                    ch = getchar();
                }

                printf("Inmatningen är för lång. Försök igen.\n");
                continue;
            }
        }

        size_t length = strlen(buffer);

        if (length > 0 && buffer[length - 1] == '\r') {
            buffer[length - 1] = '\0';
        }

        return 1;
    }
}

int read_int(const char *prompt, int *value)
{
    char buffer[50];

    while (1) {
        if (!read_line(prompt, buffer, sizeof(buffer))) {
            return 0;
        }

        char *end;
        errno = 0;

        long number = strtol(buffer, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (errno == 0 &&
            end != buffer &&
            *end == '\0' &&
            number >= INT_MIN &&
            number <= INT_MAX) {

            *value = (int)number;
            return 1;
        }

        printf("Felaktig inmatning. Ange ett heltal.\n");
    }
}