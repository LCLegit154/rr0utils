#include <sys/uio.h>
#include <unistd.h>
#include <fcntl.h>
#include <getopt.h>
#include <errno.h>
#include <stdio.h>
#include <ctype.h>
#include <stddef.h>
#include <limits.h>

#define MAX_BYTES 128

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
  if(write(STDERR_FILENO, message, i) < 0) {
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

ConfigOut read_file(const char* filename, unsigned char* out) {
  unsigned char failed = 0;
  char buffer[MAX_BYTES * 1024];
  int fd = open(filename, O_RDONLY);
  if(fd == -1) {
      p_error("open\n");
      failed = 1;
      *out = failed;
      return (ConfigOut){0};
    }
  ssize_t bytes = 0;

  ConfigOut config = {.lines=0,.words=0,.chars=0,.bytes=0};

  while((bytes = read(fd, buffer, sizeof(buffer))) != 0){
    if(bytes == -1){
      if(errno == EINTR) {
        continue;
      }
      p_error("read\n");
      close(fd);
      failed = 1;
      *out = failed;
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

typedef struct Metric {
  unsigned char enabled;
  const char* label;
  unsigned int value;
} Metric;

static size_t fmt_u32(unsigned int val, char* dst, size_t cap) {
  char tmp[16];
  size_t n = 0;

  if (val == 0) {
    tmp[n++] = '0';
  } else {
    while (val > 0 && n < sizeof(tmp)) {
      tmp[n++] = (char)('0' + (val % 10));
      val /= 10;
    }
  }

  size_t out = (n < cap) ? n : cap;
  for (size_t i = 0; i < out; i++) {
    dst[i] = tmp[n - 1 - i];
  }
  return out;
}

static int write_all_v(int fd, struct iovec* iov, int iovcnt) {
  int idx = 0;
  size_t iov_off = 0;

  while (idx < iovcnt) {
    struct iovec cur[16];
    int batch = 0;

    for (int i = idx; i < iovcnt && batch < (int)(sizeof(cur) / sizeof(cur[0])); i++) {
      size_t rem = iov[i].iov_len - (i == idx ? iov_off : 0);
      if (rem == 0) continue;
      cur[batch].iov_base = (char*)iov[i].iov_base + (i == idx ? iov_off : 0);
      cur[batch].iov_len = rem;
      batch++;
    }
    if (batch == 0) break;

    ssize_t n = writev(fd, cur, batch);
    if (n < 0) {
      if (errno == EINTR) continue;
      return -1;
    }

    size_t rem_written = (size_t)n;
    while (idx < iovcnt && rem_written > 0) {
      size_t avail = iov[idx].iov_len - iov_off;
      if (rem_written < avail) {
        iov_off += rem_written;
        rem_written = 0;
      } else {
        rem_written -= avail;
        iov_off = 0;
        idx++;
      }
    }
  }
  return 0;
}

int run(const char* filename, Config config) {
  unsigned char failed = 0;
  ConfigOut out = read_file(filename, &failed);
  if (failed) {
    p_error("read_file\n");
    return 1;
  }

  Metric metrics[4] = {
    { config.lines, "l: ", out.lines },
    { config.words, "w: ", out.words },
    { config.bytes, "c: ", out.bytes },
    { config.chars, "m: ", out.chars },
  };

  char num_buf[4][16];
  size_t num_len[4] = {0};

  /* 1 (name) + 1 (": ") + up to 4 * 3 (sep, label, num) + 1 ("\n") = 15 */
  struct iovec iov[15];
  int nvec = 0;

  const char* name = filename ? filename : "";
  size_t name_len = 0;
  while (name[name_len] != '\0') name_len++;

  iov[nvec++] = (struct iovec){ .iov_base = (void*)name, .iov_len = name_len };
  iov[nvec++] = (struct iovec){ .iov_base = (void*)": ", .iov_len = 2 };

  int first = 1;
  for (size_t i = 0; i < 4; i++) {
    if (!metrics[i].enabled) continue;

    if (!first) {
      iov[nvec++] = (struct iovec){ .iov_base = (void*)", ", .iov_len = 2 };
    }
    first = 0;

    size_t lbl_len = 0;
    while (metrics[i].label[lbl_len] != '\0') lbl_len++;

    num_len[i] = fmt_u32(metrics[i].value, num_buf[i], sizeof(num_buf[i]));

    iov[nvec++] = (struct iovec){ .iov_base = (void*)metrics[i].label, .iov_len = lbl_len };
    iov[nvec++] = (struct iovec){ .iov_base = num_buf[i], .iov_len = num_len[i] };
  }

  iov[nvec++] = (struct iovec){ .iov_base = (void*)"\n", .iov_len = 1 };

  if (write_all_v(STDOUT_FILENO, iov, nvec) < 0) {
    p_error("writev\n");
    return 1;
  }
  return 0;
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


