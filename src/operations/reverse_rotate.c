/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 13:04:00 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/14 16:26:33 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Rotates all nodes in a stack. Last node becomes first.
/// @param stack Stack to rotate.
void	reverse_rotate(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	last = stack->bottom;
	stack->bottom = last->prev;
	stack->bottom->next = NULL;
	stack->top = last;
	stack->top->next = first;
	stack->top->prev = NULL;
	first->prev = last;
}

/// @brief Reverse rotates stack a.
/// @param a Stack a.
/// @param options Reference to selected flags and move count.
/// @param is_rrr Flag for when operation is called from rrr function.
void	rra(t_stack *a, t_options *options, int is_rrr)
{
	reverse_rotate(a);
	if (!is_rrr)
	{
		if (!options->checker)
			write(1, "rra\n", 4);
		options->moves->rra++;
	}
}

/// @brief Reverse rotates stack b.
/// @param b Stack b.
/// @param options Reference to selected flags and move count.
/// @param is_rrr Flag for when operation is called from rrr function.
void	rrb(t_stack *b, t_options *options, int is_rrr)
{
	reverse_rotate(b);
	if (!is_rrr)
	{
		if (!options->checker)
			write(1, "rrb\n", 4);
		options->moves->rrb++;
	}
}

/// @brief Reverse rotates both stacks.
/// @param a Stack a.
/// @param b Stack b.
/// @param options Reference to selected flags and move count.
void	rrr(t_stack *a, t_stack *b, t_options *options)
{
	rra(a, options, 1);
	rrb(b, options, 1);
	if (!options->checker)
		write(1, "rrr\n", 4);
	options->moves->rrr++;
}
