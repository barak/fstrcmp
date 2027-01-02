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
 */

#include <lib/fstrcmp.h>

#define ELEMENT char
#include <lib/common.h>


double
fmemcmp(const void *data1, size_t size1, const void *data2, size_t size2)
{
    size_t          total;
    size_t          common;

    total = size1 + size2;
    if (total == 0)
        return FSTRCMP_IDENTICAL;
    if (count_common(data1, size1, data2, size2, &common) < 0)
        return FSTRCMP_ERROR;
    return common / (double)total;
}


int
fmemcmpi(const void *data1, size_t size1, const void *data2, size_t size2)
{
    size_t          total;
    size_t          common;

    total = size1 + size2;
    if (total == 0)
        return FSTRCMPI_IDENTICAL;
    if (count_common(data1, size1, data2, size2, &common) < 0)
        return FSTRCMPI_ERROR;

    /*
     * Calculate as size_t, even though we return int, to avoid overflow,
     * and round to nearest.
     */
    return (FSTRCMPI_IDENTICAL * common + total / 2) / total;
}
