#include "../include/push_swap.h"

/* =========================================
   DEBUG UTILITIES
========================================= */

static void	debug_print_array(char *name, int *arr, int size)
{
	int	i;

	ft_printf("\n[DEBUG] %s (address: %p)\n", name, arr);
	if (!arr)
	{
		ft_printf("[DEBUG] Array is NULL\n");
		return ;
	}
	ft_printf("[DEBUG] Size: %d\n", size);
	i = 0;
	while (i < size)
	{
		ft_printf("[DEBUG] arr[%d] = %d\n", i, arr[i]);
		i++;
	}
}

static void	debug_print_stack(char *name, t_stack *stack)
{
	t_node	*current;
	int		i;

	ft_printf("\n[DEBUG] STACK: %s\n", name);
	if (!stack)
	{
		ft_printf("[DEBUG] Stack is NULL\n");
		return ;
	}
	ft_printf("[DEBUG] Size: %d\n", stack->size);
	ft_printf("[DEBUG] Top: %p\n", stack->top);
	ft_printf("[DEBUG] Bottom: %p\n", stack->bottom);
	current = stack->top;
	i = 0;
	while (current)
	{
		ft_printf("[DEBUG] Node[%d] address: %p\n", i, current);
		ft_printf("[DEBUG]   Value: %d\n", current->value);
		ft_printf("[DEBUG]   Index: %d\n", current->index);
		ft_printf("[DEBUG]   Prev: %p\n", current->prev);
		ft_printf("[DEBUG]   Next: %p\n", current->next);
		current = current->next;
		i++;
	}
	ft_printf("[DEBUG] Actual node count: %d\n", i);
}

static void	debug_print_options(t_options *options, int show_moves)
{
	if (!options)
	{
		ft_printf("[DEBUG] Options pointer is NULL\n");
		return ;
	}
	ft_printf("\n[DEBUG] OPTIONS\n");
	ft_printf("[DEBUG] bench: %d\n", options->bench);
	ft_printf("[DEBUG] strategy: %d\n", options->strategy);
	if (show_moves)
	{
		ft_printf("[DEBUG] sa: %d\n", options->moves->sa);
		ft_printf("[DEBUG] sb: %d\n", options->moves->sb);
		ft_printf("[DEBUG] ss: %d\n", options->moves->ss);
		ft_printf("[DEBUG] pa: %d\n", options->moves->pa);
		ft_printf("[DEBUG] pb: %d\n", options->moves->pb);
		ft_printf("[DEBUG] ra: %d\n", options->moves->ra);
		ft_printf("[DEBUG] rb: %d\n", options->moves->rb);
		ft_printf("[DEBUG] rr: %d\n", options->moves->rr);
		ft_printf("[DEBUG] rra: %d\n", options->moves->rra);
		ft_printf("[DEBUG] rrb: %d\n", options->moves->rrb);
		ft_printf("[DEBUG] rrr: %d\n", options->moves->rrr);
	}
}

static void	debug_print_error(char *function, t_error err)
{
	ft_printf("[DEBUG] %s returned error code: %d\n", function, err);
}

static void	debug_separator(char *message)
{
	ft_printf("\n");
	ft_printf("========================================\n");
	ft_printf("[DEBUG] %s\n", message);
	ft_printf("========================================\n");
}

/* =========================================
   DEBUG UTILITIES
========================================= */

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

