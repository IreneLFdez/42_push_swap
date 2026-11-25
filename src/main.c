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
void	start_sorting(t_stack *stack, t_options *options, int *size)
{
	double	disorder;

	disorder = 0.0;
	disorder = compute_disorder(stack, *size);
	select_strategy(stack, options, disorder);
	if (options->bench == 1)
		print_bench(disorder, options);
}

// static void	debug_print_stack(char *name, t_stack *stack)
// {
// 	t_node	*current;
// 	int		i;

// 	ft_printf("\n[DEBUG] STACK: %s\n", name);
// 	if (!stack)
// 	{
// 		ft_printf("[DEBUG] Stack is NULL\n");
// 		return ;
// 	}
// 	ft_printf("[DEBUG] Size: %d\n", stack->size);
// 	ft_printf("[DEBUG] Top: %p\n", stack->top);
// 	ft_printf("[DEBUG] Bottom: %p\n", stack->bottom);
// 	current = stack->top;
// 	i = 0;
// 	while (current)
// 	{
// 		ft_printf("[DEBUG] Node[%d] address: %p\n", i, current);
// 		ft_printf("[DEBUG]   Value: %d\n", current->value);
// 		ft_printf("[DEBUG]   Index: %d\n", current->index);
// 		ft_printf("[DEBUG]   Prev: %p\n", current->prev);
// 		ft_printf("[DEBUG]   Next: %p\n", current->next);
// 		current = current->next;
// 		i++;
// 	}
// 	ft_printf("[DEBUG] Actual node count: %d\n", i);
// }

// static void	debug_print_options(t_options *options, int show_moves)
// {
// 	if (!options)
// 	{
// 		ft_printf("[DEBUG] Options pointer is NULL\n");
// 		return ;
// 	}
// 	ft_printf("\n[DEBUG] OPTIONS\n");
// 	ft_printf("[DEBUG] bench: %d\n", options->bench);
// 	ft_printf("[DEBUG] strategy: %d\n", options->strategy);
// 	if (show_moves)
// 	{
// 		ft_printf("[DEBUG] sa: %d\n", options->moves->sa);
// 		ft_printf("[DEBUG] sb: %d\n", options->moves->sb);
// 		ft_printf("[DEBUG] ss: %d\n", options->moves->ss);
// 		ft_printf("[DEBUG] pa: %d\n", options->moves->pa);
// 		ft_printf("[DEBUG] pb: %d\n", options->moves->pb);
// 		ft_printf("[DEBUG] ra: %d\n", options->moves->ra);
// 		ft_printf("[DEBUG] rb: %d\n", options->moves->rb);
// 		ft_printf("[DEBUG] rr: %d\n", options->moves->rr);
// 		ft_printf("[DEBUG] rra: %d\n", options->moves->rra);
// 		ft_printf("[DEBUG] rrb: %d\n", options->moves->rrb);
// 		ft_printf("[DEBUG] rrr: %d\n", options->moves->rrr);
// 	}
// }

// static void	debug_print_array(char *name, int *arr, int size)
// {
// 	int	i;

// 	ft_printf("\n[DEBUG] %s (address: %p)\n", name, arr);
// 	if (!arr)
// 	{
// 		ft_printf("[DEBUG] Array is NULL\n");
// 		return ;
// 	}
// 	ft_printf("[DEBUG] Size: %d\n", size);
// 	i = 0;
// 	while (i < size)
// 	{
// 		ft_printf("[DEBUG] arr[%d] = %d\n", i, arr[i]);
// 		i++;
// 	}
// }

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
	//debug_print_array("ORIGINAL ARRAY", original_arr, size);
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

	//debug_print_options(options, 1);
	//debug_print_stack("STACK A AFTER SORTING", stack_a);

	free_all(stack_a, options, original_arr, sorted_arr);
	return (0);
}
