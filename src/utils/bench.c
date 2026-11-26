/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 14:52:57 by helemart          #+#    #+#             */
/*   Updated: 2026/11/14 14:53:03 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Prints out bench metrics after sorting.
/// @param disorder Percentage of disorder [00.00 - 100.00].
/// @param options Options struct.
void	print_bench(float disorder, t_options *options)
{
	t_moves	*moves;
	int		total_ops;
	char	*strategy;
	char	*complexity;

	disorder *= 100;
	moves = options->moves;
	total_ops = total_moves(moves);
	strategy = print_strategy(options);
	complexity = print_complexity(options, disorder);
	ft_printf_err("[bench] disorder:\t%f%%\n", disorder);
	ft_printf_err("[bench] strategy:\t%s / %s\n", strategy, complexity);
	ft_printf_err("[bench] total_ops:\t%d\n", total_ops);
	ft_printf_err("[bench] sa:\t%d sb:\t%d ss:\t%d",
		moves->sa, moves->sb, moves->ss);
	ft_printf_err(" pa:\t%d pb:\t%d\n", moves->pa, moves->pb);
	ft_printf_err("[bench] ra:\t%d rb:\t%d rr:\t%d",
		moves->ra, moves->rb, moves->rr);
	ft_printf_err(" rra:\t%d rrb:\t%d rrr:\t%d\n",
		moves->rra, moves->rrb, moves->rrr);
}

/// @brief Returns a string with the strategy selected.
/// @param options Options struct.
/// @return String with the selected strategy or "Error" if not found.
char	*print_strategy(t_options *options)
{
	if (options->strategy == STRATEGY_ADAPTIVE)
		return ("Adaptive");
	if (options->strategy == STRATEGY_SIMPLE)
		return ("Simple");
	if (options->strategy == STRATEGY_MEDIUM)
		return ("Medium");
	if (options->strategy == STRATEGY_COMPLEX)
		return ("Complex");
	return ("Error");
}

/// @brief Returns a string with the complexity (depending on options).
/// @param options Options struct.
/// @param disorder Percentage of disorder [00.00 - 100.00].
/// @return String with the selected complexity or "Error" if not found.
char	*print_complexity(t_options *options, float disorder)
{
	if (options->strategy == STRATEGY_ADAPTIVE)
		return (print_adaptive(disorder));
	if (options->strategy == STRATEGY_SIMPLE)
		return ("O(n^2)");
	if (options->strategy == STRATEGY_MEDIUM)
		return ("O(n√n)");
	if (options->strategy == STRATEGY_COMPLEX)
		return ("O(n log n)");
	return ("Error");
}

/// @brief Returns a string with the complexity (depending on strategy).
/// @param disorder Percentage of disorder [00.00 - 100.00].
/// @return String with the selected complexity or "Error" if not found.
char	*print_adaptive(float disorder)
{
	if (disorder >= 0 && disorder < 20.0)
		return ("O(n2)");
	if (disorder >= 20.0 && disorder < 50.0)
		return ("O(n√n)");
	if (disorder >= 50.0 && disorder <= 100.0)
		return ("O(n log n)");
	return ("Error.");
}

/// @brief Calculates total moves made to sort stack.
/// @param moves Moves struct.
/// @return Integer with total number of moves.
int	total_moves(t_moves *moves)
{
	int	total;

	total = 0;
	total += moves->sa + moves->sb + moves->ss;
	total += moves->pa + moves->pb;
	total += moves->ra + moves->rb + moves->rr;
	total += moves->rra + moves->rrb + moves->rrr;
	return (total);
}
