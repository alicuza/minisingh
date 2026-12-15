# Style — minisingh

Presentation level (pair-review): deep / erorterung.

## Code

- Production code carries no comments; names and types encode
  preconditions and contracts.
- The Norm applies to submitted code, checked deterministically
  with norminette (limits are the tool's, not restated here);
  tests and debug-only blocks are exempt.

## Contracts

- Caller contracts live in `README.md`, the source of truth for
  the submitted project (e.g. allocation alignment, cleanup-hook
  memory management).

## Checks

- Mechanical edits (rename/reorder): compile the edited TU
  (`-Wall -Wextra -Werror`, project includes) + norminette on
  edited files.
- Semantic edits: `make test` (larena suite 140 checks under
  ASan+UBSan, plus `tests/check_tracked.sh`).
- Full `make test` also at node boundaries/shared-header
  changes and session end; quote command and outcome.

## Visuals

- Structure and flow: Mermaid. Memory layout: tables or counted
  monospaced offsets. Other visualisation tools are welcome as
  experiments.
