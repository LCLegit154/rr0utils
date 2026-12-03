#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main() {
  const char* h = getenv("HOME");
  char hh[64];
  snprintf(hh, sizeof(hh), "%s/.rrrigc", h);
  int fp = open(hh, O_CREAT | O_RDONLY, 0764);
  while(1) {
    char f1;
    scanf("%c", &f1);
    if(f1 != '\n' && f1 != ' ') {
      break;
    }
    int c = 0;
    char ch;
    ssize_t brr;
    while( (brr = read(fp, &ch, 1) > 0)) {
      if(ch == '\n') {
        c++;
      }
    }
    lseek(fp, 0, SEEK_SET);
    unsigned int cc = 0;
    ssize_t br;
    srand(time(NULL));
    int v = rand() % c;
    char line[512];
    char f2; //ch
    unsigned int f3 = 0; //idx
    while( (br = read(fp, &f2, 1)) > 0) {
      if(f2 == '\n') {
        line[f3] = '\0';
        if(cc == v) {
          printf("%s", line);
          break;
        }
        cc++;
        f3 = 0;
      }
      else {
        line[f3++] = f2;
      }
    }
    lseek(fp, 0, SEEK_SET);
  }

  close(fp);
  return 0;
}
