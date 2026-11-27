/* ------------------------------------------------------------------ */
/* env_access — lookup, update, removal                               */
/* ------------------------------------------------------------------ */

env_get(env, key)
  Walk env's list for an exact key match; return the value (borrowed).

env_set(env, key, val, sh)
  Replace the matching key's value, or append a new entry when absent.

env_unset(env, key)
  Unlink and free the matching entry. Missing key is silent.
