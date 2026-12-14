#!/usr/bin/env bash
# Integration checks for the parsing side: drive ./minisingh-debug with
# fixed inputs and assert on the AST dump / syntax-error output.
# Build first: make debug
set -u

BIN="${1:-./minisingh-debug}"
failures=0

if [ ! -x "$BIN" ]; then
	echo "missing binary: $BIN (run: make debug)" >&2
	exit 2
fi

check() { # name, input, expected-substring, unexpected-substring-or-empty
	local name="$1" input="$2" want="$3" reject="${4:-}"
	local out
	out=$(printf '%s\n' "$input" | "$BIN" 2>&1)
	if [ -n "$want" ] && ! [[ "$out" == *"$want"* ]]; then
		echo "FAIL $name: expected to see: $want" >&2
		echo "  input: $input" >&2
		echo "  output: $out" >&2
		failures=$((failures + 1))
		return
	fi
	if [ -n "$reject" ] && [[ "$out" == *"$reject"* ]]; then
		echo "FAIL $name: expected NOT to see: $reject" >&2
		echo "  input: $input" >&2
		echo "  output: $out" >&2
		failures=$((failures + 1))
	fi
}

PIPE_ERR="syntax error near unexpected token"
AST="[0] cmd"

check "double-pipe"      'echo | | cat'        "$PIPE_ERR" "$AST"
check "leading-pipe"     '| echo'              "$PIPE_ERR" "$AST"
check "trailing-pipe"    'echo |'              "$PIPE_ERR" "$AST"
check "simple-pipeline"  'echo hi | cat'       "[1] cmd"
check "redirect-only"    '> out.txt'           "OUT(out.txt)"
check "heredoc"          'cat <<EOF
body
EOF'                                       "HEREDOC(EOF)"

if [ "$failures" -ne 0 ]; then
	echo "minisingh_integration: $failures failure(s)" >&2
	exit 1
fi
echo "minisingh_integration: all checks passed"
