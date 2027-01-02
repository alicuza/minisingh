# ---- tests --------------------------------------------------------------- #
# Included by the root Makefile; not a standalone entrypoint.
# `make test` runs the suites sequentially: larena and integration
# rebuild the libft debug artifact in ASan and plain variants via
# fclean, so parallel prerequisites would race on the same file.

TEST_BUILD_DIR	= build/tests
TEST_SANFLAGS	= -fsanitize=address,undefined
TEST_APP_SRCS	= $(filter-out srcs/shell/main.c,$(addprefix srcs/,$(SRCS)))

larena-test:
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(LIBFT_DIR) asan
	@mkdir -p $(TEST_BUILD_DIR)
	$(CC) -std=c11 -Wall -Wextra -Werror $(TEST_SANFLAGS) \
		-I $(LIBFT_DIR)/larena -I $(LIBFT_DIR) \
		tests/larena_test.c $(LIBFT_DEBUG) -o $(TEST_BUILD_DIR)/larena_test
	./$(TEST_BUILD_DIR)/larena_test

expand-test: $(LIBFT_DEBUG)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CC) -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror \
		$(TEST_SANFLAGS) \
		$(CPPFLAGS) tests/expand_test.c \
		$(TEST_APP_SRCS) \
		$(LIBFT_DEBUG) $(LDLIBS) -o $(TEST_BUILD_DIR)/expand_test
	timeout 30 ./$(TEST_BUILD_DIR)/expand_test

heredoc-test: $(LIBFT)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) tests/heredoc_test.c \
		$(TEST_APP_SRCS) \
		$(LIBFT) $(LDLIBS) -o $(TEST_BUILD_DIR)/heredoc_test
	timeout 30 ./$(TEST_BUILD_DIR)/heredoc_test

integration-test:
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) debug
	bash tests/minisingh_integration.sh ./$(DEBUG_NAME)

check-tracked:
	bash tests/check_tracked.sh

norm:
	@command -v norminette >/dev/null || { echo "norminette not found"; exit 1; }
	@files=$$( { git diff --name-only HEAD -- srcs inc; git ls-files --others --exclude-standard -- srcs inc; } | grep -E '\.(c|h)$$' | sort -u); \
	if [ -z "$$files" ]; then echo "make norm: no changed submitted files vs HEAD"; \
	else echo "make norm: checking: $$files"; \
	! norminette $$files 2>&1 | grep -vE "INVALID_HEADER|Setting locale|: Error!$$" | grep -q .; fi

check-allowed-functions: $(NAME)
	bash tests/check_allowed_functions.sh ./$(NAME)

test:
	$(MAKE) norm
	$(MAKE) check-allowed-functions
	$(MAKE) larena-test
	$(MAKE) expand-test
	$(MAKE) heredoc-test
	$(MAKE) integration-test
	$(MAKE) check-tracked

.PHONY: test larena-test expand-test heredoc-test integration-test check-tracked check-allowed-functions norm
