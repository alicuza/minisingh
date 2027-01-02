# Partner tasks

## Conventions

- [ ] Replace each prose sketch in `srcs/` with C, add a 42 header, and add
      the file to `SRCS` in the root `Makefile`.
- [ ] Keep ≤5 functions/file, ≤25 lines/body, ≤4 params, no ternaries.
- [ ] Include what you use directly, including system headers.

## Headers

- [ ] Create `inc/env.h`: `env_init`, `env_get`, `env_set`, `env_unset`,
      `env_free`, `build_envp`.
- [ ] Create `inc/builtin.h`: `is_builtin`, `run_builtin`, `builtin_cd`,
      `builtin_echo`, `builtin_env`, `builtin_exit`, `builtin_export`,
      `builtin_pwd`, `builtin_unset`.
- [ ] Create `inc/execute.h`: `run_pipeline`, `apply_redirs`, `find_path`,
      `spawn_stage`, `pipe_advance`. Keep other execution helpers static.
- [ ] `inc/expand.h` declares `expand_word`, `expand_filename`, and
      `expand_here_line`. `build_argv` belongs to execution and is only a
      prose sketch in `srcs/execute/build_argv.c`.
- [ ] The `env_init` stub now takes `(t_shell *sh, char **envp)` in
      `inc/shell.h` and `srcs/shell/main.c`; implement that signature.

Existing headers owned by me: `inc/debug.h` (`print_ast`), `inc/utils.h`
(`valid_name`). Do not move either prototype.

## Environment — `srcs/env/`

- [ ] `env_init.c`: `env_new_entry`, `env_append`, `env_init`. Malloc-backed list,
      copy `envp` in order, add `PATH` only when missing, no other defaults.
- [ ] `env_access.c`: `env_get`, `env_set`, `env_unset`.
- [ ] `build_envp.c`: `env_count`, `build_envp`. Array and strings in
      `sh->arena`, passed straight to `execve`.
- [ ] `env_free.c`: `env_free`. Free keys, values, nodes, container.

## Expansion — `srcs/expand/`

- [ ] `expand_word.c`: `add_field`, `expand_var`, `scan_word`.
- [ ] `expand_filename.c`: `expand_filename`. Exactly one field or no filename.
- [ ] `expand_here_line.c`: `expand_here_line(sh, line, expand)`. `$VAR`/`$?`
      only, quotes literal, no splitting.

## Execution — `srcs/execute/`

- [ ] `build_argv.c`: `build_argv`. Iterate over raw command words, call
      `expand_word` for each, and flatten the resulting fields into the
      suggested arena-owned, NULL-terminated `e->argv`.
- [ ] `run_pipeline.c`: `count_stages`, `wait_status_code`, `wait_children`,
      `run_parent_builtin`, `run_pipeline`. `print_ast` under `#ifdef DEBUG`. Parent closes heredoc fds.
- [ ] `child.c`: `exec_external`, `run_child`, `fork_child`, `spawn_stage`,
      `pipe_advance`. Call `signals_child()` before `execve`.
- [ ] `redir.c`: `redir_open`, `apply_redirs`. Apply in order; close file fds,
      leave heredoc `r->fd` open.
- [ ] `path.c`: `path_join`, `path_next_dir`, `try_path_dir`, `find_path`. `PATH` left
      to right; fail when `PATH` is unset.

## Builtins — `srcs/builtin/`

- [ ] `dispatch.c`: `is_builtin`, `run_builtin`.
- [ ] `cd.c`: `builtin_cd`. One path to `chdir`, report failures. No HOME
      fallback, no OLDPWD, no PWD update.
- [ ] `echo.c`: `builtin_echo`. `-n` only.
- [ ] `pwd.c`: `builtin_pwd`. `getcwd`, no options.
- [ ] `env.c`: `builtin_env`. No options or arguments.
- [ ] `export.c`: `export_set`, `export_list`, `builtin_export`. No options.
- [ ] `unset.c`: `builtin_unset`. No options.
- [ ] `exit.c`: `builtin_exit`. One argument max, modulo 256. Use
      `shell_exit(sh, &e)` with NULL name/msg for a silent exit.

## Boundary with my side

- [ ] `srcs/parser/here_prep.c` is mine: `here_prepare` and
      `here_close_fds`. It calls your `expand_here_line`.
- [ ] Expansion runs inside `run_pipeline` into the suggested `t_exec.argv`.
      `t_cmd` has no `argv`/`argc`; `t_redir` keeps `filename` and `fd`.
- [ ] I own lexer, parser, AST, heredoc reading, shell loop, signals, helpers,
      arena. Do not edit those.

## Integration checks

- [ ] `make -n` shows `-Wall -Wextra -Werror`; a second `make` does not re-link.
- [ ] `make debug` produces `./minisingh-debug` and prints the AST; `make`
      produces silent `./minisingh`.
- [ ] `unset PATH` makes bare commands fail; `env -i ./minisingh` still finds
      commands via the startup `PATH` default.
- [ ] Heredoc materialisation uses `open`/`unlink`, no `lseek`, `getpid`,
      `mkstemp`; body larger than a pipe buffer works.
- [ ] No memory leaks outside readline; no fd leaks across lines.
