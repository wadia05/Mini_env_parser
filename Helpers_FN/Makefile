# ============================================================ #
#                      Helpers_FN Makefile                     #
#   Production unit  -> libhelpers.a (the ft_* helpers)        #
#   Test unit        -> one binary per test_*.c, run on `test` #
# ============================================================ #

NAME    = libhelpers.a

CC      = cc
CFLAGS  = -Wall -Wextra -Werror
AR      = ar rcs
RM      = rm -f

HDRDIR  = ../Header
HDR     = $(HDRDIR)/Helpers_FN.h
CFLAGS += -I$(HDRDIR)

# ----- Production unit: list each helper source ------------- #
SRC     = \
		ft_strdup.c \
		ft_strjoin.c \
		ft_strlen.c	\
		ft_strcmp.c	\
		ft_split.c	\
		./GET_NEXT_LINE_42/get_next_line_bonus.c \
		./GET_NEXT_LINE_42/get_next_line_utils_bonus.c \
		./Linkd_List_operartion/Linkd_list_oper.c

OBJ     = $(SRC:.c=.o)

# ----- Test unit: list each test source -> its own binary --- #
TEST_SRC = \
		Unit_Test/test_unit.c \
		Unit_Test/test_linkd_list.c

TEST_BIN = $(TEST_SRC:.c=)

# ------------------------------------------------------------ #
all: $(NAME)

# Production: archive the helper objects into a static library
$(NAME): $(OBJ)
	$(AR) $(NAME) $(OBJ)

# Generic object rule (depends on header so edits trigger rebuild)
%.o: %.c $(HDR)
	$(CC) $(CFLAGS) -c $< -o $@

# ------------------------------------------------------------ #
# Test: build each test binary against the production library,
# then run them all. Fails fast if any test returns non-zero.
test: $(NAME) $(TEST_BIN)
	@echo "===== running tests ====="
	@for t in $(TEST_BIN); do \
		echo "--- $$t ---"; \
		./$$t || exit 1; \
	done
	@echo "===== all tests passed ====="

# Link a test binary: test_foo.o + the helper library
test_%: test_%.o $(NAME)
	$(CC) $(CFLAGS) $< -L. -lhelpers -o $@

# ------------------------------------------------------------ #
clean:
	$(RM) $(OBJ) $(TEST_SRC:.c=.o)

fclean: clean
	$(RM) $(NAME) $(TEST_BIN)

re: fclean all

.PHONY: all test clean fclean re
