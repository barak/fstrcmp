/*
 * fstrcmp - fuzzy string compare library
 * Copyright (C) 2009, 2014 Peter Miller
 *
 * This program is free software; you can redistribute it and/or modify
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
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

/*
 * Make comparisons from several threads at once, and check that the
 * results are the same as those from a single thread.
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#include <lib/fstrcmp.h>

#define THREADS 8
#define PAIRS 50
#define ROUNDS 100
#define MAXLEN 400

static struct
{
    char            s1[MAXLEN + 1];
    char            s2[MAXLEN + 1];
    wchar_t         w1[MAXLEN + 1];
    wchar_t         w2[MAXLEN + 1];
    int             expect;
} pairs[PAIRS];


static void
fill(void)
{
    int             i;
    int             j;

    for (i = 0; i < PAIRS; ++i)
    {
        int len = 1 + rand() % MAXLEN;
        for (j = 0; j < len; ++j)
        {
            pairs[i].w1[j] = pairs[i].s1[j] = 'a' + rand() % 8;
            pairs[i].w2[j] = pairs[i].s2[j] =
                rand() % 4 ? pairs[i].s1[j] : 'a' + rand() % 8;
        }
        pairs[i].expect = fstrcmpi(pairs[i].s1, pairs[i].s2);
    }
}


static int
close_to(double result, int expect)
{
    double          d = result * FSTRCMPI_IDENTICAL - expect;

    return -0.51 < d && d < 0.51;
}


static void *
worker(void *arg)
{
    int             i;

    for (i = 0; i < PAIRS * ROUNDS; ++i)
    {
        int k = (i * 7 + (int)(size_t)arg) % PAIRS;
        int expect = pairs[k].expect;

        if
        (
            fstrcmpi(pairs[k].s1, pairs[k].s2) != expect
        ||
            fwcscmpi(pairs[k].w1, pairs[k].w2) != expect
        ||
            !close_to(fstrcmp(pairs[k].s1, pairs[k].s2), expect)
        ||
            !close_to(fwcscmp(pairs[k].w1, pairs[k].w2), expect)
        )
            return "";
    }
    return NULL;
}


int
main(void)
{
    pthread_t       threads[THREADS];
    size_t          i;
    int             failures = 0;

    fill();
    for (i = 0; i < THREADS; ++i)
    {
        if (pthread_create(&threads[i], NULL, worker, (void *)i))
        {
            perror("pthread_create");
            return 99;
        }
    }
    for (i = 0; i < THREADS; ++i)
    {
        void *result;
        pthread_join(threads[i], &result);
        if (result)
            ++failures;
    }
    if (failures)
        fprintf(stderr, "wrong results in %d threads\n", failures);
    return failures != 0;
}
