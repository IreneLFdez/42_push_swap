#ifndef TEST_UTILS_H
# define TEST_UTILS_H

# include "../include/push_swap.h"

extern int g_failures;
extern int g_tests;

# define CHECK(condition, description) do { \
	g_tests++; \
	if (condition) \
		printf("[PASS] %s\n", description); \
	else \
	{ \
		printf("[FAIL] %s (line %d)\n", description, __LINE__); \
		g_failures++; \
	} \
} while (0)

t_stack	*test_create_stack(int *values, int size);
int		test_stack_values(t_stack *stack, int *expected, int size);
int		test_stack_integrity(t_stack *stack);
void	test_init_options(t_options *options, t_moves *moves);

void	test_push(void);
void	test_swap(void);
void	test_rotate(void);
void	test_reverse_rotate(void);
void	test_simple_sort(void);
void	test_medium_sort(void);
void	test_complex_sort(void);

#endif
