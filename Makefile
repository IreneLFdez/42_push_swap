NAME		:= push_swap
NAME_BONUS	:= checker

CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror
G			:= -g
INCLUDES	:= -Iinclude -Ilibft -Ilibft/get_next_line

LIBFT		:= libft/libft.a

SRC_DIR		:= src
OBJ_DIR		:= obj
BONUS_DIR	:= bonus

SHARED_SRCS :=	$(SRC_DIR)/parser/parser.c				\
				$(SRC_DIR)/errors/error_handler.c		\
				$(SRC_DIR)/utils/utils.c				\
				$(SRC_DIR)/utils/stack.c				\
				$(SRC_DIR)/utils/clean.c				\
				$(SRC_DIR)/utils/options.c				\
				$(SRC_DIR)/operations/push.c			\
				$(SRC_DIR)/operations/reverse_rotate.c	\
				$(SRC_DIR)/operations/rotate.c			\
				$(SRC_DIR)/operations/swap.c

SRCS 		:=	$(SRC_DIR)/main.c							\
				$(SRC_DIR)/utils/bench.c					\
				$(SRC_DIR)/sorting/efficient_sort.c			\
				$(SRC_DIR)/sorting/simple_sort.c			\
				$(SRC_DIR)/sorting/medium_sort.c			\
				$(SRC_DIR)/sorting/complex_sort.c			\
				$(SHARED_SRCS)

SRCS_BONUS	:= 	$(BONUS_DIR)/checker.c			\
				$(BONUS_DIR)/checker_utils.c

OBJS 		:= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
OBJS_SHARED	:= $(SHARED_SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
OBJS_BONUS	:= $(SRCS_BONUS:$(BONUS_DIR)/%.c=$(OBJ_DIR)/$(BONUS_DIR)/%.o)

all : $(NAME)

$(NAME) : $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(G) $(INCLUDES) -c $< -o $@

$(LIBFT):
	make -C libft

bonus : $(NAME_BONUS)

$(NAME_BONUS) : $(OBJS_BONUS) $(OBJS_SHARED) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS_BONUS) $(OBJS_SHARED) $(LIBFT) -o $(NAME_BONUS)

$(OBJ_DIR)/$(BONUS_DIR)/%.o: $(BONUS_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(G) $(INCLUDES) -c $< -o $@

clean :
	rm -rf $(OBJ_DIR)
	make -C libft clean

fclean: clean
	rm -f $(NAME) $(NAME_BONUS)
	make -C libft fclean

re: fclean all

.PHONY: all bonus clean fclean re
