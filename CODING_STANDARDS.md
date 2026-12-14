# Coding standards

## Tracked files

`make test` runs `tests/check_tracked.sh`, which fails when a binary
file is tracked or when a tracked path matches a local ignore pattern
from `.git/info/exclude`. Local-only material lives under `local/`
(generic name on purpose: pattern files should not disclose private
filenames) or `.scratch/`; local ignore patterns live in
`.git/info/exclude`, never in a tracked `.gitignore`.

## History rewrites

Before any rebase or filter operation that rewrites commits:

1. Push a snapshot of the current history to the local bare backup
   repo (remote `local`, `~/backup/minisingh.git`) under a dated ref,
   e.g. `git push local HEAD:refs/heads/pre-rewrite-2026-12-14`.
   Bare-repo refs only grow; the snapshot survives anything done to
   the working repo afterwards.
2. Snapshot local ignored files outside the repo:
   `git ls-files --others -i --exclude-standard -z | tar --null -cf ~/backup/local-files.tar -T -`.
3. Inside rebase steps, stage tracked changes only
   (`git add -u` or explicit pathspecs); untracked local files stay
   out of rewritten commits by construction.
4. After the rewrite, verify before continuing:
   - `git diff <snapshot> HEAD --name-only` lists exactly the
     intended paths (e.g. header/comment deletions only).
   - `bash tests/check_tracked.sh` passes (no binaries tracked, no
     tracked path under a local ignore pattern).
   - Build and tests pass on the rewritten tree.
5. Restore the local-files tarball, then confirm `git status` is
   clean and local files are intact.
