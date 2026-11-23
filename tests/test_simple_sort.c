
#include "test_utils.h"

/* =========================================
   TEST: SIMPLE SORT
========================================= */

static int is_ascending(t_stack *stack)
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

void test_simple_sort(void)
{
	int		values1[] = {3, 1, 2};
	int		values2[] = {5, 4, 3, 2, 1};
	int		values3[] = {1, 2, 3, 4, 5};
	int		values4[] = {-10, 0, 10};
	int		values5[] = {42};
	int		values6[] = {3, 1, 5, 2, 4};
	t_stack	*a;
	t_moves	moves;
	t_options options;

	printf("\n========== TEST: SIMPLE SORT ==========\n");

	test_init_options(&options, &moves);

	/* Test get_min_position */

	a = test_create_stack(values6, 5);

	CHECK(a && get_min_position(a) == 1,
		"Find minimum value position");

	if (a)
		free_stack(a);

	CHECK(get_min_position(NULL) == -1,
		"Handle NULL stack in get_min_position");

	/* Test sort_three */

	a = test_create_stack(values1, 3);

	if (a)
	{
		sort_three(a, &options);

		CHECK(is_ascending(a),
			"Sort three elements");

		CHECK(test_stack_integrity(a),
			"Maintain integrity after sort_three");

		free_stack(a);
	}

	/* Test reverse ordered stack */

	a = test_create_stack(values2, 5);

	if (a)
	{
		simple_sort(a, &options);

		CHECK(is_ascending(a),
			"Sort reverse ordered stack");

		CHECK(a->size == 5,
			"Preserve stack size after sorting");

		CHECK(test_stack_integrity(a),
			"Maintain integrity after sorting");

		free_stack(a);
	}

	/* Test already sorted stack */

	a = test_create_stack(values3, 5);

	if (a)
	{
		simple_sort(a, &options);

		CHECK(is_ascending(a),
			"Handle already sorted stack");

		CHECK(a->size == 5,
			"Preserve elements in sorted stack");

		free_stack(a);
	}

	/* Test negative values */

	a = test_create_stack(values4, 3);

	if (a)
	{
		simple_sort(a, &options);

		CHECK(is_ascending(a),
			"Sort negative and positive values");

		free_stack(a);
	}

	/* Test single element */

	a = test_create_stack(values5, 1);

	if (a)
	{
		simple_sort(a, &options);

		CHECK(a->size == 1 && a->top->value == 42,
			"Handle single-element stack");

		free_stack(a);
	}

	/* Test NULL */

	simple_sort(NULL, &options);

	CHECK(1, "Safely handle NULL stack");
}
