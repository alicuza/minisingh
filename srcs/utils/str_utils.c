#include "utils.h"

bool	word_has_quote(char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		if (is_quote(s[i]))
			return (true);
		i++;
	}
	return (false);
}

char	*strip_quotes(char *s)
{
	size_t	i;
	size_t	j;
	char	quote;

	i = 0;
	j = 0;
	quote = 0;
	while (s[i])
	{
		if (!quote && is_quote(s[i]))
			quote = s[i];
		else if (quote && s[i] == quote)
			quote = 0;
		else
			s[j++] = s[i];
		i++;
	}
	s[j] = '\0';
	return (s);
}

/*
valid_name(s)
  An empty string is not a valid name. The first character must be a
  letter or an underscore. Every following character up to the equals
  sign must be a letter, a digit, or an underscore. Return true only
  when the whole key passes; otherwise return false.
*/
