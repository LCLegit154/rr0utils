#include "helper.h"

void xabort(ExitCode code) {
  _exit(64 + code);
}

static inline size_t std_strlen(const char* string) {
  unsigned int i = 0;
  while(string[i] != '\0') {i++;}
  return (size_t)i;
}

void p_error(const char* message) {
  size_t length = std_strlen(message);
  ssize_t bytes;
  while((bytes = write(STDERR_FILENO, message, length)) < 0) {
    if(bytes == -1) {
      if(errno == EINTR) {
        continue;
      }
      if(errno == EIO) {
        p_error("EIO\n");
        xabort(EXIT_EIO);
      }
      xabort(EXIT_ERROR);
    }
  }
}

ssize_t w_byte(const char c, enum common_fileno fileno) {
  ssize_t bytes;
  while((bytes = write(fileno, &c, 1)) < 0) {
    if(bytes == -1) {
      if(errno == EINTR) {
        continue;
      }
      if(errno == EIO) {
        p_error("EIO\n");
        xabort(EXIT_EIO);
      }
      xabort(EXIT_ERROR);
    }
  }
  return bytes;
}

ssize_t w_string(const char* string, enum common_fileno fileno) {
  ssize_t bytes;
  while((bytes = write(fileno, string, std_strlen(string))) < 0) {
    if(bytes == -1) {
      if(errno == EINTR) {
        continue;
      }
      if(errno == EIO){
        p_error("EIO\n");
        xabort(EXIT_EIO);
      }
      xabort(EXIT_ERROR);
    }
  }
  return bytes;
}

