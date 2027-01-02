#include "utils.h"

bool	is_blank(char c)
{
	return (c == ' ' || c == '\t');
}

bool	is_field_blank(char c)
{
	return (is_blank(c) || c == '\n');
}

bool	is_operator(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

bool	is_quote(char c)
{
	return (c == '\'' || c == '"');
}

bool	is_metachar(char c)
{
	return (is_blank(c) || is_operator(c));
}
