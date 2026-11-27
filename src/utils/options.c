/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   options.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 17:58:55 by helemart          #+#    #+#             */
/*   Updated: 2026/11/17 17:58:57 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Initializes moves struct
/// @return Initialized struct of t_moves
t_moves	*initialize_moves(void)
{
	t_moves	*moves;

	moves = (t_moves *) malloc (sizeof(t_moves));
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
	return (moves);
}

/// @brief Initializes options struct
/// @return Initialized struct of t_options
t_options	*initialize_options(void)
{
	t_options	*options;

	options = (t_options *) malloc (sizeof(t_options));
	if (!options)
		return (NULL);
	options->bench = 0;
	options->checker = 0;
	options->strategy = STRATEGY_ADAPTIVE;
	options->moves = initialize_moves();
	return (options);
}
