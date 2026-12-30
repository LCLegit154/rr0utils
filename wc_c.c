#include <unistd.h>
#include <fcntl.h>
#include <getopt.h>
#include <errno.h>
#include <stdio.h>
#include <ctype.h>

#define MAX_BYTES 64

typedef struct Config {
  unsigned char lines;
  unsigned char words;
  unsigned char bytes;
  unsigned char chars;
} Config;

typedef struct ConfigOut {
  unsigned int lines;
  unsigned int words;
  unsigned int bytes;
  unsigned int chars;
} ConfigOut;

ssize_t p_error(const char* message) {
  size_t i = 0;
  while (message[i] != '\0') { i++; }
  if(write(2, message, i) < 0) {
    return -1; //error
  }
  return (ssize_t)i;
}

Config from_match(int argc, char* argv[], const char* shortops, const struct option* options) {
  unsigned char lines = 0;
  unsigned char words = 0;
  unsigned char bytes = 0;
  unsigned char chars = 0;

  int opt;
  int option_index = 0;
  optind = 1;

  while((opt = getopt_long(argc, argv, shortops, options, &option_index)) != -1) {
    switch (opt) {
      case 'l':
        lines = 1;
        break;
      case 'w':
        words = 1;
        break;
      case 'c':
        bytes = 1;
        break;
      case 'm':
        chars = 1;
        break;
      case 1:
        break;
      case 0:
        break;
      case '?':
      default:
        break;
    }
  }

  unsigned char any_set = lines || words || chars || bytes;

  return (Config) {
    .lines = lines || !any_set,
    .words = words || !any_set,
    .chars = chars || !any_set,
    .bytes = bytes || !any_set,
  };

} 

ConfigOut read_file(const char* filename) {
  char buffer[MAX_BYTES * 1024];
  int fd = open(filename, O_RDONLY);
  if(fd == -1) {
      p_error("open");
      return (ConfigOut){0};
    }
  ssize_t bytes = 0;

  ConfigOut config = {.lines=0,.words=0,.chars=0,.bytes=0};

  while((bytes = read(fd, buffer, sizeof(buffer))) != 0){
    if(bytes == -1){
      if(errno == EINTR) {
        continue;
      }
      p_error("read");
      close(fd);
      return (ConfigOut){0};
    }
    int in_word = 0;
    for(ssize_t i = 0; i < bytes; i++) {
      unsigned char c = (unsigned char)buffer[i];
      if(isspace(c)){
        in_word = 0;
      } else if (!in_word) {
        in_word = 1;
        config.words += 1;
      }
      if (buffer[i] == '\n') {
        config.lines += 1;
      }
    }
    config.bytes += bytes;
    config.chars += bytes;
  }
  close(fd);
  return config;
}

void run(const char* filename, Config config) {
  ConfigOut out = read_file(filename);
  printf("filename: %s\n", filename);
  fflush(stdout);
  if (config.lines) {
    printf("Lines: %u\n", out.lines);
    fflush(stdout);
  }
  if (config.words) {
    printf("Words: %u\n", out.words);
    fflush(stdout);
  }
  if(config.bytes) {
    printf("Bytes: %u\n", out.bytes);
    fflush(stdout);
  }
  if(config.chars) {
    printf("Chars: %u\n", out.chars);
    fflush(stdout);
  }
}

int main(int argc, char* argv[]) {
  static struct option long_options[] = {
    {"lines", no_argument, 0, 'l'},
    {"words", no_argument, 0, 'w'},
    {"bytes", no_argument, 0, 'c'},
    {"chars", no_argument, 0, 'm'},
    {0,0,0,0}
  };
  Config config = from_match(argc, argv, "lwcm", long_options);

  unsigned char seen = 0;
  for(int i = 1; i < argc; i++) {
    if (argv[i][0] == '-' && argv[i][1] == '-' && argv[i][2] == '\0') {
      seen = 1;
      continue;
    }
    if(!seen && argv[i][0] == '-' && argv[i][1] != '\0') {
      continue;
    }
    run(argv[i], config);
  }
  return 0;
}


