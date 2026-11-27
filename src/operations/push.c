/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 13:25:26 by ilopez-f          #+#    #+#             */
/*   Updated: 2026/11/14 16:25:10 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Pushes first node of one stack to the other.
/// @param dest Pointer to destination stack.
/// @param src Pointer to origin stack.
void	push(t_stack *dest, t_stack *src)
{
	t_node	*to_move;

	if (!src || !dest || src->size == 0)
		return ;
	to_move = src->top;
	src->top = to_move->next;
	if (src->top)
		src->top->prev = NULL;
	else
		src->bottom = NULL;
	src->size--;
	to_move->next = dest->top;
	to_move->prev = NULL;
	if (dest->top)
		dest->top->prev = to_move;
	else
		dest->bottom = to_move;
	dest->top = to_move;
	dest->size++;
}

/// @brief Pushes first node from stack b to stack a.
/// @param a Stack a (receives node).
/// @param b Stack b (pushes node).
/// @param options Reference to selected flags and move count.
void	pa(t_stack *a, t_stack *b, t_options *options)
{
	push(a, b);
	if (!options->checker)
		write(1, "pa\n", 3);
	options->moves->pa++;
}

/// @brief Pushes first node from stack a to stack b.
/// @param a Stack a (pushes node).
/// @param b Stack b (receives node).
/// @param options Reference to selected flags and move count.
void	pb(t_stack *a, t_stack *b, t_options *options)
{
	push(b, a);
	if (!options->checker)
		write(1, "pb\n", 3);
	options->moves->pb++;
}
