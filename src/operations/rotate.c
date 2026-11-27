/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 12:54:53 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/14 16:31:07 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Rotates all nodes in a stack. First node becomes last.
/// @param stack Stack to rotate.
void	rotate(t_stack *stack)
{
	t_node	*first;
	t_node	*last;

	if (!stack || stack->size < 2)
		return ;
	first = stack->top;
	last = stack->bottom;
	stack->top = first->next;
	stack->top->prev = NULL;
	last->next = first;
	first->prev = last;
	first->next = NULL;
	stack->bottom = first;
}

/// @brief Rotates stack a.
/// @param a Stack a.
/// @param options Reference to selected flags and move count.
/// @param is_rr Flag for when operation is called from rr function.
void	ra(t_stack *a, t_options *options, int is_rr)
{
	rotate(a);
	if (!is_rr)
	{
		if (!options->checker)
			write(1, "ra\n", 3);
		options->moves->ra++;
	}
}

/// @brief Rotates stack b.
/// @param b Stack b.
/// @param options Reference to selected flags and move count.
/// @param is_rr Flag for when operation is called from rr function.
void	rb(t_stack *b, t_options *options, int is_rr)
{
	rotate(b);
	if (!is_rr)
	{
		if (!options->checker)
			write(1, "rb\n", 3);
		options->moves->rb++;
	}
}

/// @brief Rotates both stacks.
/// @param a Stack a.
/// @param b Stack b.
/// @param options Reference to selected flags and move count.
void	rr(t_stack *a, t_stack *b, t_options *options)
{
	ra(a, options, 1);
	rb(b, options, 1);
	if (!options->checker)
		write(1, "rr\n", 3);
	options->moves->rr++;
}
