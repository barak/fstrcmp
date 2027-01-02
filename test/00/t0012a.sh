#!/bin/sh
#
# fstrcmp - fuzzy string compare library
# Copyright (C) 2027 Barak A. Pearlmutter
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3 of the License, or (at
# your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# General Public License for more details.
#
# You should have received a copy of the GNU General Public License along
# with this program. If not, see <http://www.gnu.org/licenses/>.
#


TEST_SUBJECT="multi-byte characters"
. test_prelude

LC_ALL=C.UTF-8
export LC_ALL
if test "`locale charmap 2>/dev/null`" != UTF-8
then
    echo "no C.UTF-8 locale"
    tear_down
    exit 77
fi

cat > test.ok << 'fubar'
0.7500
7500
fubar
test $? -eq 0 || no_result

# "cafe" with and without an acute accent
accented=`printf 'caf\303\251'`

fstrcmp -w "$accented" cafe > test.out
test $? -eq 0 || fail
fstrcmp -W "$accented" cafe >> test.out
test $? -eq 0 || fail

diff test.ok test.out
test $? -eq 0 || fail

pass
