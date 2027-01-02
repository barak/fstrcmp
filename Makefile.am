AM_CPPFLAGS = -I$(top_srcdir) -I$(top_builddir)
AM_CFLAGS = $(WARN_CFLAGS)

# The library

lib_LTLIBRARIES = lib/libfstrcmp.la
include_HEADERS = lib/fstrcmp.h
pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = libdir/pkgconfig/fstrcmp.pc

lib_libfstrcmp_la_LDFLAGS = -version-info 6:0:6
lib_libfstrcmp_la_SOURCES = \
	lib/ac/assert.h lib/ac/ctype.h lib/ac/fcntl.h lib/ac/getopt.h \
	lib/ac/stddef.h lib/ac/stdio.h lib/ac/stdlib.h lib/ac/string.c \
	lib/ac/string.h lib/ac/sys/stat.h lib/ac/sys/time.h \
	lib/ac/sys/types.h lib/ac/unistd.h lib/ac/wchar.h \
	lib/diffseq.h lib/downcase.c lib/downcase.h lib/fmemcmp.c \
	lib/fmemcmpi.c lib/fstrcasecmp.c lib/fstrcasecmpi.c lib/fstrcmp.c \
	lib/fstrcmpi.c lib/fstrcoll.c lib/fstrcolli.c lib/fwcscmp.c \
	lib/fwcscmpi.c lib/gcc_attributes.h lib/mbs_to_wcs.c \
	lib/mbs_to_wcs.h lib/minmax.h lib/nmalloc.c lib/nmalloc.h \
	lib/patchlevel.h lib/program_name.c lib/program_name.h \
	lib/version.c lib/version.h lib/version_print.c \
	lib/version_print.h

# The command

bin_PROGRAMS = fstrcmp/fstrcmp
fstrcmp_fstrcmp_SOURCES = fstrcmp/main.c
fstrcmp_fstrcmp_LDADD = lib/libfstrcmp.la

# Tests

TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)
AM_TESTS_ENVIRONMENT = \
	PATH='$(abs_top_builddir)/fstrcmp:$(abs_top_srcdir)/test':"$$PATH"; \
	export PATH;
TESTS = \
	test/00/t0001a.sh test/00/t0002a.sh test/00/t0003a.sh \
	test/00/t0004a.sh test/00/t0005a.sh test/00/t0006a.sh \
	test/00/t0007a.sh test/00/t0008a.sh test/00/t0009a.sh \
	test/00/t0010a.sh

# Man pages: expand .so requests, and remove the line numbers that soelim
# adds and the .XX index entries, which are only for the reference manual.

man_MANS = \
	man/fstrcmp.1 man/fmemcmp.3 man/fmemcmpi.3 man/fstrcasecmp.3 \
	man/fstrcasecmpi.3 man/fstrcmp.3 man/fstrcmpi.3 man/fstrcoll.3 \
	man/fstrcolli.3 man/fwcscmp.3 man/fwcscmpi.3
man_sources = \
	man/man1/fstrcmp.1 man/man1/fstrcmp_license.1 \
	man/man1/z_copyright.so man/man3/fmemcmp.3 man/man3/fmemcmpi.3 \
	man/man3/fstrcasecmp.3 man/man3/fstrcasecmpi.3 man/man3/fstrcmp.3 \
	man/man3/fstrcmpi.3 man/man3/fstrcoll.3 man/man3/fstrcolli.3 \
	man/man3/fwcscmp.3 man/man3/fwcscmpi.3 etc/version.so

$(man_MANS): $(man_sources)
	$(AM_V_GEN)$(MKDIR_P) man && \
	$(SOELIM) -I $(srcdir) $(srcdir)/man/man?/$(@F) | sed '/^[.]XX /d; /^[.]lf /d' >$@

# PDF manuals

pdfs = etc/building.pdf etc/readme.pdf etc/reference.pdf
pdf_sources = \
	etc/building.man etc/readme.man etc/reference.man etc/new.so \
	etc/new.0.1.so etc/new.0.2.so etc/new.0.3.so etc/new.0.4.so \
	etc/new.0.5.so etc/new.0.6.so etc/new.0.7.so etc/ref-parts.so \
	etc/ref-toc.so

if BUILD_PDF
doc_DATA = $(pdfs)
endif

$(pdfs): $(man_sources) $(pdf_sources)

SUFFIXES = .man .pdf
.man.pdf:
	$(AM_V_GEN)$(MKDIR_P) $(@D) && \
	$(GROFF) -Tpdf -s -t -man -I $(srcdir) $< >$@

CLEANFILES = $(man_MANS) $(pdfs)
EXTRA_DIST = BUILDING LICENSE test/test_prelude $(TESTS) $(man_sources) \
	$(pdf_sources)
