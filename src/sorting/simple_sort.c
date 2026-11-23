/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 12:32:56 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/17 12:57:21 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Find lowest integer value in a given stack.
/// @param a Stack to search.
/// @return Position of min value.
int	get_min_position(t_stack *a)
{
	int		min_val;
	int		min_pos;
	int		i;
	t_node	*tmp;

	if (!a || !a->top)
		return (-1);
	min_val = a->top->value;
	min_pos = 0;
	i = 0;
	tmp = a->top;
	while (tmp)
	{
		if (tmp->value < min_val)
		{
			min_val = tmp->value;
			min_pos = i;
		}
		tmp = tmp->next;
		i++;
	}
	return (min_pos);
}

/// @brief Sort stack of size 3.
/// @param a Stack to sort.
/// @param options Reference to selected flags and move count.
void	sort_three(t_stack *a, t_options *options)
{
	int	first;
	int	second;
	int	third;

	if (!a || a->size < 2)
		return ;
	first = a->top->value;
	second = a->top->next->value;
	third = a->bottom->value;
	if (first > second && second < third && first < third)
		sa(a, options, 0);
	else if (first > second && second > third)
	{
		sa(a, options, 0);
		rra(a, options, 0);
	}
	else if (first > second && second < third && first > third)
		ra(a, options, 0);
	else if (first < second && second > third && first < third)
	{
		sa(a, options, 0);
		ra(a, options, 0);
	}
	else if (first < second && second > third && first > third)
		rra(a, options, 0);
}

/// @brief Searches for min value and rotates stack until min is first node.
/// @param a Stack to sort.
/// @param options Reference to selected flags and move count.
void	move_min_to_top(t_stack *a, t_options *options)
{
	int	min_pos;

	min_pos = get_min_position(a);
	if (min_pos <= a->size / 2)
	{
		while (min_pos-- > 0)
			ra(a, options, 0);
	}
	else
	{
		min_pos = a->size - min_pos;
		while (min_pos-- > 0)
			rra(a, options, 0);
	}
}

/// @brief Sorts stack with complexity O(n²).
/// @param a Stack a.
/// @param options Reference to selected flags and move count.
void	simple_sort(t_stack *a, t_options *options)
{
	t_stack	*b;

	b = initialize_stack();
	if (!a || a->size <= 1)
		return ;
	if (a->size <= 3)
	{
		sort_three(a, options);
		return ;
	}
	while (a->size > 3)
	{
		move_min_to_top(a, options);
		pb(a, b, options);
	}
	sort_three(a, options);
	while (b && b->size > 0)
		pa(a, b, options);
	if (b->size == 0)
		free_stack(b);
}
