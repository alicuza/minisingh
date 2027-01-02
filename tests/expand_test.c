#include <stdio.h>
#include <string.h>
#include "expand.h"
#include "env.h"
#include "shell.h"
#include "larena.h"
#include "lexer.h"
#include "parser.h"

static int	g_failures;
static int	g_checks;

#define CHECK(cond) do { \
	g_checks++; \
	if (!(cond)) { \
		g_failures++; \
		fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
	} \
} while (0)

static t_shell	*test_shell(void)
{
	static t_shell	sh;
	char			*empty;

	empty = NULL;
	sh.arena = larena_init(1024, NULL, NULL);
	sh.env = env_init(&empty);
	sh.status = 0;
	sh.is_interactive = false;
	ft_set_env_kv(&sh, "HOME", "/home/test");
	ft_set_env_kv(&sh, "T", "tval");
	ft_set_env_kv(&sh, "VAR1", "v1");
	ft_set_env_kv(&sh, "VAR", "v");
	ft_set_env_kv(&sh, "_X", "under");
	ft_set_env_kv(&sh, "USER", "u");
	return (&sh);
}

static void	expect_word(t_shell *sh, char *word, char **expected, size_t count)
{
	size_t	i;
	size_t	got;
	char	**fields;

	fields = expand_word(sh, word, &got);
	CHECK(got == count);
	CHECK(fields != NULL);
	if (fields)
	{
		CHECK(fields[got] == NULL);
		i = 0;
		while (i < count && i < got)
		{
			CHECK(strcmp(fields[i], expected[i]) == 0);
			i++;
		}
	}
	larena_reset(&sh->arena);
}

static void	expect_here(t_shell *sh, char *line, bool expand, char *expected)
{
	char	*got;

	got = expand_here_line(sh, line, expand);
	CHECK(got != NULL);
	if (got)
	{
		CHECK(strcmp(got, expected) == 0);
		CHECK(got != line);
	}
	larena_reset(&sh->arena);
}

