/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 13:07:24 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/16 12:06:08 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Swaps first two nodes of a given stack.
/// @param stack Stack to swap nodes.
void	swap(t_stack *stack)
{
	t_node	*first;
	t_node	*second;

	if (!stack || stack->size < 2 || !stack->top || !stack->top->next)
		return ;
	first = stack->top;
	second = first->next;
	first->next = second->next;
	if (first->next)
		first->next->prev = first;
	else
		stack->bottom = first;
	second->next = first;
	second->prev = NULL;
	first->prev = second;
	stack->top = second;
}

/// @brief Swaps first two nodes of stack a.
/// @param a Pointer to stack a.
/// @param options Reference to selected flags and move count.
/// @param is_ss Flag for when operation is called from ss function.
void	sa(t_stack *a, t_options *options, int is_ss)
{
	swap(a);
	if (!is_ss)
	{
		if (!options->checker)
			write(1, "sa\n", 3);
		options->moves->sa++;
	}
}

/// @brief Swaps first two nodes of stack b.
/// @param b Pointer to stack b.
/// @param options Reference to selected flags and move count.
/// @param is_ss Flag for when operation is called from ss function.
void	sb(t_stack *b, t_options *options, int is_ss)
{
	swap(b);
	if (!is_ss)
	{
		if (!options->checker)
			write(1, "sb\n", 3);
		options->moves->sb++;
	}
}

/// @brief Swaps first two nodes of both stacks.
/// @param a Stack a.
/// @param b Stack b.
/// @param options Reference to selected flags and move count.
void	ss(t_stack *a, t_stack *b, t_options *options)
{
	sa(a, options, 1);
	sb(b, options, 1);
	if (!options->checker)
		write(1, "ss\n", 3);
	options->moves->ss++;
}
