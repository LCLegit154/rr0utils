#ifndef HELPER_H
#define HELPER_H

#include <unistd.h>
#include <errno.h>
#include <stddef.h>
#include <limits.h>

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED "\033[38;2;255;85;85m"
#define ORANGE "\033[38;2;255;184;108m"
#define YELLOW "\033[38;2;241;250;140m"
#define GREEN  "\033[38;2;80;250;123m"
#define BLUE   "\033[38;2;139;233;253m"
#define INDIGO "\033[38;2;150;145;255m"
#define VIOLET "\033[38;2;189;147;249m"

typedef enum exit_code {
  EXIT_MALLOC_FAIL, //0
  EXIT_FREE_FAIL,
  EXIT_EIO,
  EXIT_ARENA_ALLOC_FAIL,
  EXIT_ERROR
} ExitCode;

enum common_fileno {
  STDIN,
  STDOUT,
  STDERR
};

void xabort(ExitCode code);
void p_error(const char* message);
ssize_t w_byte(const char c, enum common_fileno fileno);
ssize_t w_string(const char* string, enum common_fileno fileno);

#endif
