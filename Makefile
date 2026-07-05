# ============================================================ #
#                      Env_Parse Makefile                      #
#   Builds the env_parse binary from main.c + Logic/*.c        #
#   and links against the ft_* helpers (Helpers_FN/libhelpers) #
# ============================================================ #

NAME    = env_parse

CC      = cc
CFLAGS  = -Wall -Wextra -Werror
RM      = rm -f

# ----- Headers --------------------------------------------- #
HDRDIR  = ./Header
HDR     = $(HDRDIR)/Env_parse.h $(HDRDIR)/Helpers_FN.h
CFLAGS += -I$(HDRDIR)

# ----- Helpers sub-library --------------------------------- #
HELPDIR = ./Helpers_FN
HELPLIB = $(HELPDIR)/libhelpers.a

# ----- Project sources ------------------------------------- #
SRC     = \
		main.c \
		Logic/Loud_File.c \
		Logic/Env_parse.c \
		Logic/IgnoreLine.c

OBJ     = $(SRC:.c=.o)

# ------------------------------------------------------------ #
all: $(NAME)

# Link the program objects against the helper library
$(NAME): $(OBJ) $(HELPLIB)
	$(CC) $(CFLAGS) $(OBJ) -L$(HELPDIR) -lhelpers -o $(NAME)

# Build the helper library via its own Makefile
$(HELPLIB):
	$(MAKE) -C $(HELPDIR)

# Generic object rule (depends on headers so edits trigger rebuild)
%.o: %.c $(HDR)
	$(CC) $(CFLAGS) -c $< -o $@

# ------------------------------------------------------------ #
# Run the helper unit tests
test:
	$(MAKE) -C $(HELPDIR) test

# ------------------------------------------------------------ #
clean:
	$(RM) $(OBJ)
	$(MAKE) -C $(HELPDIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(HELPDIR) fclean

re: fclean all

.PHONY: all test clean fclean re
