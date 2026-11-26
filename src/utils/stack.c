/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:04:27 by helemart          #+#    #+#             */
/*   Updated: 2026/11/16 14:04:29 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Initializes emtpy stack.
/// @return Initalized struct of type t_stack.
t_stack	*initialize_stack(void)
{
	t_stack	*stack;

	stack = (t_stack *) malloc ((sizeof(t_stack)));
	if (!stack)
		return (NULL);
	stack->top = NULL;
	stack->bottom = NULL;
	stack->size = 0;
	return (stack);
}

/// @brief Initializes node with value and index.
/// @param value Parameter value of node.
/// @param index Parameter index of node.
/// @return Initalized struct of type t_node with given values.
t_node	*initialize_node(int value, int index)
{
	t_node	*node;

	node = (t_node *) malloc ((sizeof(t_node)));
	if (!node)
		return (NULL);
	node->value = value;
	node->index = index;
	node->prev = NULL;
	node->next = NULL;
	return (node);
}

/// @brief Links all nodes in a linked list of type t_stack.
/// @param stack Linked list containing reference to first and last node.
/// @param original Array of integers in original order.
/// @param sorted Array of integers sorted ascendingly.
/// @param size Size of stack.
/// @return Stack struct with all nodes linked to each other.
t_stack	*link_nodes(t_stack *stack, int *original, int *sorted, int size)
{
	int		i;
	t_node	*current_node;
	t_node	*prev_node;

	i = 0;
	prev_node = NULL;
	while (i < size)
	{
		current_node = initialize_node(original[i],
				find_index(original[i], sorted, size));
		if (!current_node)
			return (free_stack(stack));
		if (stack->size == 0)
			stack->top = current_node;
		else
		{
			current_node->prev = prev_node;
			prev_node->next = current_node;
		}
		stack->bottom = current_node;
		prev_node = current_node;
		stack->size++;
		i++;
	}
	return (stack);
}

/// @brief Initializes and fills a stack.
/// @param original Array of integers in original order.
/// @param sorted Array of integers sorted ascendingly.
/// @param size Size of stack.
/// @return Stack struct with all nodes linked to each other.
t_stack	*fill_stack(int *original, int *sorted, int size)
{
	t_stack	*stack;

	stack = initialize_stack();
	if (!stack)
		return (NULL);
	stack = link_nodes(stack, original, sorted, size);
	return (stack);
}
