/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:53:39 by helemart          #+#    #+#             */
/*   Updated: 2026/11/16 14:53:41 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Frees an array of several strings.
/// @param split Array of strings to free.
void	free_split(char **split)
{
	int	i;

	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

/// @brief Frees a node struct.
/// @param node Node to free.
/// @return NULL
void	*free_node(t_node *node)
{
	if (!node)
		return (NULL);
	node->value = 0;
	node->index = 0;
	node->next = NULL;
	node->prev = NULL;
	free(node);
	return (NULL);
}

/// @brief Frees a stack struct.
/// @param stack Stack to free.
/// @return NULL
void	*free_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*next;

	if (!stack)
		return (NULL);
	current = stack->top;
	while (current)
	{
		next = current->next;
		free_node(current);
		current = next;
	}
	free(stack);
	return (NULL);
}

/// @brief Frees the options struct.
/// @param options Struct to free.
/// @return NULL
void	*free_options(t_options *options)
{
	if (!options)
		return (NULL);
	options->bench = 0;
	options->checker = 0;
	options->strategy = 0;
	free_moves(options->moves);
	free(options);
	return (NULL);
}

/// @brief Frees a moves struct.
/// @param moves Struct to free.
/// @return NULL
void	*free_moves(t_moves *moves)
{
	if (!moves)
		return (NULL);
	moves->sa = 0;
	moves->sb = 0;
	moves->ss = 0;
	moves->pa = 0;
	moves->pb = 0;
	moves->ra = 0;
	moves->rb = 0;
	moves->rr = 0;
	moves->rra = 0;
	moves->rrb = 0;
	moves->rrr = 0;
	free(moves);
	return (NULL);
}
