NAME		= libaz.a

SDIR		= srcs
ODIR		= objs
IDIR		= incs
LDIR		= libs

CC			= cc
AR			= ar rcs
RM			= rm -rf
MKDIR		= mkdir -p
CFLAGS		= -Wall -Wextra -Werror
CFLAGS		+= -I$(IDIR) -I../libft/

.DEFAULT_GOAL := all

objects.mk: configure
	./configure

incs/node_types.def: $(wildcard incs/node_types/*.h)
	@for f in incs/node_types/*.h; do \
		name=$$(basename $$f .h); \
		upper=$$(echo $$name | tr a-z A-Z); \
		echo "X($$upper, $$name)"; \
	done > $@

incs/node_types_include.def: $(wildcard incs/node_types/*.h)
	@for f in incs/node_types/*.h; do \
		name=$$(basename $$f .h); \
		echo "#include \"node_types/$$name.h\""; \
	done > $@

include objects.mk

all: $(NAME)

$(NAME): $(ODIR) $(OBJS)
	$(AR) $(NAME) $(OBJS)

$(ODIR):
	$(MKDIR) $(ODIR)

clean:
	$(RM) $(ODIR)

fclean: clean
	$(RM) $(NAME) incs/node_types.def incs/node_types_include.def

re: fclean all

.PHONY: all clean fclean re
