
#include "test_utils.h"

/* =========================================
   TEST: REVERSE ROTATE
========================================= */

void test_reverse_rotate(void)
{
	int		values[] = {10, 20, 30};
	int		expected[] = {30, 10, 20};
	t_stack	*a;
	t_stack	*b;
	t_moves	moves;
	t_options options;

	printf("\n========== TEST: reverse_rotate ==========\n");

	test_init_options(&options, &moves);

	a = test_create_stack(values, 3);

	CHECK(a != NULL, "Create stack for reverse rotate tests");

	if (!a)
		return ;

	/* Test reverse_rotate */

	reverse_rotate(a);

	CHECK(test_stack_values(a, expected, 3),
		"Move last node to top");

	CHECK(a->top->value == 30 && a->bottom->value == 20,
		"Update top and bottom pointers");

	CHECK(test_stack_integrity(a),
		"Maintain integrity after reverse rotate");

	/* Test rra */

	rra(a, &options, 0);

	CHECK(test_stack_values(a, values, 3),
		"rra reverse rotates stack a");

	CHECK(moves.rra == 1,
		"Increment rra counter");

	/* Test rrb */

	b = test_create_stack(values, 3);

	if (b)
	{
		rrb(b, &options, 0);

		CHECK(test_stack_values(b, expected, 3),
			"rrb reverse rotates stack b");

		CHECK(moves.rrb == 1,
			"Increment rrb counter");

		free_stack(b);
	}

	/* Test rrr */

	b = test_create_stack(values, 3);

	if (b)
	{
		rrr(a, b, &options);

		CHECK(test_stack_values(a, expected, 3),
			"rrr reverse rotates stack a");

		CHECK(test_stack_values(b, expected, 3),
			"rrr reverse rotates stack b");

		CHECK(moves.rrr == 1,
			"Increment rrr counter");

		CHECK(test_stack_integrity(a) && test_stack_integrity(b),
			"Maintain integrity after rrr");

		free_stack(b);
	}

	/* Test single-node stack */

	b = test_create_stack(values, 1);

	if (b)
	{
		reverse_rotate(b);

		CHECK(b->size == 1 && b->top == b->bottom,
			"Do not reverse rotate single-node stack");

		free_stack(b);
	}

	/* Test empty stack */

	b = initialize_stack();

	if (b)
	{
		reverse_rotate(b);

		CHECK(b->size == 0,
			"Safely handle reverse rotate on empty stack");

		free_stack(b);
	}

	reverse_rotate(NULL);

	free_stack(a);
}
