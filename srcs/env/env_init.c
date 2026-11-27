/* ------------------------------------------------------------------ */
/* env_init — build the environment list                              */
/* ------------------------------------------------------------------ */

env_new_entry(src)
  Split src at '='. Malloc the entry, key and value; valueless keys get "".

env_append(env, src, sh)
  Append the entry built from src to the end of env's list. Oom on failure.

env_init(sh, envp)
  Copy each envp string in order. Add PATH only when missing (env -i case).
  No other defaults.
