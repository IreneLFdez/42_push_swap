
#include "test_utils.h"

/* =========================================
   TEST: COMPLEX SORT
========================================= */

static int is_ascending_complex(t_stack *stack)
{
	t_node *current;

	if (!stack)
		return (0);
	current = stack->top;
	while (current && current->next)
	{
		if (current->value > current->next->value)
			return (0);
		current = current->next;
	}
	return (1);
}

void test_complex_sort(void)
{
	int		values1[] = {5, 3, 1, 4, 2};
	int		values2[] = {9, 8, 7, 6, 5, 4, 3, 2, 1, 0};
	int		values3[] = {-100, 50, 0, -50, 100};
	int		values4[] = {42};
	t_stack	*a;
	t_moves	moves;
	t_options options;

	printf("\n========== TEST: COMPLEX SORT ==========\n");

	test_init_options(&options, &moves);

	/* Test get_num_bits */

	CHECK(get_num_bits(0) == 0,
		"Return zero bits for index zero");

	CHECK(get_num_bits(1) == 1,
		"Calculate one bit");

	CHECK(get_num_bits(2) == 2,
		"Calculate two bits");

	CHECK(get_num_bits(3) == 2,
		"Calculate bits for index three");

	CHECK(get_num_bits(7) == 3,
		"Calculate bits for index seven");

	CHECK(get_num_bits(15) == 4,
		"Calculate bits for index fifteen");

	CHECK(get_num_bits(-1) == 0,
		"Handle negative index");

	/* Test radix sort */

	a = test_create_stack(values1, 5);

	if (a)
	{
		assign_indexes(a);
		complex_sort(a, &options);

		CHECK(is_ascending_complex(a),
			"Sort five elements using complex_sort");

		CHECK(a->size == 5,
			"Preserve all elements after complex_sort");

		CHECK(test_stack_integrity(a),
			"Maintain integrity after complex_sort");

		free_stack(a);
	}

	/* Test reverse ordered array */

	a = test_create_stack(values2, 10);

	if (a)
	{
		assign_indexes(a);
		complex_sort(a, &options);

		CHECK(is_ascending_complex(a),
			"Sort ten reverse ordered elements");

		CHECK(a->size == 10,
			"Preserve ten elements after sorting");

		CHECK(test_stack_integrity(a),
			"Maintain integrity with ten elements");

		free_stack(a);
	}

	/* Test negative and positive values */

	a = test_create_stack(values3, 5);

	if (a)
	{
		assign_indexes(a);
		complex_sort(a, &options);

		CHECK(is_ascending_complex(a),
			"Sort negative, zero and positive values");

		free_stack(a);
	}

	/* Test single element */

	a = test_create_stack(values4, 1);

	if (a)
	{
		assign_indexes(a);
		complex_sort(a, &options);

		CHECK(a->size == 1 && a->top->value == 42,
			"Handle single-element stack");

		free_stack(a);
	}
}
