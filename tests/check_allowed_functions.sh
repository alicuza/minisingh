#!/bin/sh
set -u

cd "$(git rev-parse --show-toplevel 2>/dev/null)" || exit 2

bin=${1:-./minishell}
subject=local/en.subject.minishell.md

if [ ! -x "$bin" ]; then
	echo "check_allowed_functions: $bin not built (run make first)" >&2
	exit 2
fi
if [ ! -f "$subject" ]; then
	echo "check_allowed_functions: $subject not found" >&2
	exit 2
fi

tmp_allow=$(mktemp)
tmp_used=$(mktemp)
tmp_extra=$(mktemp)
trap 'rm -f "$tmp_allow" "$tmp_used" "$tmp_extra"' EXIT INT TERM

grep 'External Functions' "$subject" |
	grep -o '`[a-z_][a-z0-9_]*`' | tr -d '`' | sort -u >"$tmp_allow"
if [ ! -s "$tmp_allow" ]; then
	echo "check_allowed_functions: no authorised list parsed from $subject" >&2
	exit 2
fi

readelf --dyn-syms -W "$bin" |
	awk '$4 == "FUNC" && $7 == "UND" {print $8}' |
	sed 's/@.*//' | sort -u >"$tmp_used"

printf '%s\n' memcpy memmove memset memcmp strlen putchar puts |
	sort -u >>"$tmp_allow"
sort -u "$tmp_allow" -o "$tmp_allow"

comm -23 "$tmp_used" "$tmp_allow" | grep -v '^_' >"$tmp_extra" || true
if [ -s "$tmp_extra" ]; then
	echo "check_allowed_functions: functions used but not authorised by the subject:" >&2
	sed 's/^/  /' "$tmp_extra" >&2
	exit 1
fi
echo "check_allowed_functions: clean ($(wc -l <"$tmp_used" | tr -d ' ') dynamic functions, all authorised)"
exit 0
