
  
SRC_DIR	= src

BON_DIR	= bonus

OBJ_DIR = objs

OBJ_B	= objs_bonus

NAME	= philo

BONUS	= philo_bonus

SRCS	= $(addprefix $(SRC_DIR)/, philo.c \
				tools.c exit.c check.c \
				eating.c sleeping.c thinking.c \
				loop.c init.c taking.c \
				alone.c)

BONS	= $(addprefix $(BON_DIR)/, )

OBJS	= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

OBJS_B  = $(BONS:$(BON_DIR)/%.c=$(OBJ_B)/%.o)

INC		= $(addprefix $(INC_DIR)/, philo.h)

OBJECT	= ${SRCS:.c=.o}

OBJECTB	= ${BONS:.c=.o}

CC		= clang

FLAG	= -Wall -Wextra -Werror
#-fsanitize=pthread

INCLUDE	= -I include/

HEAD	= include/$(NAME).h

HEAD_B = include/$(BONUS).h

RL		= ranlib

AR		= ar rc

RM		= rm -rf

NO_COLOR=\033[0m

GREEN=\033[0;32m

RED=\033[0;31m

YELLOW=\033[0;33m

all: $(NAME)

bonus: $(BONUS)

$(OBJ_DIR)/%.o : $(SRC_DIR)/%.c
	@ mkdir -p $(OBJ_DIR)
	@ $(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

$(NAME):	$(OBJS) $(HEAD)
	@ echo "$(YELLOW)\n        *** Make $(NAME) ***\n$(NO_COLOR)"
	@ $(CC) $(FLAG) $(OBJS) $(INCLUDE) -pthread -o $(NAME)
	@ echo "$(GREEN)\n        --- $(NAME) created ---\n$(NO_COLOR)"

$(OBJ_B)/%.o : $(BON_DIR)/%.c
	@ mkdir -p $(OBJ_B)
	@ $(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

$(BONUS):	$(OBJS_B) $(HEAD_B)
	@ echo "$(YELLOW)\n        *** Make $(BONUS) ***\n$(NO_COLOR)"
	@ $(CC) $(FLAG) $(OBJS_B) $(INCLUDE) -o $(BONUS)
	@ echo "$(GREEN)\n        --- $(BONUS) created ---\n$(NO_COLOR)"

clean:
	@ $(RM) $(OBJ_DIR)
	@ $(RM) $(OBJ_B)
	@ echo "$(RED)\n        *** Clean $(OBJ_DIR)/*.o ***\n$(NO_COLOR)"
	@ echo "$(RED)\n        *** Clean $(OBJ_B)/*.o ***\n$(NO_COLOR)"

fclean: clean
	@ $(RM) $(NAME)
	@ $(RM) $(BONUS)
	@ echo "$(RED)\n        *** Remove $(NAME) ***\n$(NO_COLOR)"
	@ echo "$(RED)\n        *** Remove $(BONUS) ***\n$(NO_COLOR)"

re: fclean all

test: all
	@ echo "\n\n\n\n\n\n\\n\n"
	@ echo "$(YELLOW)\ntest 10 160 150 55 3\n$(NO_COLOR)"
	@ valgrind --tool=helgrind ./philo 3 50000 100 100 2
#	@ ./philo 4 150 50 75 10

un: all
	@ echo "\n\n\n\n\n\n\\n\n"
	@ echo "$(YELLOW)\ntest invalid param\n$(NO_COLOR)"

	@ valgrind --tool=helgrind -s ./philo hg 500 50 75 2

.PHONY: all clean bonus fclean re .c.o