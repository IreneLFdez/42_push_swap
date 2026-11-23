
#include "test_utils.h"

/* =========================================
   TEST: PUSH
========================================= */

void test_push(void)
{
	int		values[] = {10, 20, 30};
	int		expected_a[] = {10, 20};
	int		expected_b[] = {30};
	t_stack	*a;
	t_stack	*b;
	t_moves	moves;
	t_options options;

	printf("\n========== TEST: push / pa / pb ==========\n");

	test_init_options(&options, &moves);

	a = test_create_stack(values, 3);
	b = initialize_stack();

	CHECK(a && b, "Create source and destination stacks");

	if (!a || !b)
		goto cleanup;

	/* Test push */

	push(b, a);

	CHECK(test_stack_values(a, expected_a, 2),
		"Remove first node from source stack");

	CHECK(test_stack_values(b, expected_b, 1),
		"Insert first node into destination stack");

	CHECK(a->size == 2 && b->size == 1,
		"Update both stack sizes");

	CHECK(test_stack_integrity(a) && test_stack_integrity(b),
		"Maintain linked-list integrity after push");

	/* Test pa */

	pa(a, b, &options);

	CHECK(a->size == 3 && b->size == 0,
		"pa transfers one node from b to a");

	CHECK(a->top->value == 30,
		"pa inserts node at top of destination");

	CHECK(moves.pa == 1,
		"Increment pa operation counter");

	CHECK(test_stack_integrity(a) && test_stack_integrity(b),
		"Maintain integrity after pa");

	/* Test pb */

	pb(a, b, &options);

	CHECK(a->size == 2 && b->size == 1,
		"pb transfers one node from a to b");

	CHECK(b->top->value == 30,
		"pb inserts correct node into b");

	CHECK(moves.pb == 1,
		"Increment pb operation counter");

	CHECK(test_stack_integrity(a) && test_stack_integrity(b),
		"Maintain integrity after pb");

	/* Test empty source */

	free_stack(b);
	b = initialize_stack();

	push(a, b);

	CHECK(b->size == 0 && b->top == NULL,
		"Handle push from an empty source stack");

	CHECK(test_stack_integrity(a) && test_stack_integrity(b),
		"Maintain integrity after empty push");

	/* Test NULL */

	push(NULL, a);
	push(a, NULL);

	CHECK(a->size == 2,
		"Safely handle NULL stack arguments");

cleanup:
	free_stack(a);
	free_stack(b);
}
