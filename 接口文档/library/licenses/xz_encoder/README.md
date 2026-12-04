# Embedded XZ encoder

This is the single-threaded LZMA2/CRC64 encoding subset of XZ Utils 5.4.1.
Files under `common` and `liblzma` are unmodified upstream C sources and headers.
The SDK supplies `CMakeLists.txt` and `encode_buffer.c`. The SDK's established
XZ Embedded reader remains responsible for decoding. No external library is loaded.

The [upstream source archive on Debian's mirror](https://deb.debian.org/debian/pool/main/x/xz-utils/xz-utils_5.4.1.orig.tar.xz)
has SHA-256 `5d9827aa1875b21c288f78864bb26d2650b436ea8d2cad364e4921eb6266a5a5`.

See the upstream `COPYING` for the public domain licensing of the library.
