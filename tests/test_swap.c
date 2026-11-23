
#include "test_utils.h"

/* =========================================
   TEST: SWAP
========================================= */

void test_swap(void)
{
	int		values[] = {10, 20, 30};
	int		expected[] = {20, 10, 30};
	int		single[] = {42};
	t_stack	*a;
	t_stack	*b;
	t_moves	moves;
	t_options options;

	printf("\n========== TEST: swap / sa / sb / ss ==========\n");

	test_init_options(&options, &moves);

	a = test_create_stack(values, 3);
	CHECK(a != NULL, "Create stack for swap tests");

	if (!a)
		return ;

	/* Test swap */

	swap(a);

	CHECK(test_stack_values(a, expected, 3),
		"Swap first two nodes");

	CHECK(test_stack_integrity(a),
		"Maintain integrity after swap");

	/* Test sa */

	sa(a, &options, 0);

	CHECK(test_stack_values(a, values, 3),
		"sa swaps first two nodes of stack a");

	CHECK(moves.sa == 1,
		"Increment sa counter");

	/* Test sb */

	b = test_create_stack(values, 3);

	if (b)
	{
		sb(b, &options, 0);

		CHECK(test_stack_values(b, expected, 3),
			"sb swaps first two nodes of stack b");

		CHECK(moves.sb == 1,
			"Increment sb counter");

		free_stack(b);
	}

	/* Test ss */

	ss(a, a, &options);

	CHECK(test_stack_values(a, values, 3),
		"ss executes both swap operations");

	CHECK(moves.ss == 1,
		"Increment ss counter");

	CHECK(moves.sa == 1 && moves.sb == 1,
		"Do not increment individual counters during ss");

	CHECK(test_stack_integrity(a),
		"Maintain integrity after ss");

	/* Test single-node stack */

	b = test_create_stack(single, 1);

	if (b)
	{
		swap(b);

		CHECK(b->top->value == 42 && b->size == 1,
			"Do not modify a single-node stack");

		free_stack(b);
	}

	/* Test empty stack */

	b = initialize_stack();

	if (b)
	{
		swap(b);

		CHECK(b->size == 0,
			"Safely handle swap on empty stack");

		free_stack(b);
	}

	swap(NULL);

	free_stack(a);
}
