
#include "test_utils.h"

/* =========================================
   TEST UTILITIES
========================================= */

t_stack *test_create_stack(int *values, int size)
{
	t_stack	*stack;
	t_node	*node;
	int		i;

	stack = initialize_stack();
	if (!stack)
		return (NULL);

	i = 0;
	while (i < size)
	{
		node = initialize_node(values[i], i);
		if (!node)
		{
			free_stack(stack);
			return (NULL);
		}

		node->prev = stack->bottom;
		if (stack->bottom)
			stack->bottom->next = node;
		else
			stack->top = node;

		stack->bottom = node;
		stack->size++;
		i++;
	}
	return (stack);
}

int test_stack_values(t_stack *stack, int *expected, int size)
{
	t_node	*current;
	int		i;

	if (!stack || stack->size != size)
		return (0);

	current = stack->top;
	i = 0;
	while (current && i < size)
	{
		if (current->value != expected[i])
			return (0);
		current = current->next;
		i++;
	}
	return (i == size && current == NULL);
}

int test_stack_integrity(t_stack *stack)
{
	t_node	*current;
	t_node	*previous;
	int		count;

	if (!stack)
		return (0);
	if (stack->size == 0)
		return (!stack->top && !stack->bottom);

	if (!stack->top || !stack->bottom)
		return (0);
	if (stack->top->prev || stack->bottom->next)
		return (0);

	current = stack->top;
	previous = NULL;
	count = 0;
	while (current)
	{
		if (current->prev != previous)
			return (0);
		previous = current;
		current = current->next;
		count++;
	}
	return (count == stack->size && previous == stack->bottom);
}

void test_init_options(t_options *options, t_moves *moves)
{
	*moves = (t_moves){0};
	options->bench = 1;
	options->strategy = STRATEGY_SIMPLE;
	options->moves = moves;
}
