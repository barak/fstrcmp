# fstrcmp

A C library for fuzzy comparison of strings, wide character strings, and
byte arrays, and a command that does the same from the shell.  One use is
suggesting a likely alternative in an error message:

```console
$ fstrcmp hell hello
0.8889
$ fstrcmp --select restrat stop start restart
restart
```

```c
#include <fstrcmp.h>

if (fstrcmp(word, candidate) > FSTRCMP_THRESHOLD)
    printf("did you mean %s?\n", candidate);
```

Results run from 0.0, for nothing in common, to 1.0, for identical.
See the `fstrcmp(1)` and `fstrcmp(3)` man pages for details.  The library
keeps its working memory in static buffers, so it is not thread-safe.

## Building

```sh
autoreconf -i     # only when building from the repository
./configure
make
make check
make install
```

This needs a C compiler and make, plus GNU Groff for the manuals, and GNU
Autoconf, Automake and Libtool for `autoreconf`.  Programs can find the
library using `pkg-config fstrcmp`.

## History

fstrcmp was written by Peter Miller, who made releases up to 0.7.D001 in
March 2014 at <https://fstrcmp.sourceforge.net/>.  Development continues
at <https://github.com/barak/fstrcmp>.

## License

GNU General Public License, version 3 or later: see [LICENSE](LICENSE).
The comparison code is derived from GNU Gettext, and in turn from GNU
Diff.  Only programs with compatible licenses may link with this library.
