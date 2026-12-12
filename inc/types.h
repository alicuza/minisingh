#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>
# include <stddef.h>
# include "larena.h"

typedef struct s_env_entry
{
	char				*key;
	char				*val;
	struct s_env_entry	*next;
}	t_env_entry;

typedef struct s_env
{
	t_env_entry	*head;
	t_env_entry *end;
}	t_env;

typedef enum e_ttype
{
	T_WORD,
	T_PIPE,
	T_IN,
	T_OUT,
	T_APPEND,
	T_HEREDOC,
	T_EOF,
	T_COUNT
}	t_ttype;

typedef enum e_redir_type
{
	R_IN,
	R_OUT,
	R_APPEND,
	R_HEREDOC,
	R_COUNT
}	t_redir_type;

typedef enum e_lex_status
{
	LEX_NONE,
	LEX_OK,
	LEX_EOF,
	LEX_EMPTY,
	LEX_ERR_QUOTE,
	LEX_COUNT
}	t_lex_status;

typedef enum e_parse_status
{
	PARSE_NONE,
	PARSE_OK,
	PARSE_ERR_SYNTAX,
	PARSE_COUNT
}	t_parse_status;

typedef struct s_token
{
	t_ttype			type;
	char			*text;
	struct s_token	*next;
}	t_token;

typedef struct s_lexer
{
	char			*src;
	size_t			i;
	t_lex_status	status;
	t_larena		*arena;
	t_token			*head;
	t_token			*tail;
}	t_lexer;

typedef struct s_word
{
	char			*text;
	struct s_word	*next;
}	t_word;

typedef struct s_here_line
{
	char				*text;
	struct s_here_line	*next;
}	t_here_line;

typedef struct s_redir
{
	char			*word;
	char			*filename;
	int				fd;
	t_here_line		*body;
	t_here_line		*body_tail;
	struct s_redir	*next;
	t_redir_type	type;
	bool			expand_here_body;
}	t_redir;

typedef struct s_cmd
{
	t_word			*words;
	t_word			*words_tail;
	t_redir			*redirs;
	t_redir			*redirs_tail;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_shell
{
	t_larena	arena;
	t_env		*env;
	int			status;
	bool		is_interactive;
}	t_shell;

/* Suggested execution state — comment kept as guidance, not compiled.
typedef struct s_exec
{
	t_shell	*sh;
	t_cmd	*cmd;
	char	**argv;
	int		prev;
	int		fd[2];
}	t_exec;
*/

typedef struct s_parser
{
	t_shell			*sh;
	t_token			*cur;
	t_cmd			*head;
	t_cmd			*tail;
	t_parse_status	status;
}	t_parser;

typedef struct s_error
{
	char	*name;
	char	*msg;
	int		status;
}	t_error;

#endif
