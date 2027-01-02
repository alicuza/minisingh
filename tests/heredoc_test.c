#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "shell.h"
#include "parser.h"
#include "config.h"
#include "errors.h"
#include "env.h"
#include "signals.h"
#include "types.h"

static int	g_failures;
static int	g_checks;
static int	g_saved_stdin;
static FILE	*g_script;
static t_shell	g_sh;
static char	g_env_tmpdir[1024];

#define CHECK(cond) do { \
	g_checks++; \
	if (!(cond)) { \
		g_failures++; \
		fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
	} \
} while (0)

static char	*make_body_script(int nlines);

static void	shell_setup(const char *tmpdir)
{
	char	*envp[5];

	if (tmpdir)
		snprintf(g_env_tmpdir, sizeof(g_env_tmpdir), "TMPDIR=%s", tmpdir);
	else
		snprintf(g_env_tmpdir, sizeof(g_env_tmpdir), "PATH=/usr/bin:/bin");
	envp[0] = g_env_tmpdir;
	envp[1] = "PATH=/usr/bin:/bin";
	envp[2] = "HOME=/home/test";
	envp[3] = "USER=testuser";
	envp[4] = NULL;
	g_sh.arena = larena_init(ARENA_SEG_SIZE, oom_exit, &g_sh);
	g_sh.env = env_init(envp);
	g_sh.status = 0;
	g_sh.is_interactive = false;
}

static void	shell_teardown(void)
{
	cleanup_shell(&g_sh);
}

static void	set_stdin_script(const char *script)
{
	if (g_script)
		fclose(g_script);
	g_script = tmpfile();
	fputs(script, g_script);
	fflush(g_script);
	fseek(g_script, 0, SEEK_SET);
	dup2(fileno(g_script), STDIN_FILENO);
}

static void	restore_stdin(void)
{
	dup2(g_saved_stdin, STDIN_FILENO);
	if (g_script)
	{
		fclose(g_script);
		g_script = NULL;
	}
}

static char	*read_all_fd(int fd, size_t *out_len)
{
	char	*buf;
	size_t	cap;
	size_t	len;
	ssize_t	n;

	cap = 4096;
	len = 0;
	buf = malloc(cap);
	while (true)
	{
		if (len + 1024 >= cap)
		{
			cap *= 2;
			buf = realloc(buf, cap);
		}
		n = read(fd, buf + len, 1024);
		if (n <= 0)
			break ;
		len += (size_t)n;
	}
	buf[len] = '\0';
	*out_len = len;
	return (buf);
}

static t_redir	*find_heredoc(t_cmd *cmd)
{
	t_redir	*r;

	while (cmd)
	{
		r = cmd->redirs;
		while (r)
		{
			if (r->type == R_HEREDOC)
				return (r);
			r = r->next;
		}
		cmd = cmd->next;
	}
	return (NULL);
}

static int	count_open_fds(void)
{
	DIR				*d;
	struct dirent	*e;
	int				n;

	d = opendir("/proc/self/fd");
	n = 0;
	while ((e = readdir(d)) != NULL)
	{
		if (e->d_name[0] != '.')
			n++;
	}
	closedir(d);
	return (n);
}

static void	check_fd_body(t_redir *r, const char *expected)
{
	char	*got;
	size_t	len;

	got = read_all_fd(r->fd, &len);
	CHECK(len == strlen(expected));
	CHECK(strcmp(got, expected) == 0);
	free(got);
}

static void	test_basic_body_fd(void)
{
	t_cmd	*cmd;
	t_redir	*r;
	int		fd;

	shell_setup("/tmp");
	set_stdin_script("hello\n$HOME\nworld\nEOF\n");
	cmd = parse_line("cat <<EOF", &g_sh);
	restore_stdin();
	CHECK(cmd != NULL);
	r = find_heredoc(cmd);
	CHECK(r != NULL);
	if (r)
	{
		CHECK(r->fd >= 0);
		CHECK(fcntl(r->fd, F_GETFD) >= 0);
		fd = r->fd;
		check_fd_body(r, "hello\n/home/test\nworld\n");
		here_close_fds(cmd);
		CHECK(r->fd == -1);
		CHECK(fcntl(fd, F_GETFD) == -1 && errno == EBADF);
	}
	shell_teardown();
}

