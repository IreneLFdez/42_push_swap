/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:16:05 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/24 19:27:59 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Calculates the number of bits needed to represent the largest
///			index in stack a.
/// @param a Stack to inspect.
/// @return Required bit width for binary radix passes.
int	get_num_bits(t_stack *a)
{
	t_node	*current;
	int		max_index;
	int		bits;

	max_index = 0;
	current = a->top;
	while (current)
	{
		if (current->index > max_index)
			max_index = current->index;
		current = current->next;
	}
	bits = 0;
	while ((max_index >> bits) > 0)
		bits++;
	return (bits);
}

/// @brief Performs a single binary radix pass on stack a
///			at a given bit position.
/// @param a Source stack to filter and rotate.
/// @param b Auxiliary stack receiving elements with a 0 bit at `bit`.
/// @param bit Zero-based bit index being evaluated
///			(from least to most significant).
/// @param options Reference to selected flags and move counter.
void	sort_bits(t_stack *a, t_stack *b, int bit, t_options *options)
{
	int	initial_size;
	int	i;

	initial_size = a->size;
	i = 0;
	while (i < initial_size)
	{
		if (!a->top)
			return ;
		if (((a->top->index >> bit) & 1) == 0)
			pb(a, b, options);
		else
			ra(a, options, 0);
		i++;
	}
	while (b->size > 0)
		pa(a, b, options);
}

/// @brief Sorts stack a using a binary radix sort algorithm
///			based on node indices.
/// @param a Stack to sort.
/// @param options Reference to selected flags and move counter.
void	complex_sort(t_stack *a, t_options *options)
{
	t_stack	*b;
	int		max_bits;
	int		bit;

	if (!a || a->size <= 1 || is_sorted(a))
		return ;
	b = initialize_stack();
	if (!b)
		return ;
	max_bits = get_num_bits(a);
	bit = 0;
	while (bit < max_bits && !is_sorted(a))
	{
		sort_bits(a, b, bit, options);
		bit++;
	}
	free_stack(b);
}
