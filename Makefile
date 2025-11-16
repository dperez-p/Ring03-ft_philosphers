# Name
NAME	=		philo

# Compiler and Cflags
CC		=		cc
CFLAGS	=		-Wall -Werror -Wextra -g -pthread
RM		=		rm -f

# Directories
SRC_DIR	=		src/
OBJ_DIR	=		obj/

# SRC files
SRC		=		data_init.c\
				handle_mutex_threads.c\
				main.c\
				parse_input.c\
				philo_status.c\
				print_status.c\
				protect_utils.c\
				simulation.c\
				utils.c

SRCS	=		$(addprefix $(SRC_DIR), $(SRC))

# Obj_files
OBJ		=		$(addprefix $(OBJ_DIR), $(SRC:.c=.o))

# Build rules

all:	$(NAME)

$(NAME):		$(OBJ)
				@$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

# Compile object files from source files
$(OBJ_DIR)%.o:	$(SRC_DIR)%.c
				@mkdir -p $(@D)
				@$(CC) $(CFLAGS) -c $< -o $@

clean:
				@$(RM) -r $(OBJ_DIR)

fclean:			clean
				@$(RM) $(NAME)

re:				fclean all

.PHONY:			all clean fclean re