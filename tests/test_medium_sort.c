
#include "test_utils.h"

/* =========================================
   TEST: MEDIUM SORT
========================================= */

static int is_ascending_medium(t_stack *stack)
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

void test_medium_sort(void)
{
	int		values1[] = {50, 10, 40, 20, 30};
	//int		values2[] = {5, 1, 4, 2, 3};
	int		values3[] = {3, 2, 1};
	//int		expected[] = {50, 10, 40, 20, 30};
	t_stack	*a;
	t_stack	*b;
	t_node	*current;
	t_moves	moves;
	t_options options;
	int		valid;

	printf("\n========== TEST: MEDIUM SORT ==========\n");

	test_init_options(&options, &moves);

	/* Test assign_indexes */

	a = test_create_stack(values1, 5);

	CHECK(a != NULL, "Create stack for index assignment");

	if (a)
	{
		assign_indexes(a);

		current = a->top;
		valid = 1;

		/* Expected indexes: 4, 0, 3, 1, 2 */

		if (current->index != 4)
			valid = 0;
		current = current->next;

		if (current->index != 0)
			valid = 0;
		current = current->next;

		if (current->index != 3)
			valid = 0;
		current = current->next;

		if (current->index != 1)
			valid = 0;
		current = current->next;

		if (current->index != 2)
			valid = 0;

		CHECK(valid, "Assign correct sorted indexes");

		CHECK(test_stack_integrity(a),
			"Maintain integrity after index assignment");

		free_stack(a);
	}

	/* Test get_max_position */

	a = test_create_stack(values1, 5);

	if (a)
	{
		assign_indexes(a);

		CHECK(get_max_position(a) == 0,
			"Find position of largest index");

		free_stack(a);
	}

	/* Test push_chunks_to_b */

	a = test_create_stack(values1, 5);
	b = initialize_stack();

	if (a && b)
	{
		assign_indexes(a);
		push_chunks_to_b(a, b, 2, &options);

		CHECK(a->size == 0,
			"Move all nodes from a to b using chunks");

		CHECK(b->size == 5,
			"Preserve all nodes in destination stack");

		CHECK(test_stack_integrity(a) && test_stack_integrity(b),
			"Maintain integrity after chunk pushing");

		free_stack(a);
		free_stack(b);
	}
	else
	{
		free_stack(a);
		free_stack(b);
		CHECK(0, "Allocate stacks for chunk test");
	}

	/* Test push_back_to_a */

	a = initialize_stack();
	b = test_create_stack(values1, 5);

	if (a && b)
	{
		assign_indexes(b);
		push_back_to_a(a, b, &options);

		CHECK(b->size == 0,
			"Empty stack b after pushing nodes back");

		CHECK(a->size == 5,
			"Restore all nodes to stack a");

		CHECK(is_ascending_medium(a),
			"Push nodes back in ascending order");

		CHECK(test_stack_integrity(a) && test_stack_integrity(b),
			"Maintain integrity after push_back_to_a");

		free_stack(a);
		free_stack(b);
	}
	else
	{
		free_stack(a);
		free_stack(b);
		CHECK(0, "Allocate stacks for push-back test");
	}

	/* Test complete medium_sort */

	a = test_create_stack(values1, 5);

	if (a)
	{
		medium_sort(a, &options);

		CHECK(is_ascending_medium(a),
			"Sort five elements using medium_sort");

		CHECK(a->size == 5,
			"Preserve all elements after medium_sort");

		CHECK(test_stack_integrity(a),
			"Maintain integrity after medium_sort");

		free_stack(a);
	}

	a = test_create_stack(values3, 3);

	if (a)
	{
		medium_sort(a, &options);

		CHECK(is_ascending_medium(a),
			"Handle small stack using medium_sort");

		free_stack(a);
	}
}
