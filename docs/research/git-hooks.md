# Where should a git pre-commit hook live in this repo?

**Date:** 2026-12-15
**Scope:** Research only. No hook, Makefile target, or config change was
implemented for this note. Hook *content* (running
`tests/check_tracked.sh` + norminette on staged C files) is out of scope;
only location/install mechanism is compared.

## Recommendation (TL;DR)

**Option A — a tracked `.githooks/pre-commit`, activated per clone by
setting `core.hooksPath` (e.g. via a future `make hooks` target once,
per clone).**

Rationale, in one line each (details and citations below):

- It is the only option where the hook content is versioned, reviewed,
  and shared with the partner like any other project file, yet updates
  propagate on a normal pull with no reinstall step.
- Git's own `core.hooksPath` documentation presents it as the
  "more flexible and centralized alternative to having an
  `init.templateDir`" [git-config(1), `core.hooksPath`].
- Its one real cost for this repo — a new tracked top-level directory
  that may be copied at 42 submission — is **unknown**, not known-bad:
  nothing in-repo forbids extra tracked files (see "Verified current
  state"). If a submission rule against stray tracked files is ever
  confirmed, the fallback is Option B (local-only, see below).

## Verified current state (in this repo, 2026-12-15)

These are local observations, not documentation claims:

- Branch is `feature/larena`. `git config --get core.hooksPath` and
  `git config --get init.templateDir` both exit non-zero (unset); no
  hook/template configuration is set in any scope.
- `.git/hooks/` contains only `*.sample` files; there is no active
  `pre-commit`. There is no `.githooks/` directory.
- `Makefile` lines 112–119: `make test` builds/runs
  `tests/larena_test` and then `bash tests/check_tracked.sh`.
  There is no `hooks` target and no CI configuration in the repo.
- `tests/check_tracked.sh` fails if a tracked file is binary or a
  tracked path matches a local ignore pattern from
  `.git/info/exclude`.
- `CODING_STANDARDS.md` ("Tracked files"): local-only material lives
  under `local/` or `.scratch/`; local ignore patterns live in
  `.git/info/exclude`, "never in a tracked `.gitignore`" — although a
  tracked `.gitignore` does exist at the root with four entries
  (`a.out`, `*.sw?`, `build/`, `minisingh-debug`), which the standard's
  wording does not fully match. Either way, the precedent is:
  *machine-local concerns go in `.git/` or ignored dirs; tracked files
  are shared project material.*
- `norminette 3.3.59` is available on this machine (verified locally;
  partner-machine availability was given as context, not verified here).
- No submission/evaluation rules were found in-repo: `README.md` says
  only that the project "has been created as part of the 42 curriculum
  by hner, sancuta." A grep for submit/evaluat/forbidden/extra-file
  rules across repo markdown found none.
- Note conventions: `docs/` contains only `agents/` (issue-tracker,
  triage, domain docs — themselves locally ignored via this clone's
  `.git/info/exclude`); `.scratch/<slug>/` holds specs/issues and is
  also locally ignored. There is **no existing research-notes
  convention**, so this file starts one at `docs/research/git-hooks.md`
  (currently untracked; whether it is ever committed is a separate
  decision, and committing it would itself add a tracked
  `docs/research/` directory — the same submission-footprint question
  discussed for `.githooks/`).

## Primary-source facts (official Git documentation)

Sources are the official manuals at git-scm.com (mirrored in the local
`git` 2.56.1 man pages, checked 2026-12-15). Nothing below is from a
blog or tutorial.

1. **Default location / override.**
   "By default the hooks directory is `$GIT_DIR/hooks`, but that can be
   changed via the `core.hooksPath` configuration variable."
   — [githooks(5), DESCRIPTION](https://git-scm.com/docs/githooks)
2. **SYNOPSIS form.**
   Hooks are looked up as `$GIT_DIR/hooks/* (or git config
   core.hooksPath/*)`. — [githooks(5), SYNOPSIS](https://git-scm.com/docs/githooks)
3. **`core.hooksPath` semantics.**
   "Set this to different path, e.g. `/etc/git/hooks`, and Git will try
   to find your hooks in that directory… The path can be either
   absolute or relative. A relative path is taken as relative to the
   directory where the hooks are run (see the DESCRIPTION section of
   githooks(5))." It "is useful in cases where you'd like to centrally
   configure your Git hooks instead of configuring them on a
   per-repository basis, or as a more flexible and centralized
   alternative to having an init.templateDir where you've changed
   default hooks." Setting it to `/dev/null` disables all hooks.
   — [git-config(1), `core.hooksPath`](https://git-scm.com/docs/git-config)
4. **Hook working directory.**
   "Before Git invokes a hook, it changes its working directory to
   either $GIT_DIR in a bare repository or the root of the working
   tree in a non-bare repository" (push-time hooks excepted).
   — [githooks(5), DESCRIPTION](https://git-scm.com/docs/githooks)
   *Consequence for Option A:* a relative `core.hooksPath` of
   `.githooks` resolves against the working-tree root for
   `pre-commit` in a normal (non-bare) clone. (Deduction from facts
   3+4; other hooks/bare repos differ — see "Not settled".)
5. **Executable bit required.**
   "Hooks that don't have the executable bit set are ignored."
   — [githooks(5), DESCRIPTION](https://git-scm.com/docs/githooks)
   *Consequence:* whichever option is chosen, the installed/executed
   file must be `chmod +x`; for a tracked file (A/C) its executable bit
   must be set in the index when committed.
6. **`pre-commit` behaviour and bypass.**
   "This hook is invoked by git-commit(1), and can be bypassed with the
   `--no-verify` option… Exiting with a non-zero status from this
   script causes the `git commit` command to abort before creating a
   commit."
   — [githooks(5), `pre-commit`](https://git-scm.com/docs/githooks);
   `--no-verify`: "Bypass the `pre-commit` and `commit-msg` hooks."
   — [git-commit(1), OPTIONS](https://git-scm.com/docs/git-commit)
7. **Where per-repo config lives.**
   Repository-specific configuration is read from `$GIT_DIR/config`
   (globals from `~/.gitconfig` / XDG, system from `$(prefix)/etc/gitconfig`).
   — [git-config(1), FILES](https://git-scm.com/docs/git-config)
   *Consequence:* a `core.hooksPath` value set by `make hooks` is
   local clone state, not tracked content; it must be set once in
   every clone that wants the hook. (Deduction from fact 7.)
8. **Template copying happens at repository creation.**
   "Files and directories in the template directory whose name do not
   start with a dot will be copied to the `$GIT_DIR` after it is
   created." Template source priority: `--template` argument →
   `$GIT_TEMPLATE_DIR` → `init.templateDir` → default
   `/usr/share/git-core/templates`; the default ships sample hooks,
   disabled until renamed (dropping `.sample`).
   — [git-init(1), TEMPLATE DIRECTORY](https://git-scm.com/docs/git-init)
   `git clone` accepts the same `--template=<template-directory>`
   (see git-init(1)).
   — [git-clone(1), OPTIONS](https://git-scm.com/docs/git-clone)
9. **Re-running `git init` does not overwrite.**
   "Running `git init` in an existing repository is safe. It will not
   overwrite things that are already there. The primary reason for
   rerunning `git init` is to pick up newly added templates…"
   — [git-init(1), DESCRIPTION](https://git-scm.com/docs/git-init)
10. **`git init` may copy hooks.**
    "`git init` may copy hooks to the new repository, depending on its
    configuration."
    — [githooks(5), DESCRIPTION](https://git-scm.com/docs/githooks)

## Options compared

### A) Tracked `.githooks/pre-commit` + local `core.hooksPath`

- Mechanism: [facts 1–3] Git reads hooks from the configured path
  instead of `$GIT_DIR/hooks/`; the file itself is ordinary tracked
  content.
- Reproducibility (partner): content identical in both clones *once
  activated*; activation is one command per clone
  (`git config core.hooksPath .githooks`, or a `make hooks` wrapper).
  Until run, the hook is silently absent — same silent-absence risk
  as B/C/D for a fresh clone.
- Update propagation: best of the four. A pull that updates the
  tracked file changes what the next commit runs, with no reinstall
  (deduction from facts 2+7: the pointer is in local config, the
  target is tracked content that pull updates).
- Submission footprint: adds one tracked top-level directory
  `.githooks/` (plus a `hooks` target in the already-tracked
  `Makefile`). Whether 42 evaluation copies/objects to it is **not
  settled by any source found** — see "Not settled".
- Fit with repo precedent: `.githooks/` is shared/project material,
  like `tests/check_tracked.sh` (which it would invoke) — but it sits
  *outside* the already-tracked `tests/` tree. A variant worth
  considering at implementation time (not researched as a separate
  option): point `core.hooksPath` at an existing tracked directory —
  git-config imposes no particular path (fact 3) — trading a
  conventional `.githooks/` name for zero new top-level footprint.
- Setup friction: once per clone; near-zero thereafter.

### B) Directly in `.git/hooks/pre-commit`

- Mechanism: the default location [fact 1]; no config needed.
- Reproducibility: none. The file is local clone state under
  `$GIT_DIR` [fact 7's config-file location is the analogue; the hooks
  dir is likewise inside `.git/`], created/cloned nowhere. Each
  partner maintains an independent copy; content can silently diverge.
- Update propagation: none. Improvements require re-distributing the
  file by hand (chat, copy-paste, a script kept elsewhere).
- Submission footprint: zero — nothing tracked, nothing submitted.
  This is the cleanest option on this axis.
- Fit with repo precedent: strongest. `CODING_STANDARDS.md` already
  treats `.git/`-local material (`.git/info/exclude`) as the home for
  machine-local concerns.
- Setup friction: zero *tooling*, but non-zero discipline: the file
  must be created (and `chmod +x`, fact 5) by hand in every clone,
  and is lost on re-clone.
- Verdict: right choice **if** the hook is a personal guardrail. Wrong
  choice as stated if the intent is "a project guardrail in both
  clones" — B provides no mechanism to guarantee that.

### C) Tracked source copied/symlinked by Makefile into `.git/hooks/`

- Mechanism: tracked source (same content-sharing as A) plus a
  `make hooks` install step that copies or symlinks it to the default
  location [fact 1].
- Reproducibility: content shared and reviewed like A; activation
  step per clone like A.
- Update propagation: copy → **stale until `make hooks` is re-run**
  after a pull (deduction: nothing in the copied file tracks its
  source). Symlink → propagates like A, at the cost of a symlink
  inside `.git/hooks/` pointing back into the worktree (relative
  target must be chosen carefully; portability beyond this Linux
  setup was not researched).
- Submission footprint: identical to A (the tracked source is
  submitted either way), so C buys nothing over A on this axis.
- Fit with repo precedent: tracked source is shared material (fits);
  the installed copy in `.git/hooks/` is local (fits). Two homes for
  one logical file is the friction.
- Setup friction: once per clone, plus once per hook *change*
  (copy variant), plus overwrite/conflict handling if a sample or
  pre-existing hook is in the way.
- Verdict: strictly more moving parts than A for the same sharing
  benefit, unless avoiding a persistent `core.hooksPath` setting is
  itself a requirement (no evidence of that here; fact 3 shows
  `core.hooksPath` per-repo is a first-class, documented mechanism).

### D) `init.templateDir` / template repo

- Mechanism: templates are copied into `$GIT_DIR` when a repository
  is created [fact 8]; `git clone --template` does the same for
  clones [git-clone(1)].
- Reproducibility: a template configured machine-wide
  (`init.templateDir` / `GIT_TEMPLATE_DIR` [fact 8]) seeds *every*
  new repo on that machine — broader than this project wants, and
  still per-machine state, not tracked content. A template *inside*
  this repo has a chicken-and-egg problem: it can only be referenced
  (`--template=<path>`) at init/clone time, i.e. before/without the
  checkout that would contain it; post-clone use means re-running
  init/clone-time steps by hand.
- Update propagation: worst of the four. Re-running `git init`
  "will not overwrite things that are already there" [fact 9], so an
  updated template hook does **not** replace an existing
  `.git/hooks/pre-commit`; the stale copy wins silently. There is
  also the dotfile gotcha: template entries whose names start with a
  dot are not copied [fact 8] — a tracked template named e.g.
  `.templates/hooks/…` needs its *contents* laid out accordingly.
- Submission footprint: depends where the template lives; in-repo
  template = tracked stray material like A/C, out-of-repo template =
  nothing submitted but also nothing shared with the partner.
- Fit with repo precedent: templates are machine-setup material
  (like `.git/info/exclude`), but unlike A's target file they are
  not versioned with the project.
- Verdict: designed for seeding defaults on a machine, not for
  versioning a per-project hook across two existing clones. Git's
  own docs frame `core.hooksPath` as the alternative to
  "an init.templateDir where you've changed default hooks" [fact 3].
  Reject for this repo.

## Cross-cutting: bypassability (all four options equal)

- Any `pre-commit` hook, wherever it lives, "can be bypassed with the
  `--no-verify` option" [fact 6], and all hooks can be disabled by
  pointing `core.hooksPath` at `/dev/null` [fact 3]. Client-side
  hooks are therefore an accident-guardrail, not enforcement; the
  docs' enforcement-grade hooks (`pre-receive`, `update`) run on the
  *receiving* repository [githooks(5)], and this repo has no CI/server
  hook location in play. Location choice does not change this.
- All options fail silently when not installed in a clone (fresh
  clone before setup; re-clone losing `.git/hooks/`). Only A/C make
  the *content* identical once installed; only A makes updates
  automatic after that single setup.

## Recommendation for this repo

**Adopt A** (tracked `.githooks/pre-commit` + one-time
`git config core.hooksPath .githooks`, surfaced as `make hooks`),
because the stated intent is a *two-person project guardrail*, and A
is the only option with (i) versioned/shared content, (ii) automatic
update propagation on pull, and (iii) a documented, git-native
activation mechanism [facts 1–3]. C matches A's sharing but adds a
stale-copy/symlink failure mode for no submission benefit; D cannot
update existing clones [fact 9]; B cannot share at all.

Conditions/risks to accept explicitly with A:

1. **42 submission footprint is unknown** (see below). If the project
   subject or evaluator instructions — none found in-repo — forbid or
   penalise extra tracked files, drop to **B** (personal guardrail,
   zero footprint) rather than C/D, which keep the footprint and add
   failure modes. The zero-new-top-level-dir variant of A (pointing
   `core.hooksPath` into the already-tracked `tests/` tree) is the
   middle path if conventional naming is negotiable.
2. **Silent non-install:** a partner who never runs `make hooks`
   commits unguarded with no warning from git. Mitigation is
   documentation/onboarding (e.g. a line in `CODING_STANDARDS.md` or
   README alongside the future target), not a git mechanism — flagged
   here, not implemented.
3. **Executable bit:** the tracked file must be committed executable
   or git ignores it [fact 5]; verify at implementation time with
   `git ls-files --stage`.
4. **`--no-verify` bypass** is inherent [fact 6]; treat the hook as
   guardrail, keep `make test` as the real gate.

## What the primary docs do *not* settle

- **42 submission behaviour.** Whether the evaluator copies the whole
  repo (including a tracked `.githooks/` or `docs/research/`), ignores
  unknown files, or penalises non-source files: no in-repo rule and
  no primary source found. This is the single largest unknown in the
  A-vs-B trade-off and must be settled from the project subject /
  peer-evaluation instructions, not from git docs.
- **Norminette availability on the partner's machine:** whether
  norminette 3.3.59 is available there (only this machine was verified) — an
  *availability*, not location, question; a hook that hard-fails on a
  missing `norminette` binary would be a content decision.
- **Relative `core.hooksPath` for other hooks / bare repos:** fact 4
  gives the non-bare working-tree root for `pre-commit`, with
  push-time hooks as an exception; a deployment that later adds
  `pre-push` or uses linked worktrees should re-check the resolution
  base rather than assume `.githooks` always means worktree-root.
- **Symlink portability (Option C)** and template-layout conventions
  (Option D) beyond fact 8's dotfile rule: not covered by the manuals
  consulted and not needed if A is chosen.
- **Why `.gitignore` is tracked despite `CODING_STANDARDS.md` saying
  patterns live in `.git/info/exclude` "never in a tracked
  `.gitignore`":** pre-existing inconsistency in the repo, noted in
  "Verified current state"; it does not affect the hook-location
  comparison but is worth tidying separately.

## Sources

- githooks(5) — https://git-scm.com/docs/githooks
- git-config(1), `core.hooksPath` + FILES — https://git-scm.com/docs/git-config
- git-init(1), TEMPLATE DIRECTORY + DESCRIPTION — https://git-scm.com/docs/git-init
- git-clone(1), `--template` — https://git-scm.com/docs/git-clone
- git-commit(1), `--no-verify` — https://git-scm.com/docs/git-commit
- Local man pages from git 2.56.1 (`man 5 githooks`, `git config --help`,
  `git init --help`, `git clone --help`, `git commit --help`), checked
  against the pages above.
- In-repo: `CODING_STANDARDS.md`, `Makefile`, `tests/check_tracked.sh`,
  `README.md`, `docs/agents/issue-tracker.md`, `.scratch/larena/spec.md`,
  and `git config --get` / `ls .git/hooks` observations (2026-12-15).
