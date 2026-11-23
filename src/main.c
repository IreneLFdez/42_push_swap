/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:05:18 by helemart          #+#    #+#             */
/*   Updated: 2026/11/16 14:05:20 by helemart         ###   ########.fr       */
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
	/* =========================================
		10. MEMORY CLEANUP
	========================================= */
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
void	initialize_sorting(t_stack *stack, t_options *options, int *size)
{
	double	disorder;

	disorder = 0.0;
	/* =========================================
	7. COMPUTE DISORDER
	========================================= */

	disorder = compute_disorder(stack, *size);

	/* =========================================
		8. SELECT STRATEGY
	========================================= */

	select_strategy(stack, options, disorder);

	/* =========================================
		9. BENCHMARK
	========================================= */

	if (options->bench == 1)
		print_bench(disorder, options);
}

int	main(int argc, char **argv)
{
	int			*original_arr;
	int			*sorted_arr;
	t_stack		*stack_a;
	t_options	*options;
	int			size;

	t_error		err;

	/* =========================================
	   0. INITIALIZATION
	========================================= */

	stack_a = NULL;
	size = 0;
	err = SUCCESS;
	options = initialize_options();

	/* =========================================
	   1. ARGUMENT VALIDATION
	========================================= */

	if (argc < 2)
		return (print_invalid_input(argv[0]));

	/* =========================================
	3, 4, 5. PARAMETER VALIDATION (FLAGS AND ARRAY)
	========================================= */
	original_arr = parser(argv, options, &err, &size);

	if (err < 0)
		return (print_err(err));

	/* =========================================
	   5. SORT ARRAY
	========================================= */

	sorted_arr = sort_array(original_arr, size);

	if (!sorted_arr)
		return (print_err(ERR_MEMORY));

	/* =========================================
	   6. FILL STACK
	========================================= */

	stack_a = fill_stack(original_arr, sorted_arr, size);

	if (!stack_a)
		return (print_err(ERR_MEMORY));

	/* =========================================
	   7, 8, 9. COMPUTE DISORDER, SELECT STRATEGY AND PRINT BENCHMARK
	========================================= */

	initialize_sorting(stack_a, options, &size);

	/* =========================================
	   10. MEMORY CLEANUP
	========================================= */
	free_all(stack_a, options, original_arr, sorted_arr);

	return (0);
}
