#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h> // so high-level that its only use case is fprintf
#include <errno.h>

int main(int argc, char* argv[]) {
  int opt;
  unsigned char f1, f2, f4, f5, f6, f7;

  f1 = 0; //r flag (random flag, bool)
  f2 = 0; //t flag (disable truncate, bool)
  //f3 = 0; //l flag (lorem lopsem flag, bool)
  f4 = 0; //f flag (filename flag, r, req)
  f5 = 0; //F flag (force flag, bool)
  f6 = 0; //s flag (print to STDOUT, bool)
  f7 = 0; //d flag (debug, bool; includes itself)

  unsigned int bytes = 300;
  char* filename = NULL;

  while ( (opt = getopt(argc, argv, "rb:lFf:thsd")) != -1) {
    switch(opt) {
      case 'r': {
        f1 = 1;
        break;
      }
      case 'b': {
        int t_bytes = atoi(optarg);
        if(t_bytes < 0) {
          fprintf(stderr, "%s:error, cannot be negative\n", argv[0]);
          return EXIT_FAILURE;
        }
        bytes = (unsigned int)t_bytes;
        break;
      }
      case 'l': {
        //f3 = 1;
        break;
      }
      case 'f': {
        f4 = 1;
        filename = optarg;
        break;
      }
      case 'F': {
        f5 = 1;
        break;
      }
      case 't': {
        f2 = 1;
        break;
      }
      case 's': {
        f6 = 1;
        break;
      }
      case 'd': {
        f7 = 1;
        break;
      }
      case 'h': {
        fprintf(stdout, "made by haxs! <3\n");
        fprintf(stdout, "%s:Usage: %s <flags>", argv[0], argv[0]);
        fprintf(stdout, "\n\t-h -show this menu\n\t-r -show readable hex bytes (2x of input of b)\n\t-l -loprem\n\t-f -filename input\n\t-b -how many bytes to read from /dev/urandom (raw binary bytes, default=300)\n\t-F -bypasses safety check for same filename\n\t-t -disables O_TRUNC, on by default\n\t-s -allows to write to stdout (can work without -f)\n\t-d -debug\n");
        return 0;
      }
      default:
        return 1;
    }
  }

  if(!f4 && !f6) {
    if(optind < argc) {
      filename = argv[optind];
      f4 = 1;
    } else {
      fprintf(stderr, "%s:error, no filename provided (use -f or provide a file or -h for help)\n", argv[0]);
      return 2;
    }
  } else {
    if(optind < argc) {
      fprintf(stderr, "%s:error, unexpected extra arguments\n", argv[0]);
      return 2;
    }
  }

  int fp_fnm;
  if(f2) {
    fp_fnm = open(filename, O_CREAT | O_WRONLY | O_EXCL, 0644);
  }
  if(f5 && !f2) {
    fp_fnm = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
  } else if(f5 && f2) {
    fp_fnm = open(filename, O_CREAT | O_WRONLY, 0644);
  }
  else {
    fp_fnm = open(filename, O_CREAT | O_WRONLY | O_EXCL, 0644);
  }
  if (fp_fnm < 0 && errno == EEXIST) {
    char ans;
    char tr = '\0';
    fprintf(stdout, "%s:Filename already exists: Overwrite? y/N ", argv[0]);
    fflush(stdout);
    if(read(0, &ans, 1) != 1) return 4;
    while(ans != '\n' && tr != '\n' && read(0, &tr, 1) == 1);
    if(ans != 'y' && ans != 'Y') return 0;
    if(f2) fp_fnm = open(filename, O_WRONLY);
    else fp_fnm = open(filename, O_WRONLY | O_TRUNC);
    if (fp_fnm < 0) { fprintf(stdout, "%s:error, failed to open file %s\n", argv[0], filename); return 3; }
  }

  int fp_urand = open("/dev/urandom", O_RDONLY);
  if (fp_urand < 0) { fprintf(stdout, "%s:error, failed to open /dev/urandom\n", argv[0]); return 4; }

  char* br = (char*)malloc(bytes);

  if(!br) return -1;

  if(read(fp_urand, (void*)br, (size_t)bytes) < 0) {
    fprintf(stdout, "%s:error, failed to read from /dev/urandom\n", argv[0]);
    return 5;
  }
  if(f1) {
    static const char hch[] = "0123456789abcdef";
    char* hbf;

    hbf = malloc((bytes * 2) + 1);
    if(!hbf) return -1;

    for(unsigned int i = 0; i < bytes; i++) {
      unsigned char b = (unsigned char)br[i];
      hbf[i * 2] = hch[(b >> 4) & 0x0F];
      hbf[i * 2 + 1] = hch[b & 0x0F];
    }

    hbf[bytes * 2] = '\0';
    if(f6) {
      if(write(1, hbf, (size_t)(bytes * 2)) < 0) {
        fprintf(stdout, "%s:error, failed to write to STDOUT\n", argv[0]);
        return 8;
      }
    }

    if(f1 && f4) {
      if(write(fp_fnm, hbf, (size_t)(bytes * 2) ) < 0) {
        fprintf(stdout, "%s:error, failed to write to %s\n", argv[0], filename);
        return 6;
      }
    }

    free(hbf);
    hbf = NULL;

  } else {
    if(f4) {
      if(write(fp_fnm, br, (size_t)bytes) < 0) {
        fprintf(stdout, "%s:error, failed to write to %s\n", argv[0], filename);
        return 7;
      }
    }
  }

  if(f6 && !f1) {
    if(write(1, br, (size_t)bytes) < 0) {
      fprintf(stdout, "%s:error, failed to write to STDOUT\n", argv[0]);
      return 9;
    }
  }

  free(br);
  br = NULL;

  close(fp_urand);
  close(fp_fnm);


  if(f7) {
    unsigned char flags[6] = { f1, f2, f4, f5, f6, f7 };
    if(f6) { if(write(1, "\n", 1) < 0) { return 10; } }
    for (unsigned char i = 0; i < 6; i++) {
      fprintf(stdout, "debug: f%i flag -> %s\n", (i + 1), (flags[i] == 1 ? "TRUE" : "FALSE") );
    }
    fprintf(stdout, "debug: filename -> %s\n", filename);
    fprintf(stdout, "debug: bytes read -> %i bytes\n", bytes);
    if(f1) {
      fprintf(stdout, "debug: bytes wrote -> %i bytes\n", (bytes * 2) );
    } else {
      fprintf(stdout, "debug: bytes wrote -> %i bytes\n", (bytes) );
    }
  }

  return EXIT_SUCCESS;
}
