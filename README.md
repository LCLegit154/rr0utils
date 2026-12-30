# rr0utils

A collection of lightweight utility binaries written in pure C for fun, low-level manipulation, and testing.

## Utilities

- **mkfill**: A fast utility designed to generate files filled with specific byte patterns or data streams.
- **fcorrupt**: A tool for introducing controlled corruption into files for resilience testing, fuzzing, and error-handling verification.
- **igc**: I forgot, something random involving enter
- **wc_c**: just like wc from gnu coreutils
- **wc_rust**: just like wc from gnu coreutils; written in rust

## Building

Clone the repository and compile using any standard C compiler (such as `gcc` or `clang`):

Compile C using `cc -march=native -Ofast -flto -fprofile-generate -static filename.c -o filename`
then run once then compile C again using `cc -march=native -Ofast -flto -fprofile-use -static filename.c -o filename`

For rust just use `cargo --build release`

## License
This project is open-source and available under the GNU General Public License v3.0 License.
