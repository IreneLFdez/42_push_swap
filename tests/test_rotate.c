
#include "test_utils.h"

/* =========================================
   TEST: ROTATE
========================================= */

void test_rotate(void)
{
	int		values[] = {10, 20, 30};
	int		expected[] = {20, 30, 10};
	int		original[] = {10, 20, 30};
	t_stack	*a;
	t_stack	*b;
	t_moves	moves;
	t_options options;

	printf("\n========== TEST: rotate / ra / rb / rr ==========\n");

	test_init_options(&options, &moves);

	a = test_create_stack(values, 3);
	CHECK(a != NULL, "Create stack for rotate tests");

	if (!a)
		return ;

	/* Test rotate */

	rotate(a);

	CHECK(test_stack_values(a, expected, 3),
		"Move first node to bottom");

	CHECK(a->top->value == 20 && a->bottom->value == 10,
		"Update top and bottom pointers");

	CHECK(test_stack_integrity(a),
		"Maintain integrity after rotate");

	/* Test ra */

	ra(a, &options, 0);

	CHECK(test_stack_values(a, original, 3),
		"ra rotates stack a");

	CHECK(moves.ra == 1,
		"Increment ra counter");

	/* Test rb */

	b = test_create_stack(values, 3);

	if (b)
	{
		rb(b, &options, 0);

		CHECK(test_stack_values(b, expected, 3),
			"rb rotates stack b");

		CHECK(moves.rb == 1,
			"Increment rb counter");

		free_stack(b);
	}

	/* Test rr */

	b = test_create_stack(values, 3);

	if (b)
	{
		rr(a, b, &options);

		CHECK(test_stack_values(a, expected, 3),
			"rr rotates stack a");

		CHECK(test_stack_values(b, expected, 3),
			"rr rotates stack b");

		CHECK(moves.rr == 1,
			"Increment rr counter");

		CHECK(moves.ra == 2 && moves.rb == 1,
			"Do not increment individual counters during rr");

		CHECK(test_stack_integrity(a) && test_stack_integrity(b),
			"Maintain integrity after rr");

		free_stack(b);
	}

	/* Test single-node stack */

	b = test_create_stack(values, 1);

	if (b)
	{
		rotate(b);

		CHECK(b->size == 1 && b->top == b->bottom,
			"Do not rotate a single-node stack");

		free_stack(b);
	}

	/* Test empty stack */

	b = initialize_stack();

	if (b)
	{
		rotate(b);

		CHECK(b->size == 0,
			"Safely handle rotate on empty stack");

		free_stack(b);
	}

	rotate(NULL);

	free_stack(a);
}
