AC_INIT([fstrcmp], [0.7.D001], [https://github.com/barak/fstrcmp/issues], [], [https://github.com/barak/fstrcmp])
AC_CONFIG_SRCDIR([lib/fstrcmp.c])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIRS([m4])
AC_CONFIG_HEADERS([lib/config.h])
AM_INIT_AUTOMAKE([1.14 foreign subdir-objects])

AC_PROG_CC
AC_USE_SYSTEM_EXTENSIONS
AM_PROG_AR
LT_INIT

AC_CHECK_HEADERS([fcntl.h getopt.h stddef.h sys/time.h wchar.h])
AC_CHECK_FUNCS([strerror])

AS_IF([test "$GCC" = yes], [WARN_CFLAGS="-Wall -Wextra -Wshadow"])
AC_SUBST([WARN_CFLAGS])

# Documentation: soelim for the man pages, groff for the PDF manuals.  Look
# for gropdf, since some minimal installations have groff but not that.
AC_CHECK_PROGS([SOELIM], [soelim gsoelim], [soelim])
AC_CHECK_PROGS([GROFF], [groff])
AC_CHECK_PROGS([GROPDF], [gropdf])
AC_ARG_ENABLE([pdf],
  [AS_HELP_STRING([--disable-pdf], [do not build the PDF manuals])],
  [], [enable_pdf=auto])
AS_IF([test "$enable_pdf" != no],
  [AS_IF([test -n "$GROFF" && test -n "$GROPDF"], [enable_pdf=yes],
    [test "$enable_pdf" = yes],
      [AC_MSG_ERROR([groff and gropdf are needed for the PDF manuals])],
    [enable_pdf=no])])
AM_CONDITIONAL([BUILD_PDF], [test "$enable_pdf" = yes])

AC_CONFIG_FILES([Makefile libdir/pkgconfig/fstrcmp.pc])
AC_OUTPUT
