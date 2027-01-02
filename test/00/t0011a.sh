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


TEST_SUBJECT="empty strings"
. test_prelude

cat > test.ok << 'fubar'
10000
10000
10000
fubar
test $? -eq 0 || no_result

for option in -P -C -W
do
    fstrcmp $option '' '' >> test.out
    test $? -eq 0 || fail
done

diff test.ok test.out
test $? -eq 0 || fail

pass
