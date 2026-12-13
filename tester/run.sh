#!/bin/bash
# Uso: bash tester/run.sh
RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
FALLOS=0

probar() # carpeta sufijo flag
{
	local dir="$RAIZ/$1"
	local fuentes=("$dir/get_next_line$2.c" "$dir/get_next_line_utils$2.c" "$RAIZ/tester/test.c")
	for bs in defecto 1 42 9999 10000000; do
		local d=()
		[ "$bs" != defecto ] && d=(-D "BUFFER_SIZE=$bs")
		echo "== $1, BUFFER_SIZE=$bs"
		if ! cc -Wall -Wextra -Werror "${d[@]}" $3 -g -fsanitize=address -I"$dir" "${fuentes[@]}" -o "$TMP/t"; then
			echo "  KO  no compila"; FALLOS=1; continue
		fi
		(cd "$TMP" && ./t) || FALLOS=1
	done
	echo "== $1, fugas de memoria"
	cc $3 -I"$dir" "${fuentes[@]}" -o "$TMP/t" || return
	if command -v valgrind >/dev/null; then
		(cd "$TMP" && valgrind -q --leak-check=full --error-exitcode=1 ./t >/dev/null)
	elif command -v leaks >/dev/null; then
		(cd "$TMP" && leaks --atExit -- ./t >leaks.txt 2>&1) || { grep -i leak "$TMP/leaks.txt"; false; }
	else
		echo "  --  no hay valgrind ni leaks"; return
	fi
	if [ $? = 0 ]; then echo "  OK  sin fugas"; else echo "  KO  fugas"; FALLOS=1; fi
}

probar "Sin bonus" "" ""
probar "Bonus" "_bonus" "-DBONUS"

echo "== Norminette"
if command -v norminette >/dev/null; then
	norminette "$RAIZ/Sin bonus" "$RAIZ/Bonus" || FALLOS=1
else
	echo "  --  no instalada"
fi

echo
if [ $FALLOS = 0 ]; then echo "TODO OK"; else echo "HAY FALLOS"; fi
exit $FALLOS
