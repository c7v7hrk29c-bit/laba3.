#!/bin/sh
set -e

dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT

./houses -g 3 -o "$dir/data"
test "$(wc -l < "$dir/data")" -eq 3
./houses -P -i "$dir/data" > "$dir/table"
test "$(wc -l < "$dir/table")" -eq 4

a="Маяк,Центр,кирпичный,1980,0,0,45,5,50.00"
b="Юг,Центр,кирпичный,1990,0,0,45,5,50.00"
c="Север,Центр,монолитный,2010,0,0,45,5,50.00"
printf '%s\n' "$b" "$c" "$a" > "$dir/input"
printf '%s\n' "$a" "$b" "$c" > "$dir/up"
printf '%s\n' "$c" "$b" "$a" > "$dir/down"

for method in shell patience
do
    ./houses -s -a "$method" < "$dir/input" > "$dir/result"
    cmp "$dir/result" "$dir/up"

    ./houses -s -a "$method" -t D < "$dir/input" > "$dir/result"
    cmp "$dir/result" "$dir/down"
done

expect_error() {
    status=0
    ./houses "$@" > "$dir/out" 2> "$dir/err" || status=$?

    test "$status" -eq 1
    test -s "$dir/err"
    test ! -s "$dir/out"
}

expect_error
expect_error -g 0
expect_error -g -1
expect_error -s -P
expect_error -s -a invalid
expect_error -s -t X
expect_error -s --key=invalid
expect_error -s -i "$dir/absent"

echo 'A,B' | expect_error -s

echo 'Все проверки пройдены.'