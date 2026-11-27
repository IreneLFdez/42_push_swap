/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:05:18 by helemart          #+#    #+#             */
/*   Updated: 2026/11/25 13:23:25 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

/// @brief Frees all values after program ends.
/// @param stack Stack to be freed after sorting is complete.
/// @param options Options struct.
/// @param original_arr Original array of integers.
/// @param sorted_arr Sorted array of integers.
void	free_all(t_stack *stack, t_options *options, int *original_arr,
	int *sorted_arr)
{
	free_stack(stack);
	stack = NULL;
	free_options(options);
	options = NULL;
	free(original_arr);
	original_arr = NULL;
	free(sorted_arr);
	sorted_arr = NULL;
}

/// @brief Selects strategy to start sorting.
/// @param stack Stack to be sorted.
/// @param options Struct that contains information about selected strategy.
/// @param disorder Disorder metric in case adaptive strategy is selected.
void	select_strategy(t_stack *stack_a, t_options *options, float disorder)
{
	if (is_sorted(stack_a))
		return ;
	if (stack_a->size <= 5)
		efficient_sort(stack_a, options);
	if (options->strategy == STRATEGY_SIMPLE)
		simple_sort(stack_a, options);
	else if (options->strategy == STRATEGY_MEDIUM)
		medium_sort(stack_a, options);
	else if (options->strategy == STRATEGY_COMPLEX)
		complex_sort(stack_a, options);
	else
	{
		if (disorder < 0.2)
			simple_sort(stack_a, options);
		else if (disorder >= 0.2 && disorder < 0.5)
			medium_sort(stack_a, options);
		else
			complex_sort(stack_a, options);
	}
}

/// @brief Initializes sorting process.
/// @param stack Stack to be sorted.
/// @param options Struct that contains information about selected strategy.
/// @param disorder Disorder metric in case adaptive strategy is selected.
void	start_sorting(t_stack *stack, t_options *options, int *size)
{
	double	disorder;

	disorder = 0.0;
	disorder = compute_disorder(stack, *size);
	select_strategy(stack, options, disorder);
	if (options->bench == 1 && options->checker == 0)
		print_bench(disorder, options);
}

int	main(int argc, char **argv)
{
	int			*original_arr;
	int			*sorted_arr;
	t_stack		*stack_a;
	t_options	*options;
	int			size;

	if (argc < 2)
		return (print_err(ERR_INVALID_INPUT, argv[0]));
	size = 0;
	options = initialize_options();
	original_arr = parser(argv, options, &size);
	if (!original_arr)
		return (free_options(options), print_err(ERR_PARSING, NULL));
	sorted_arr = sort_array(original_arr, size);
	if (!sorted_arr)
		return (free_all(NULL, options, original_arr, NULL),
			print_err(ERR_MEMORY, NULL));
	stack_a = fill_stack(original_arr, sorted_arr, size);
	if (!stack_a)
		return (free_all(NULL, options, original_arr, sorted_arr),
			print_err(ERR_MEMORY, NULL));
	start_sorting(stack_a, options, &size);
	free_all(stack_a, options, original_arr, sorted_arr);
	return (0);
}
