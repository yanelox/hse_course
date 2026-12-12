#!/bin/sh
# Замеры производительности для семинара «Рекурсия».
#
# Использование:
#   ./bench.sh              — быстрый прогон (fib(35), tail 10^6)
#   FIB_N=45 ./bench.sh     — медленный, но наглядный прогон Фибоначчи
#   TAIL_N=100000 ./bench.sh— контроль глубины в хвостовой рекурсии
#
# Скрипт собирает примеры в ../build и замеряет:
#   1) fib: рекурсию против итерации (время и пиковая память);
#   2) tail: TCO на -O2 против переполнения стека на -O0.
set -eu

DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
EX="$DIR/../examples"
BUILD="$DIR/../build"
mkdir -p "$BUILD"

CC=${CC:-gcc}
CFLAGS="-std=c99 -Wall -Wextra -g -UNDEBUG"
FIB_N=${FIB_N:-35}
TAIL_N=${TAIL_N:-1000000}

echo "== Сборка примеров =="
$CC $CFLAGS -O0 -o "$BUILD/fact"        "$EX/fact.c"
$CC $CFLAGS -O0 -o "$BUILD/fib"         "$EX/fib.c"
$CC $CFLAGS -O0 -o "$BUILD/gcd"         "$EX/gcd.c"
$CC $CFLAGS -O0 -o "$BUILD/binsearch"   "$EX/binsearch.c"
$CC $CFLAGS -O0 -o "$BUILD/print_binary" "$EX/print_binary.c"
$CC $CFLAGS -O0 -o "$BUILD/tail_O0"     "$EX/tail.c"
$CC $CFLAGS -O2 -o "$BUILD/tail_O2"     "$EX/tail.c"

echo
echo "== Фибоначчи: fib($FIB_N) =="
/usr/bin/time -f "  рекурсивная : %es, %M KB" "$BUILD/fib" rec   "$FIB_N" > /dev/null
/usr/bin/time -f "  итеративная : %es, %M KB" "$BUILD/fib" iter  "$FIB_N" > /dev/null

echo
echo "== Хвостовая рекурсия: sum_to($TAIL_N, 0) =="
/usr/bin/time -f "  -O2 (TCO) : %es, %M KB" "$BUILD/tail_O2" "$TAIL_N"
if "$BUILD/tail_O0" "$TAIL_N" > /dev/null 2>&1; then
    echo "  -O0       : неожиданно отработал (уменьшьте TAIL_N?)"
else
    echo "  -O0       : переполнение стека — ожидаемо без TCO"
fi

echo
echo "== Правильность эталонных примеров =="
"$BUILD/fact"
"$BUILD/gcd" | tail -n 3
"$BUILD/binsearch" | grep -c ok
"$BUILD/print_binary"