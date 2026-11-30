/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   efficient_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 18:51:18 by helemart          #+#    #+#             */
/*   Updated: 2026/11/25 18:51:20 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Sort stack of size 2.
/// @param a Stack to sort.
/// @param options Reference to selected flags and move count.
void	sort_two(t_stack *a, t_options *options)
{
	if (!a || a->size != 2)
		return ;
	if (a->top->value > a->bottom->value)
		sa(a, options, 0);
}

/// @brief Sort stack of size 3.
/// @param a Stack to sort.
/// @param options Reference to selected flags and move count.
void	sort_three(t_stack *a, t_options *options)
{
	int	first;
	int	second;
	int	third;

	if (!a || a->size != 3)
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

/// @brief Sort stack of size 4.
/// @param a Stack to sort.
/// @param options Reference to selected flags and move count.
void	sort_four(t_stack *a, t_options *options)
{
	t_stack	*b;

	if (!a || a->size != 4)
		return ;
	if (a->top->index != 0)
		move_min_to_top(a, options);
	b = initialize_stack();
	pb(a, b, options);
	sort_three(a, options);
	while (b->size != 0)
		pa(a, b, options);
	free_stack(b);
}

/// @brief Sort stack of size 5.
/// @param a Stack to sort.
/// @param options Reference to selected flags and move count.
void	sort_five(t_stack *a, t_options *options)
{
	t_stack	*b;

	if (!a || a->size != 5)
		return ;
	if (a->top->index != 0)
		move_min_to_top(a, options);
	b = initialize_stack();
	pb(a, b, options);
	if (a->top->index != 1)
		move_min_to_top(a, options);
	pb(a, b, options);
	sort_three(a, options);
	while (b->size != 0)
		pa(a, b, options);
	free_stack(b);
}

/// @brief Sort stack of size 5 or less.
/// @param stack_a Stack to sort.
/// @param options Reference to selected flags and move count.
void	efficient_sort(t_stack *stack_a, t_options *options)
{
	if (stack_a->size == 2)
		sort_two(stack_a, options);
	else if (stack_a->size == 3)
		sort_three(stack_a, options);
	else if (stack_a->size == 4)
		sort_four(stack_a, options);
	else if (stack_a->size == 5)
		sort_five(stack_a, options);
}
