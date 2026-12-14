#!/usr/bin/env bash
# Guardrail: fail if a binary file is tracked, or if a tracked path
# matches a local ignore pattern (.git/info/exclude when present).
# Reports offending tracked paths only, never the matched pattern.
set -u

fail=0

while IFS= read -r -d '' f; do
	if python3 -c 'import sys; sys.exit(1 if b"\0" in open(sys.argv[1], "rb").read(8192) else 0)' "$f"; then
		:
	else
		echo "check_tracked: tracked binary file: $f" >&2
		fail=1
	fi
done < <(git ls-files -z)

if [ -f .git/info/exclude ]; then
	while IFS= read -r -d '' f; do
		if git check-ignore -q --no-index "$f"; then
			echo "check_tracked: tracked path under local ignore: $f" >&2
			fail=1
		fi
	done < <(git ls-files -z)
fi

exit "$fail"
