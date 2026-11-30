/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 13:13:15 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/30 13:40:24 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Assigns an index to each node based on its sorted value.
/// @param a Stack to assign indexes.
void	assign_indexes(t_stack *a)
{
	t_node	*current;
	t_node	*compare;
	int		index;

	if (!a || !a->top)
		return ;
	current = a->top;
	while (current)
	{
		index = 0;
		compare = a->top;
		while (compare)
		{
			if (current->value > compare->value)
				index++;
			compare = compare->next;
		}
		current->index = index;
		current = current->next;
	}
}

/// @brief Pushes a given chunk of nodes from stack a to stack b.
/// @param a Stack a (origin).
/// @param b Stack b (destination).
/// @param chunk_size Size of chunk.
/// @param options Reference to selected flags and move count.
void	push_chunks_to_b(t_stack *a, t_stack *b, int chunk_size,
	t_options *options)
{
	int	i;

	i = 0;
	while (a && a->top && a->size > 0)
	{
		if (a->top->index <= i)
		{
			pb(a, b, options);
			i++;
		}
		else if (a->top->index <= i + chunk_size)
		{
			pb(a, b, options);
			i++;
			if (a->size > 0 && a->top->index > i + chunk_size)
				rr(a, b, options);
			else
				rb(b, options, 0);
		}
		else if (a->bottom && a->bottom->index <= i + chunk_size)
			rra(a, options, 0);
		else
			ra(a, options, 0);
	}
}

/// @brief Finds largest integer value's position in a given stack.
/// @param stack Stack to search.
/// @return Index of largest node.
int	get_max_position(t_stack *stack)
{
	int		max_val;
	int		max_pos;
	int		i;
	t_node	*temp;

	if (!stack || !stack->top)
		return (0);
	max_val = stack->top->index;
	max_pos = 0;
	i = 0;
	temp = stack->top;
	while (temp)
	{
		if (temp->index > max_val)
		{
			max_val = temp->index;
			max_pos = i;
		}
		temp = temp->next;
		i++;
	}
	return (max_pos);
}

/// @brief Pushes nodes from stack a to b sorted descendingly.
/// @param a Stack a (destination).
/// @param b Stack b (origin).
/// @param options Reference to selected flags and move count.
void	push_back_to_a(t_stack *a, t_stack *b, t_options *options)
{
	int	max_pos;

	while (b && b->size > 0)
	{
		max_pos = get_max_position(b);
		if (max_pos <= b->size / 2)
		{
			while (max_pos-- > 0)
				rb(b, options, 0);
		}
		else
		{
			max_pos = b->size - max_pos;
			while (max_pos-- > 0)
				rrb(b, options, 0);
		}
		pa(a, b, options);
	}
}

/// @brief Sorts stack with complexity O(n√n).
/// @param a Stack to sort.
/// @param options Reference to selected flags and move count.
void	medium_sort(t_stack *a, t_options *options)
{
	t_stack	*b;
	int		chunk_size;

	if (!a || a->size <= 1 || is_sorted(a))
		return ;
	b = initialize_stack();
	if (!b)
		return ;
	assign_indexes(a);
	chunk_size = 1;
	while ((chunk_size + 1) <= a->size / (chunk_size + 1))
		chunk_size++;
	if (a->size <= 100)
		chunk_size = (chunk_size * 3) / 2;
	else
		chunk_size = (chunk_size * 4) / 3;
	if (chunk_size < 1)
		chunk_size = 1;
	push_chunks_to_b(a, b, chunk_size, options);
	push_back_to_a(a, b, options);
	free_stack(b);
}