static void	verify_large_body(t_cmd *cmd, char *script, int before)
{
	t_redir	*r;

	r = find_heredoc(cmd);
	CHECK(r != NULL && r->fd >= 0);
	if (r && r->fd >= 0)
	{
		check_fd_body(r, script);
		here_close_fds(cmd);
	}
	CHECK(count_open_fds() == before);
}

static void	test_large_body(void)
{
	char	*script;
	t_cmd	*cmd;
	int		before;

	script = make_body_script(7000);
	shell_setup("/tmp");
	before = count_open_fds();
	set_stdin_script(script);
	script[strlen(script) - 4] = '\0';
	CHECK(strlen(script) > 65536);
	cmd = parse_line("cat <<EOF", &g_sh);
	restore_stdin();
	verify_large_body(cmd, script, before);
	shell_teardown();
	free(script);
}

static void	test_two_stage_heredocs(void)
{
	t_cmd	*cmd;
	t_redir	*r1;
	t_redir	*r2;

	shell_setup("/tmp");
	set_stdin_script("first\nA\nsecond\nB\n");
	cmd = parse_line("cat <<A | cat <<B", &g_sh);
	restore_stdin();
	CHECK(cmd != NULL);
	CHECK(cmd != NULL && cmd->next != NULL);
	r1 = find_heredoc(cmd);
	r2 = NULL;
	if (cmd && cmd->next)
		r2 = find_heredoc(cmd->next);
	CHECK(r1 != NULL && r1->fd >= 0);
	CHECK(r2 != NULL && r2->fd >= 0);
	if (r1 && r1->fd >= 0)
		check_fd_body(r1, "first\n");
	if (r2 && r2->fd >= 0)
		check_fd_body(r2, "second\n");
	here_close_fds(cmd);
	shell_teardown();
}

static void	capture_stderr_begin(int pfd[2], int *saved_err)
{
	*saved_err = dup(STDERR_FILENO);
	pipe(pfd);
	dup2(pfd[1], STDERR_FILENO);
}

static char	*capture_stderr_end(int pfd[2], int saved_err, size_t *out_len)
{
	char	*got;

	dup2(saved_err, STDERR_FILENO);
	close(saved_err);
	close(pfd[1]);
	got = read_all_fd(pfd[0], out_len);
	close(pfd[0]);
	return (got);
}

static t_cmd	*parse_with_captured_stderr(char *cmdline, const char *script,
	char **out)
{
	int		saved_err;
	int		pfd[2];
	size_t	len;
	t_cmd	*cmd;

	capture_stderr_begin(pfd, &saved_err);
	set_stdin_script(script);
	cmd = parse_line(cmdline, &g_sh);
	restore_stdin();
	*out = capture_stderr_end(pfd, saved_err, &len);
	return (cmd);
}

static void	test_repeated_lines_no_fd_leak(void)
{
	int	before;
	int	i;

	shell_setup("/tmp");
	before = count_open_fds();
	for (i = 0; i < 10; i++)
	{
		set_stdin_script("x\nEOF\n");
		run_line(&g_sh, "cat <<EOF");
		restore_stdin();
		larena_reset(&g_sh.arena);
	}
	CHECK(count_open_fds() == before);
	shell_teardown();
}

static void	install_sigint_handler(void)
{
	struct sigaction	act;

	memset(&act, 0, sizeof(act));
	act.sa_handler = on_sigint;
	sigemptyset(&act.sa_mask);
	act.sa_flags = 0;
	sigaction(SIGINT, &act, NULL);
}

static int	sigint_child(int in_fd, int ready_wr)
{
	t_cmd	*cmd;
	int		before;
	int		ok;

	install_sigint_handler();
	shell_setup("/tmp");
	before = count_open_fds();
	dup2(in_fd, STDIN_FILENO);
	if (write(ready_wr, "R", 1) < 0)
		return (2);
	cmd = parse_line("cat <<EOF", &g_sh);
	ok = (cmd == NULL && g_sh.status == 130
			&& count_open_fds() == before);
	return (ok ? 0 : 1);
}

static int	await_sigint_child(pid_t pid, int ready_rd)
{
	char				ch;
	int					status;
	int					i;

	if (read(ready_rd, &ch, 1) != 1)
		return (-1);
	for (i = 0; i < 100; i++)
	{
		kill(pid, SIGINT);
		if (waitpid(pid, &status, WNOHANG) == pid)
		{
			if (WIFEXITED(status))
				return (WEXITSTATUS(status));
			return (-1);
		}
		usleep(20000);
	}
	kill(pid, SIGKILL);
	waitpid(pid, &status, 0);
	return (-1);
}