static void	test_here_line_enabled(void)
{
	t_shell	*sh;

	sh = test_shell();
	expect_here(sh, "$HOME", true, "/home/test");
	expect_here(sh, "home is $HOME!", true, "home is /home/test!");
	sh->status = 42;
	expect_here(sh, "status was $?", true, "status was 42");
	sh->status = 0;
	expect_here(sh, "a[$UNDEFINED_XYZ]b", true, "a[]b");
	expect_here(sh, "$UNDEFINED_XYZ", true, "");
	expect_here(sh, "'$HOME' \"$HOME\"", true, "'/home/test' \"/home/test\"");
	ft_set_env_kv(sh, "X", "a  b\tc");
	expect_here(sh, "x $X  y", true, "x a  b\tc  y");
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_here_line_edge_cases(void)
{
	t_shell	*sh;

	sh = test_shell();
	expect_here(sh, "$", true, "$");
	expect_here(sh, "cost $.", true, "cost $.");
	expect_here(sh, "$$", true, "$$");
	expect_here(sh, "$$HOME", true, "$/home/test");
	sh->status = 42;
	expect_here(sh, "$$?", true, "$42");
	sh->status = 0;
	expect_here(sh, "$1", true, "$1");
	expect_here(sh, "${HOME}", true, "${HOME}");
	expect_here(sh, "$To", true, "");
	expect_here(sh, "x$To y", true, "x y");
	expect_here(sh, "$USER$NOTFOUND$HOME$", true, "u/home/test$");
	expect_here(sh, "", true, "");
	ft_set_env_kv(sh, "X", "echo x | grep x");
	expect_here(sh, "$X", true, "echo x | grep x");
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_here_line_disabled_and_arena(void)
{
	t_shell	*sh;
	char	buf[] = "literal $HOME and $?";
	char	*got;

	sh = test_shell();
	expect_here(sh, "$HOME $?", false, "$HOME $?");
	expect_here(sh, "'$HOME' \"$HOME\"", false, "'$HOME' \"$HOME\"");
	expect_here(sh, "", false, "");
	CHECK(expand_here_line(sh, NULL, true) == NULL);
	CHECK(expand_here_line(sh, NULL, false) == NULL);
	larena_reset(&sh->arena);
	got = expand_here_line(sh, buf, false);
	CHECK(got != NULL);
	CHECK(got != buf);
	buf[0] = 'X';
	CHECK(got && strcmp(got, "literal $HOME and $?") == 0);
	larena_reset(&sh->arena);
	got = expand_here_line(sh, "$HOME", true);
	CHECK(got != NULL);
	CHECK(got && got != ft_get_env(sh->env, "HOME"));
	ft_set_env_kv(sh, "HOME", "/changed");
	CHECK(got && strcmp(got, "/home/test") == 0);
	larena_reset(&sh->arena);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_var_and_status(void)
{
	t_shell	*sh;
	char	*home[] = {"/home/test"};
	char	*status[] = {"42"};
	char	*plain[] = {"hello"};
	char	*dollar[] = {"$"};

	sh = test_shell();
	expect_word(sh, "$HOME", home, 1);
	expect_word(sh, "hello", plain, 1);
	sh->status = 42;
	expect_word(sh, "$?", status, 1);
	sh->status = 0;
	expect_word(sh, "$UNDEFINED_XYZ", NULL, 0);
	expect_word(sh, "$To", NULL, 0);
	expect_word(sh, "$", dollar, 1);
	expect_word(sh, "$VAR1", (char *[]){"v1"}, 1);
	expect_word(sh, "$_X", (char *[]){"under"}, 1);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_quotes_and_splitting(void)
{
	t_shell	*sh;

	sh = test_shell();
	expect_word(sh, "'$HOME'", (char *[]){"$HOME"}, 1);
	expect_word(sh, "\"$HOME\"", (char *[]) {"/home/test"}, 1);
	expect_word(sh, "\"a  b\"", (char *[]){"a  b"}, 1);
	expect_word(sh, "a  b", (char *[]){"a", "b"}, 2);
	ft_set_env_kv(sh, "X", "a  b\tc");
	expect_word(sh, "$X", (char *[]){"a", "b", "c"}, 3);
	expect_word(sh, "\"$X\"", (char *[]){"a  b\tc"}, 1);
	ft_set_env_kv(sh, "X", "  a  b  ");
	expect_word(sh, "$X", (char *[]){"a", "b"}, 2);
	expect_word(sh, "\"$X\"", (char *[]){"  a  b  "}, 1);
	expect_word(sh, "a\"b c\"d", (char *[]){"ab cd"}, 1);
	expect_word(sh, "\" \"", (char *[]){" "}, 1);
	expect_word(sh, "\"a\"\" \"b\"", (char *[]){"a b"}, 1);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_empty_quotes_and_adjacency(void)
{
	t_shell	*sh;

	sh = test_shell();
	expect_word(sh, "\"\"", (char *[]){""}, 1);
	expect_word(sh, "''", (char *[]){""}, 1);
	expect_word(sh, "\"$UNDEFINED_XYZ\"", (char *[]){""}, 1);
	expect_word(sh, "\"$UNDEFINED_XYZ\"x", (char *[]){"x"}, 1);
	expect_word(sh, "x\"$UNDEFINED_XYZ\"", (char *[]){"x"}, 1);
	expect_word(sh, "a\"\"b", (char *[]){"ab"}, 1);
	expect_word(sh, "\"a\"'b'c", (char *[]){"abc"}, 1);
	expect_word(sh, "'$HOME'$HOME", (char *[]){"$HOME/home/test"}, 1);
	expect_word(sh, "pre$HOME/post", (char *[]){"pre/home/test/post"}, 1);
	expect_word(sh, "$USER$NOTFOUND$HOME$", (char *[]){"u/home/test$"}, 1);
	expect_word(sh, "$$", (char *[]){"$$"}, 1);
	expect_word(sh, "$$HOME", (char *[]){"$/home/test"}, 1);
	sh->status = 42;
	expect_word(sh, "$$?", (char *[]){"$42"}, 1);
	sh->status = 0;
	expect_word(sh, "$1", (char *[]){"$1"}, 1);
	expect_word(sh, "${HOME}", (char *[]){"${HOME}"}, 1);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static t_redir	*parse_test_redir(t_shell *sh, char *line)
{
	t_lexer	lx;
	t_parser	p;
	t_token	*tokens;
	t_cmd	*cmd;

	lex_init(&lx, line, &sh->arena);
	tokens = lex_line(&lx);
	CHECK(lx.status == LEX_EOF);
	parse_init(&p, sh, tokens);
	cmd = parse_tokens(&p);
	CHECK(p.status == PARSE_OK);
	if (!cmd || !cmd->redirs)
	{
		CHECK(false);
		return (NULL);
	}
	return (cmd->redirs);
}

static void	expect_filename(t_shell *sh, char *word, char *expected)
{
	char	*got;

	got = expand_filename(sh, word);
	if (expected)
	{
		CHECK(got != NULL);
		if (got)
			CHECK(strcmp(got, expected) == 0);
	}
	else
		CHECK(got == NULL);
	larena_reset(&sh->arena);
}

static void	expect_parsed_filename(t_shell *sh, char *line, char *raw,
		char *expected)
{
	t_redir	*r;

	r = parse_test_redir(sh, line);
	if (!r)
		return ;
	CHECK(strcmp(r->word, raw) == 0);
	expect_filename(sh, r->word, expected);
}

static void	test_expand_filename(void)
{
	t_shell	*sh;

	sh = test_shell();
	ft_set_env_kv(sh, "FILE", "out.txt");
	ft_set_env_kv(sh, "X", "a b");
	ft_set_env_kv(sh, "EMPTY", "");
	expect_filename(sh, "$FILE", "out.txt");
	expect_filename(sh, "\"$FILE\"", "out.txt");
	expect_filename(sh, "out.txt", "out.txt");
	expect_filename(sh, "\"out.txt\"", "out.txt");
	expect_filename(sh, "'$FILE'", "$FILE");
	expect_filename(sh, "\"$X\"", "a b");
	expect_filename(sh, "$X", NULL);
	expect_filename(sh, "$UNDEFINED_XYZ", NULL);
	expect_filename(sh, "$EMPTY", NULL);
	expect_filename(sh, "\"$UNDEFINED_XYZ\"", "");
	expect_filename(sh, "\"\"", "");
	expect_filename(sh, "''", "");
	expect_filename(sh, "", NULL);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_expand_filename_arena_copy(void)
{
	t_shell	*sh;
	char	*got;

	sh = test_shell();
	ft_set_env_kv(sh, "FILE", "out.txt");
	got = expand_filename(sh, "$FILE");
	CHECK(got != NULL);
	CHECK(got != ft_get_env(sh->env, "FILE"));
	if (got)
		CHECK(strcmp(got, "out.txt") == 0);
	larena_reset(&sh->arena);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_parsed_filenames(void)
{
	t_shell	*sh;

	sh = test_shell();
	ft_set_env_kv(sh, "FILE", "out.txt");
	ft_set_env_kv(sh, "X", "a b");
	expect_parsed_filename(sh, "cat <\"$FILE\"", "\"$FILE\"", "out.txt");
	expect_parsed_filename(sh, "cat >'$FILE'", "'$FILE'", "$FILE");
	expect_parsed_filename(sh, "cat >>\"$X\"", "\"$X\"", "a b");
	expect_parsed_filename(sh, "cat >$X", "$X", NULL);
	expect_parsed_filename(sh, "cat >$UNDEFINED_XYZ", "$UNDEFINED_XYZ",
		NULL);
	expect_parsed_filename(sh, "cat >\"$UNDEFINED_XYZ\"",
		"\"$UNDEFINED_XYZ\"", "");
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_heredoc_delimiter_preservation(void)
{
	t_shell	*sh;
	t_redir	*r;

	sh = test_shell();
	r = parse_test_redir(sh, "cat <<\"$EOF\"");
	CHECK(r && strcmp(r->word, "$EOF") == 0);
	CHECK(r && !r->expand_here_body);
	larena_reset(&sh->arena);
	r = parse_test_redir(sh, "cat <<EOF");
	CHECK(r && strcmp(r->word, "EOF") == 0);
	CHECK(r && r->expand_here_body);
	larena_reset(&sh->arena);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_value_text_and_arena(void)
{
	t_shell	*sh;
	size_t	got;
	char	**fields;

	sh = test_shell();
	ft_set_env_kv(sh, "X", "echo x | grep x");
	expect_word(sh, "$X", (char *[]){"echo", "x", "|", "grep", "x"}, 5);
	expect_word(sh, "\"$X\"", (char *[]){"echo x | grep x"}, 1);
	ft_set_env_kv(sh, "Y", "$HOME|x");
	expect_word(sh, "$Y", (char *[]){"$HOME|x"}, 1);
	ft_set_env_kv(sh, "EMPTY", "");
	expect_word(sh, "$EMPTY", NULL, 0);
	expect_word(sh, "\"$EMPTY\"", (char *[]){""}, 1);
	expect_word(sh, "", NULL, 0);
	fields = expand_word(sh, "$HOME", &got);
	CHECK(got == 1);
	CHECK(fields[0] != ft_get_env(sh->env, "HOME"));
	ft_set_env_kv(sh, "HOME", "/changed");
	CHECK(strcmp(fields[0], "/home/test") == 0);
	larena_reset(&sh->arena);
	expect_word(sh, "$HOME", (char *[]){"/changed"}, 1);
	free_env(sh->env);
	larena_free(&sh->arena);
}

static void	test_newline_splitting(void)
{
	t_shell	*sh;

	sh = test_shell();
	ft_set_env_kv(sh, "X", "a\nb");
	expect_word(sh, "$X", (char *[]){"a", "b"}, 2);
	expect_word(sh, "\"$X\"", (char *[]){"a\nb"}, 1);
	expect_word(sh, "a$X", (char *[]){"aa", "b"}, 2);
	ft_set_env_kv(sh, "X", "a\n\nb");
	expect_word(sh, "$X", (char *[]){"a", "b"}, 2);
	ft_set_env_kv(sh, "X", "\nb");
	expect_word(sh, "a$X", (char *[]){"a", "b"}, 2);
	ft_set_env_kv(sh, "X", "\n");
	expect_word(sh, "$X", NULL, 0);
	ft_set_env_kv(sh, "X", "a\tb\nc d");
	expect_word(sh, "$X", (char *[]){"a", "b", "c", "d"}, 4);
	free_env(sh->env);
	larena_free(&sh->arena);
}

int	main(void)
{
	test_var_and_status();
	test_here_line_enabled();
	test_here_line_edge_cases();
	test_here_line_disabled_and_arena();
	test_quotes_and_splitting();
	test_empty_quotes_and_adjacency();
	test_expand_filename();
	test_expand_filename_arena_copy();
	test_parsed_filenames();
	test_heredoc_delimiter_preservation();
	test_value_text_and_arena();
	test_newline_splitting();
	printf("expand_test: %d checks, %d failures\n", g_checks, g_failures);
	return (g_failures != 0);
}
