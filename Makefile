NAME		:= push_swap

CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror
G			:= -g
INCLUDES	:= -Iinclude -Ilibft

LIBFT		:= libft/libft.a

SRC_DIR		:= src
OBJ_DIR		:= obj

SRCS		:=	$(SRC_DIR)/main.c						\
				$(SRC_DIR)/parser/parser.c				\
				$(SRC_DIR)/errors/error_handler.c		\
				$(SRC_DIR)/utils/utils.c				\
				$(SRC_DIR)/utils/stack.c				\
				$(SRC_DIR)/utils/bench.c				\
				$(SRC_DIR)/utils/clean.c				\
				$(SRC_DIR)/utils/options.c				\
				$(SRC_DIR)/sorting/simple_sort.c		\
				$(SRC_DIR)/sorting/medium_sort.c		\
				$(SRC_DIR)/sorting/complex_sort.c		\
				$(SRC_DIR)/operations/push.c			\
				$(SRC_DIR)/operations/reverse_rotate.c	\
				$(SRC_DIR)/operations/rotate.c			\
				$(SRC_DIR)/operations/swap.c

OBJS		:= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all : $(NAME)

$(NAME) : $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c include/push_swap.h libft/libft.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(G) $(INCLUDES) -c $< -o $@

$(LIBFT):
	make -C libft

clean :
	rm -rf $(OBJ_DIR)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

bonus: all
	# rule for executing bonus files

.PHONY: all clean fclean re bonus


#	========================
#	Tester execution
#	========================

TEST_DIR	:= tests

TESTS		:= test_parser test_utils test_bench test_stack test_operations

parser_tester: $(TEST_DIR)/parser_tester.c $(SRC_DIR)/parser/parser.c $(SRC_DIR)/utils/utils.c $(SRC_DIR)/utils/clean.c $(SRC_DIR)/errors/error_handler.c $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@

utils_tester: $(TEST_DIR)/utils_tester.c $(SRC_DIR)/utils/utils.c $(SRC_DIR)/utils/stack.c $(SRC_DIR)/parser/parser.c $(SRC_DIR)/utils/clean.c $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@

bench_tester: $(TEST_DIR)/bench_tester.c $(SRC_DIR)/utils/bench.c $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@

stack_tester: $(TEST_DIR)/stack_tester.c $(SRC_DIR)/utils/stack.c $(SRC_DIR)/utils/utils.c $(SRC_DIR)/utils/clean.c $(SRC_DIR)/parser/parser.c $(SRC_DIR)/errors/error_handler.c $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@

test_parser: parser_tester
	./parser_tester

test_utils: utils_tester
	./utils_tester

test_bench: bench_tester
	./bench_tester

test_stack: stack_tester
	./stack_tester

OPERATION_TESTS	:= $(TEST_DIR)/test_main.c					\
					$(TEST_DIR)/test_utils.c				\
					$(TEST_DIR)/test_push.c					\
					$(TEST_DIR)/test_swap.c					\
					$(TEST_DIR)/test_rotate.c				\
					$(TEST_DIR)/test_reverse_rotate.c		\
					$(TEST_DIR)/test_simple_sort.c			\
					$(TEST_DIR)/test_medium_sort.c			\
					$(TEST_DIR)/test_complex_sort.c

OPERATION_SRCS	:= $(SRC_DIR)/operations/push.c				\
					$(SRC_DIR)/operations/swap.c			\
					$(SRC_DIR)/operations/rotate.c			\
					$(SRC_DIR)/operations/reverse_rotate.c	\
					$(SRC_DIR)/sorting/simple_sort.c		\
					$(SRC_DIR)/sorting/medium_sort.c		\
					$(SRC_DIR)/sorting/complex_sort.c		\
					$(SRC_DIR)/utils/stack.c				\
					$(SRC_DIR)/utils/utils.c				\
					$(SRC_DIR)/utils/clean.c				\
					$(SRC_DIR)/parser/parser.c				\
					$(SRC_DIR)/errors/error_handler.c

rng:
	export ps_args=$(shuf -i 0-9999 -n 500 | tr '\n' ' '); ./push_swap $ps_args | ./checker_linux $ps_args

operations_tester: $(OPERATION_TESTS) $(OPERATION_SRCS) $(LIBFT)
	$(CC) $(CFLAGS) $(INCLUDES) $(OPERATION_TESTS) $(OPERATION_SRCS) $(LIBFT) -o $@

test_operations: operations_tester
	./operations_tester

test: $(NAME) $(TESTS) test_clean

test_clean: clean
	rm -f parser_tester utils_tester bench_tester stack_tester
	rm -f operations_tester