int	main(int argc, char **argv)
{
	int			index;
	int			*original_arr;
	int			*sorted_arr;
	int			size;
	t_stack		*stack_a;
	t_options	*options;
	t_error		err;
	double		disorder;

	/* =========================================
	   0. INITIALIZATION
	========================================= */

	debug_separator("PROGRAM START");

	ft_printf("[DEBUG] argc: %d\n", argc);

	if (argv)
		ft_printf("[DEBUG] Program name: %s\n", argv[0]);

	index = 0;
	//original_arr = NULL;
	//sorted_arr = NULL;
	stack_a = NULL;
	size = 0;
	disorder = 0.0;
	err = SUCCESS;
	options = initialize_options();

	ft_printf("[DEBUG] Initial error: %d\n", err);

	/* =========================================
	   1. ARGUMENT VALIDATION
	========================================= */

	debug_separator("1. ARGUMENT VALIDATION");

	if (argc < 2)
	{
		ft_printf("[DEBUG] No arguments provided\n");
		return (print_invalid_input(argv[0]));
	}

	/* Print all arguments */

	while (index < argc)
	{
		ft_printf("[DEBUG] argv[%d]: %s\n", index, argv[index]);
		index++;
	}

	/* =========================================
	   2. PARSE FLAGS
	========================================= */

	debug_separator("2. PARSE FLAGS");

	ft_printf("[DEBUG] Calling parse_flags()\n");

	index = parse_flags(argv, options);

	ft_printf("[DEBUG] parse_flags() returned index: %d\n", index);

	debug_print_options(options, 0);

	if (index < 0)
	{
		ft_printf("[DEBUG] Invalid flags detected\n");
		debug_print_error("parse_flags()", err);
		return (print_err(err, NULL));
	}

	/* =========================================
	   PARSE NUMBERS
	========================================= */

	debug_separator("PARSE NUMBERS");

	ft_printf("[DEBUG] Calling parse_numbers()\n");
	ft_printf("[DEBUG] Starting index: %d\n", index);

	original_arr = parse_numbers(argv, index, &size);

	ft_printf("[DEBUG] Parsed size: %d\n", size);

	debug_print_error("parse_numbers()", err);

	if (err < 0)
	{
		ft_printf("[DEBUG] Number parsing failed\n");
		return (print_err(err, NULL));
	}

	debug_print_array("ORIGINAL ARRAY", original_arr, size);

	/* =========================================
	   CHECK DUPLICATES
	========================================= */

	debug_separator("CHECK DUPLICATES");

	ft_printf("[DEBUG] Calling check_duplicates()\n");

	err = check_duplicates(original_arr, size);

	ft_printf("[DEBUG] check_duplicates() returned: %d\n", err);

	if (err < 0)
	{
		ft_printf("[DEBUG] Duplicate values detected\n");
		debug_print_error("check_duplicates()", err);
		return (print_err(err, NULL));
	}

	ft_printf("[DEBUG] No duplicates detected\n");

	/* =========================================
	   SORT ARRAY
	========================================= */

	debug_separator("SORT ARRAY");

	ft_printf("[DEBUG] Calling sort_array()\n");

	sorted_arr = sort_array(original_arr, size);

	if (!sorted_arr)
	{
		ft_printf("[DEBUG] ERROR: sorted_arr is NULL\n");
		return (print_err(ERR_MEMORY, NULL));
	}

	debug_print_array("SORTED ARRAY", sorted_arr, size);

	/* =========================================
	   FILL STACK
	========================================= */

	debug_separator("FILL STACK");

	ft_printf("[DEBUG] Calling fill_stack()\n");
	ft_printf("[DEBUG] Original array: %p\n", original_arr);
	ft_printf("[DEBUG] Sorted array: %p\n", sorted_arr);
	ft_printf("[DEBUG] Size: %d\n", size);

	stack_a = fill_stack(original_arr, sorted_arr, size);

	ft_printf("[DEBUG] fill_stack() returned: %p\n", stack_a);

	if (!stack_a)
	{
		ft_printf("[DEBUG] ERROR: Failed to allocate stack A\n");
		return (print_err(ERR_MEMORY, NULL));
	}

	debug_print_stack("STACK A AFTER INITIALIZATION", stack_a);

	/* =========================================
	   COMPUTE DISORDER
	========================================= */

	debug_separator("COMPUTE DISORDER");

	ft_printf("[DEBUG] Calling compute_disorder()\n");
	ft_printf("[DEBUG] Stack size: %d\n", size);

	disorder = compute_disorder(stack_a, size);

	ft_printf("[DEBUG] compute_disorder() returned: %f\n", disorder);
	ft_printf("[DEBUG] Disorder percentage: %f%%\n", disorder);

	/* =========================================
	   SELECT STRATEGY
	========================================= */

	debug_separator("SELECT STRATEGY");

	ft_printf("[DEBUG] Calling select_strategy()\n");
	ft_printf("[DEBUG] Disorder: %f\n", disorder);

	select_strategy(stack_a, options, disorder);

	ft_printf("[DEBUG] select_strategy() finished\n");

	debug_print_options(options, 1);
	debug_print_stack("STACK A AFTER SORTING", stack_a);

	/* =========================================
	   BENCHMARK
	========================================= */

	debug_separator("BENCHMARK");

	ft_printf("[DEBUG] Bench enabled: %d\n", options->bench);

	if (options->bench == 1)
	{
		ft_printf("[DEBUG] Calling print_bench()\n");
		print_bench(disorder * 100 / 100, options);
		ft_printf("[DEBUG] print_bench() finished\n");
	}
	else
		ft_printf("[DEBUG] Benchmark disabled\n");

	/* =========================================
	   MEMORY CLEANUP
	========================================= */

	debug_separator("MEMORY CLEANUP");

	ft_printf("[DEBUG] Freeing stack A: %p\n", stack_a);
	free_stack(stack_a);
	stack_a = NULL;

	ft_printf("[DEBUG] Freeing original array: %p\n", original_arr);
	free(original_arr);
	original_arr = NULL;

	ft_printf("[DEBUG] Freeing sorted array: %p\n", sorted_arr);
	free(sorted_arr);
	sorted_arr = NULL;

	ft_printf("[DEBUG] All allocated memory released\n");

	/* =========================================
	   PROGRAM END
	========================================= */

	debug_separator("PROGRAM END");

	return (0);
}
