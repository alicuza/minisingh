# ---- project ------------------------------------------------------------- #
NAME	= minishell

# ---- compiler / flags ---------------------------------------------------- #
CC				= cc
CFLAGS			= -Wall -Wextra -Werror -MMD -MP
RELEASE_FLAGS	?= -O2
DEBUG_FLAGS		?= -O0 -g3 -DDEBUG

# ---- make ---------------------------------------------------------------- #
ifeq ($(filter -j% --jobs%,$(MAKEFLAGS)),)
MAKEFLAGS		+= -j$(shell nproc 2>/dev/null || echo 1)
endif

# ---- libft --------------------------------------------------------------- #
LIBFT_DIR		= libs/libft
LIBFT			= $(LIBFT_DIR)/build/release/libft.a
LIBFT_DEBUG		= $(LIBFT_DIR)/build/debug/libft.a

CPPFLAGS		= -I inc -I $(LIBFT_DIR) -I $(LIBFT_DIR)/larena \
				-I $(LIBFT_DIR)/gnl
LDLIBS			= -lreadline

# ---- sources ------------------------------------------------------------- #
SRCS = \
		ast/ast_new.c \
		ast/ast_push.c \
		debug/print_ast.c \
		lexer/lexer.c \
		lexer/lex_word.c \
		parser/heredoc.c \
		parser/here_prep.c \
		parser/parse_command.c \
		parser/parser.c \
		parser/parse_util.c \
		shell/cleanup.c \
		shell/input.c \
		shell/loop.c \
		shell/main.c \
		signal/signal_handlers.c \
		signal/signals.c \
		utils/chars.c \
		utils/errors.c \
		utils/str_utils.c\
		utils/ft_strndup.c\
		utils/ft_strcmp.c\
		utils/ft_close_fd.c\
		utils/int_utils.c\
		env/env_free.c\
		env/env_init.c\
		env/env_access.c\
		env/build_envp.c\
		builtin/env.c\
		builtin/pwd.c\
		builtin/cd.c\
		builtin/unset.c\
		builtin/dispatch.c\
		builtin/echo.c\
		builtin/export.c\
		error/errors.c\
		expand/builder.c\
		expand/expand_word.c\
		expand/expand_here_line.c\
		expand/expand_var.c\
		expand/build_filename.c\

# ---- build directories --------------------------------------------------- #
BUILD_DIR		= build
RELEASE_DIR		= $(BUILD_DIR)/release
DEBUG_DIR		= $(BUILD_DIR)/debug
DEBUG_NAME		= $(NAME)-debug

OBJS			= $(addprefix $(RELEASE_DIR)/, $(SRCS:.c=.o))
DEBUG_OBJS		= $(addprefix $(DEBUG_DIR)/, $(SRCS:.c=.o))
DEPS			= $(OBJS:.o=.d) $(DEBUG_OBJS:.o=.d)

# ---- targets ------------------------------------------------------------- #
all: $(NAME)

$(NAME): $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) all
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) $(OBJS) $(LIBFT) $(LDLIBS) -o $@

$(LIBFT_DEBUG): FORCE
	$(MAKE) -C $(LIBFT_DIR) debug SAN=$(SAN)

$(DEBUG_DIR)/$(NAME): $(DEBUG_OBJS) $(LIBFT_DEBUG)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(DEBUG_OBJS) $(LIBFT_DEBUG) $(LDLIBS) -o $@

FORCE:

$(DEBUG_NAME): $(DEBUG_DIR)/$(NAME)
	ln -sf $(DEBUG_DIR)/$(NAME) $@

debug: $(DEBUG_NAME)

debug-asan: SAN = 1
debug-asan: CFLAGS += -fsanitize=address,undefined
debug-asan: $(DEBUG_NAME)

debug-valgrind: debug
	valgrind --leak-check=full $(VALGRIND_ARGS) ./$(DEBUG_NAME) $(ARGS)

# ---- object compilation -------------------------------------------------- #
$(RELEASE_DIR)/%.o: srcs/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) $(CPPFLAGS) -c $< -o $@

$(DEBUG_DIR)/%.o: srcs/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(CPPFLAGS) -c $< -o $@

# ---- utility targets ----------------------------------------------------- #
clean:
	$(RM) -rf $(OBJS) $(DEBUG_OBJS) $(DEPS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) -rf $(BUILD_DIR) $(NAME) $(DEBUG_NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean
	$(MAKE) all

# ---- tests --------------------------------------------------------------- #
test:
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(LIBFT_DIR) asan
	$(CC) -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
		-I $(LIBFT_DIR)/larena -I $(LIBFT_DIR) \
		tests/larena_test.c $(LIBFT_DEBUG) -o tests/larena_test
	./tests/larena_test
	bash tests/check_tracked.sh

# ---- phony targets ------------------------------------------------------- #
.PHONY: all debug debug-asan debug-valgrind clean fclean re test FORCE

# ---- dependencies -------------------------------------------------------- #
-include $(DEPS)
