#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

long long findSize(char* fn) {
  FILE *fp = fopen(fn, "r");
  if(!fp) return -1;
  fseek(fp, 0, SEEK_END);
  long long bytes = ftell(fp);
  fclose(fp);
  return bytes;
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "%s:error, no file\n", argv[0]);
    return -1;
  }

  unsigned int bytes_to_corrupt = 10;
  char f1 = 0;

  char* filename = NULL;

  for (unsigned int i = 0; i < argc; i++) {
    if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
      printf("made by haxs! <3\nusage: %s <args> file\n<args>: -h/--help\n", argv[0]);
      return 0;
    }
    if(strcmp(argv[i], "-n") == 0) {
      if(i+1 < argc) {
        if(argv[i + 1][0] == '-' && argv[i + 1][1] == '1') {
          f1 = 1;
          i++;
        } else {
          bytes_to_corrupt = atoi(argv[i + 1]);
          // debug code: printf("found it!\n");
          i++;
        }
      } else {
        fprintf(stderr, "%s:error, invalid args for arg '%s'\n", argv[0], argv[i]);
        return 3;
      }
    }
    else {
      filename = argv[i];
    }

  }

  if(!filename) {
    fprintf(stderr, "%s:error, no file specificed\n", argv[0]);
    return 5;
  }

  if (f1 == 1) {
    long long fsize = findSize(filename);
    if (fsize < 0) {
      fprintf(stderr, "%s:error, could not determine file size of %s\n", argv[0], filename);
      return 4;
    }
    bytes_to_corrupt = fsize;
  }

  FILE *file = fopen(filename, "r+");
  if(!file) {
    fprintf(stderr, "%s:error, failed to open file %s\n", argv[0], argv[1]);
    return 1;
  }

  FILE *urandom = fopen("/dev/urandom", "rb");
  if(!urandom) {
    fprintf(stderr, "%s:error, failed to read file /dev/urandom\n", argv[0]);
    return 2;
  }

  char* buffer = malloc(bytes_to_corrupt);
  if(!buffer) {
    fprintf(stderr, "%s:error, mem alloc failed\n", argv[0]);
    return 6;
  }


  // debug code: printf("%i\n", bytes_to_corrupt);

  //char buffer[bytes_to_corrupt];

  size_t btc = fread(buffer, 1, bytes_to_corrupt, urandom);
  if (btc != (size_t)bytes_to_corrupt) {
    fprintf(stderr, "%s:warning, failed to read full random bytes\n", argv[0]);
  }

  // debug code: printf("%s\n", buffer);

  //fputs(buffer, file);
  fwrite(buffer, 1, bytes_to_corrupt, file);

  fclose(urandom);
  fclose(file);

  return 0;
}

