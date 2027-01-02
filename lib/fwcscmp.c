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

#include <wchar.h>

#define ELEMENT wchar_t
#include <lib/common.h>


double
fwcscmp(const wchar_t *wcs1, const wchar_t *wcs2)
{
    size_t          size1;
    size_t          size2;
    size_t          total;
    size_t          common;

    size1 = wcslen(wcs1);
    size2 = wcslen(wcs2);
    total = size1 + size2;
    if (total == 0)
        return FSTRCMP_IDENTICAL;
    if (count_common(wcs1, size1, wcs2, size2, &common) < 0)
        return FSTRCMP_ERROR;
    return common / (double)total;
}


int
fwcscmpi(const wchar_t *wcs1, const wchar_t *wcs2)
{
    size_t          size1;
    size_t          size2;
    size_t          total;
    size_t          common;

    size1 = wcslen(wcs1);
    size2 = wcslen(wcs2);
    total = size1 + size2;
    if (total == 0)
        return FSTRCMPI_IDENTICAL;
    if (count_common(wcs1, size1, wcs2, size2, &common) < 0)
        return FSTRCMPI_ERROR;

    /*
     * Calculate as size_t, even though we return int, to avoid overflow,
     * and round to nearest.
     */
    return (FSTRCMPI_IDENTICAL * common + total / 2) / total;
}
