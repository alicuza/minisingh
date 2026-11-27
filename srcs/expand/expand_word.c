/* ------------------------------------------------------------------ */
/* expand_word — scan one raw word                                    */
/* ------------------------------------------------------------------ */

add_field(fields, count, start, length)
  Add one field slice to fields and increment count.

expand_var(sh, source, position)
  Substitute $? or $NAME; otherwise literal. Return consumed length.

scan_word(sh, raw, fields, count)
  Walk raw: track quotes, substitute vars, split on unquoted blanks,
  and omit the quote characters themselves.