static void	test_sigint_blocked_read(void)
{
	int		inpipe[2];
	int		ready[2];
	pid_t	pid;
	int		code;

	CHECK(pipe(inpipe) == 0);
	CHECK(pipe(ready) == 0);
	pid = fork();
	if (pid == 0)
	{
		close(inpipe[1]);
		close(ready[0]);
		_exit(sigint_child(inpipe[0], ready[1]));
	}
	close(inpipe[0]);
	close(ready[1]);
	code = await_sigint_child(pid, ready[0]);
	close(inpipe[1]);
	close(ready[0]);
	CHECK(code == 0);
}

static void	test_eof_in_body_warns_and_materialises(void)
{
	t_cmd	*cmd;
	t_redir	*r;
	int		before;
	char	*got;

	shell_setup("/tmp");
	before = count_open_fds();
	cmd = parse_with_captured_stderr("cat <<EOF", "first\nsecond\n", &got);
	CHECK(cmd != NULL);
	CHECK(strstr(got, "here-document delimited by end-of-file") != NULL);
	free(got);
	r = find_heredoc(cmd);
	CHECK(r != NULL && r->fd >= 0);
	if (r && r->fd >= 0)
	{
		check_fd_body(r, "first\nsecond\n");
		here_close_fds(cmd);
	}
	CHECK(count_open_fds() == before);
	shell_teardown();
}

static char	*make_body_script(int nlines)
{
	char	*script;
	size_t	size;
	FILE	*ms;
	char	line[64];
	int		i;

	script = NULL;
	size = 0;
	ms = open_memstream(&script, &size);
	for (i = 0; i < nlines; i++)
	{
		snprintf(line, sizeof(line), "body-line-%05d-abcdefghij\n", i);
		fputs(line, ms);
	}
	fputs("EOF\n", ms);
	fclose(ms);
	return (script);
}

static void	expect_heredoc_body(char *cmdline, const char *script, int status,
		const char *expected)
{
	t_cmd	*cmd;
	t_redir	*r;
	char	*got;
	size_t	len;

	shell_setup("/tmp");
	g_sh.status = status;
	set_stdin_script(script);
	cmd = parse_line(cmdline, &g_sh);
	restore_stdin();
	CHECK(cmd != NULL);
	r = find_heredoc(cmd);
	CHECK(r != NULL && r->fd >= 0);
	if (r && r->fd >= 0)
	{
		got = read_all_fd(r->fd, &len);
		CHECK(len == strlen(expected));
		CHECK(strcmp(got, expected) == 0);
		free(got);
		here_close_fds(cmd);
	}
	shell_teardown();
}

static void	test_expanded_body(void)
{
	expect_heredoc_body("cat <<EOF",
		"home $HOME q '$HOME' undef [$NOPE_XYZ] blanks $HOME  x\nEOF\n", 0,
		"home /home/test q '/home/test' undef [] blanks /home/test  x\n");
}

static void	test_body_status_before_line(void)
{
	expect_heredoc_body("cat <<EOF", "was $?\nEOF\n", 42, "was 42\n");
}

static void	test_quoted_delimiters_literal_body(void)
{
	expect_heredoc_body("cat <<'EOF'", "$HOME $?\nEOF\n", 42, "$HOME $?\n");
	expect_heredoc_body("cat <<lim''", "$HOME $?\nlim\n", 42, "$HOME $?\n");
	expect_heredoc_body("cat <<\"lim\"", "$HOME $?\nlim\n", 42, "$HOME $?\n");
}

static void	test_dollar_delimiter_expands_body(void)
{
	expect_heredoc_body("cat <<$USER", "$HOME\n$USER\n", 0, "/home/test\n");
	expect_heredoc_body("cat <<\"$USER\"", "$HOME\n$USER\n", 0, "$HOME\n");
}

int	main(void)
{
	g_saved_stdin = dup(STDIN_FILENO);
	test_basic_body_fd();
	test_expanded_body();
	test_body_status_before_line();
	test_quoted_delimiters_literal_body();
	test_dollar_delimiter_expands_body();
	test_large_body();
	test_two_stage_heredocs();
	test_repeated_lines_no_fd_leak();
	test_sigint_blocked_read();
	test_eof_in_body_warns_and_materialises();
	printf("heredoc_test: %d checks, %d failures\n", g_checks, g_failures);
	return (g_failures != 0);
}
