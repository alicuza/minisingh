build_argv(e)
  Iterate over e->cmd->words in order. For each raw word, call
  expand_word(e->sh, word->text, &count) and append every returned field
  to e->argv. Omit zero-field words and preserve empty fields. The array
  lives in e->sh->arena and ends with NULL.
