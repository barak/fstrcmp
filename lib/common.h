/*
 * fstrcmp - fuzzy string compare library
 * Copyright (C) 2009 Peter Miller
 *
 *
 * Derived from gettext 0.17
 * Copyright (C) 1988-2006 Free Software Foundation, Inc.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *
 * Derived from GNU diff 2.7, analyze.c et al.
 *
 * The basic idea is to consider two vectors as similar if, when
 * transforming the first vector into the second vector through a
 * sequence of edits (inserts and deletes of one element each), this
 * sequence is short - or equivalently, if the ordered list of elements
 * that are untouched by these edits is long.  For a good introduction
 * to the subject, read about the "Levenshtein distance" in Wikipedia.
 *
 * The basic algorithm is described in:
 * "An O(ND) Difference Algorithm and its Variations", Eugene Myers,
 * Algorithmica Vol. 1 No. 2, 1986, pp. 251-266;
 * see especially section 4.2, which describes the variation used below.
 *
 * The basic algorithm was independently discovered as described in:
 * "Algorithms for Approximate String Matching", E. Ukkonen, Information
 * and Control Vol. 64, 1985, pp. 100-118.
 *
 * Unless the 'find_minimal' flag is set, this code uses the
 * TOO_EXPENSIVE heuristic, by Paul Eggert, to limit the cost to
 * O(N**1.5 log N) at the price of producing suboptimal output for large
 * inputs with many differences.
 */

/*
 * This is the implementation of the comparison functions.  Before
 * including this file, define ELEMENT as the type of the elements being
 * compared.
 */

#include <sys/types.h>
#include <limits.h>
#include <stdlib.h>

#include <lib/minmax.h>
#include <lib/nmalloc.h>

#define EQUAL(x,y) ((x) == (y))
#define OFFSET ssize_t
#define EXTRA_CONTEXT_FIELDS \
  /* The number of elements inserted or deleted. */ \
  size_t edit_count;
#define NOTE_DELETE(ctxt, xoff) ctxt->edit_count++
#define NOTE_INSERT(ctxt, yoff) ctxt->edit_count++
/*
 * We don't need USE_HEURISTIC, since it is unlikely in typical uses of
 * fstrcmp().
 */
#include <lib/diffseq.h>


/*
 * Because fstrcmp is typically called multiple times, attempt to
 * minimize the number of memory allocations performed.  Thus, let a
 * call reuse the memory already allocated by the previous call, if
 * it is sufficient.
 *
 * This isn't thread safe.
 */
static ssize_t *buffer;
static size_t bufmax;


/*
 * Count the elements that the two vectors have in common, including both
 * copies, so that the result is size1 + size2 if they are identical.
 * Return 0 on success, or -1 if there is not enough memory.
 *
 * The result of a comparison is
 *
 *     ((number of elements in common) / (average length of the vectors)).
 *
 * This is admittedly biased towards finding that the vectors are
 * similar, however it does produce meaningful results.
 */
static int
count_common(const void *data1, size_t size1, const void *data2, size_t size2,
    size_t *common)
{
    struct context  ctxt;
    size_t          i;
    size_t          fdiag_len;

    *common = 0;
    if (size1 == 0 || size2 == 0)
        return 0;

    /*
     * Set TOO_EXPENSIVE to be approximate square root of input size,
     * bounded below by 256.
     */
    ctxt.too_expensive = 1;
    for (i = size1 + size2; i != 0; i >>= 2)
        ctxt.too_expensive <<= 1;
    if (ctxt.too_expensive < 256)
        ctxt.too_expensive = 256;

    /*
     * Allocate memory for fdiag and bdiag.
     */
    fdiag_len = size1 + size2 + 3;
    if (fdiag_len > bufmax)
    {
        /* Need more memory.  */
        bufmax = 2 * bufmax;
        if (fdiag_len > bufmax)
            bufmax = fdiag_len;
        /*
         * Calling realloc() would be a waste: buffer's contents do not
         * need to be preserved.
         */
        free(buffer);
        buffer = fstrcmp_nmalloc(bufmax, 2 * sizeof(*buffer));
        if (!buffer)
        {
            bufmax = 0;
            return -1;
        }
    }
    ctxt.fdiag = buffer + size2 + 1;
    ctxt.bdiag = ctxt.fdiag + fdiag_len;

    /*
     * Now do the main comparison algorithm
     */
    ctxt.xvec = data1;
    ctxt.yvec = data2;
    ctxt.edit_count = 0;
    compareseq(0, size1, 0, size2, 0, &ctxt);
    *common = size1 + size2 - ctxt.edit_count;
    return 0;
}
