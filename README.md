*This project has been created as part of the 42 curriculum by ilopez-f and helemart*

# push_swap

## Because Swap_push doesn’t feel as natural

### Description

Presentation of the project, goal, and brief overlook.

#### Structure

The program is divided into several folders that help maintain a cohesion with the information they handle. The following is a description of the main categories:

##### include/
- **include**/push_swap.h	: Header file. Contains the libraries, structs, and enums used in the program, as well as the prototypes for all functions in the /src folder.

##### libft/

- **libft**/*.c			: Libft project. Contains auxiliary functions developed for a previous project that have been incorporated to the push_swap program, without the need to implement them again. This project has its own Makefile, which is compiled through the Makefile of the push_swap program.
- **libft**/printf/*.c	: Ft_printf project. Contains all necessary functions for the use of the ft_printf function, a (pseudo)copy of the printf function in stdio.h library. Additional scripts have been added to this project to accommodate the printing of float values, not required for the ft_printf project.

##### src/

- **src**/main.c					: Point of execution. With some auxiliary functions, this script is the one that kickstarts the logic of the program.
- **src/errors**/error_handler.c	: This script carries the logic of printing out errors, with the use of the t_error enum.
- **src/operations**/*.c			: Contains the scripts for the push, swap, rotate, and reverse rotate operations to the stacks.
- **src/parser**/parser.c			: This script handles the parsing logic. It processes a variable number of arguments passed to the program and interprets the strings as either flags or the array of integers that will comprise the stack.
- **src/sorting**/*.c				: Contains the scripts for the simple, medium, and complex sorting algorithms.
- **src/utils**/*.c					: Auxiliary logic necessary for the program. Contains the scripts to print out the bench, clean up any unused arrays or stacks (frees memory), and handle the t_options struct logic and the t_stack and t_node structs's logic.

#### Algorithm steps

0. Initialization of variables
1. Check number of arguments
2. Parse flags
3. Parse numbers into array of ints
4. Check for duplicates
5. Create new sorted array
6. Initialize stack_a and fill with array of ints as values and sorted array of ints as indexes
7. Compute disorder
8. Select sorting strategy and execute sorting algorithm
9. Check if benchmark was selected
10. Free memory

```c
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

	stack_a = NULL;
	size = 0;
	disorder = 0.0;
	err = SUCCESS;
	options = initialize_options();

	/* =========================================
	   1. ARGUMENT VALIDATION
	========================================= */

	if (argc < 2)
		return (print_invalid_input(argv[0]));

	/* =========================================
	   2. PARSE FLAGS
	========================================= */

	index = parse_flags(argv, options);

	if (index < 0)
		return (print_err(err));

	/* =========================================
	   3. PARSE NUMBERS
	========================================= */

	original_arr = parse_numbers(argv, index, &err, &size);

	if (err < 0)
		return (print_err(err));

	/* =========================================
	   4. CHECK DUPLICATES
	========================================= */

	err = check_duplicates(original_arr, size);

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
	   7. COMPUTE DISORDER
	========================================= */

	disorder = compute_disorder(stack_a, size);

	/* =========================================
	   8. SELECT STRATEGY
	========================================= */

	select_strategy(stack_a, options, disorder);

	/* =========================================
	   9. BENCHMARK
	========================================= */

	if (options->bench == 1)
		print_bench(disorder * 100 / 100, options);

	/* =========================================
	   10. MEMORY CLEANUP
	========================================= */
	free_stack(stack_a);
	stack_a = NULL;

	free(original_arr);
	original_arr = NULL;

	free(sorted_arr);
	sorted_arr = NULL;

	/* =========================================
	   PROGRAM END
	========================================= */

	ft_printf("PROGRAM END");

	return (0);
}
```

#### Error handling

The exit code can be viewed with the bash command `echo $?` after executing the program.

| Error code	| Name		| Description	|
| 	:---:		| :---		| :---			|
| 0				| SUCCESS	| Expected exit code. All worked correctly.	|
| 1				| ERR_INVALID_INPUT	| Missing or invalid parameters when executing the program.	|
| 2				| ERR_MEMORY	| There was an error when allocating memory for the stack.	|
| 3				| ERR_DUPLICATE	| Duplicate numbers found in array of integers.	|
| 4				| ERR_NO_NUMBERS	| Array of integers contains something that is not a decimal number.	|
| 5				| ERR_INVALID_FLAG	| Flag was misspelled or is incorrect. *	|

\* Flags are expected in a specific order. Altering this order will be considered an error and will return exit code 5 on stderr.

### Instructions

Information about compilation, installation, and/or execution.

### Resources

References related to the topic and use of AI.


## TO DO

Pending tasks:

- Separate logic in main into auxiliary functions
	- Reduce number of variables in main()
	- Update error_handler.c file to carry main() logic
- Test functioning with different cases
- Use linux checker
- Print decimals in correct format (currently 0.0000000% but should be 00.00%)

### Tests DONE

#### SUCCESS

##### Error handling

- `./push_swap` -> OK, returns program name and stops execution with exit code 1 (ERR_INVALID_INPUT).
- `./push_swap 1 2 3 3` -> OK, returns "Error\n" and exit code 3 (ERR_DUPLICATE).

##### Program execution

- `./push_swap 0`-> OK. No moves printed. Bench prints out Adaptive / O(n2) and 0% disorder metric.
- `./push_swap 0 1`-> OK. No moves printed. Bench prints out Adaptive / O(n2) and 0% disorder metric.
- `./push_swap 0 1 2`-> OK. No moves printed. Bench prints out Adaptive / O(n2) and 0% disorder metric.
- `./push_swap --simple 3 2 1`-> OK. Forcing simple algorithm works perfectly. Sorts in 2 moves.
- `ARG="4 67 3 87 23"; ./push_swap --bench --adaptive $ARG 2>bench.txt` -> OK. A function has been added called ft_printf_err to print out bench in stderr.

#### FAIL

##### Error handling

- `./push_swap hello` -> KO, returns "Error\n" BUT exit code is 0, not 4 (ERR_NO_NUMBERS).
- `./push_swap --brench`-> KO, returns "Error\n" BUT exit code is 0, not 5 (ERR_INVALID_FLAG).
- `./push_swap 0 1 2 3 4 5 6 7 8 9 10 --bench` -> KO, returns "Error\n" BUT exit code is 3 (ERR_DUPLICATE), not 4 (ERR_NO_NUMBERS).

##### Program execution

- ` % ./push_swap --bench 0 1 2 3`-> KO. Makes two moves, but array is already sorted.
- ...
- `/push_swap 0 1 2 3 4 5 6 7 8 9 10` -> KO. Disorder metric OK, Strategy Adaptive (On2) OK, BUT prints 16 moves (8 pb and 8 pa) for a sorted array.
- `./push_swap 3 2 1`-> KO. Makes 11 moves, but the program should choose a --simple strategy (2 moves).
- `./push_swap --medium 3 2 1` -> KO. Makes 9 moves, but the program should force "sort-three" strategy.
- `./push_swap --complex 3 2 1 `-> KO. Makes 11 moves, but the program should force "sort-three" strategy.
- `ARG="4 67 3 87 23"; ./push_swap --adaptive $ARG | wc -l`-> KO (Performance). Example in subject. It works correctly but performs 29 moves against the 13 in the example.
- ` shuf -i 0-9999 -n 500 > args.txt ; ./push_swap $(cat args.txt) | wc -l`-> KO (Performance). Example in subject. It works correctly but performs 34889 moves against the 6784 in the example.
- COMPLEX ALGORITHM! Does too many moves, for 500 we get a better result with medium than with complex (5000 vs 37000 aprox).

### Checker linux (examples to execute)

`./push_swap --bench --complex $(cat args_100.txt) | ./checker_linux $(cat args_100.txt)`-> we need a .txt that contains a list of numbers and check with pipe checker. -> TODO DA OK :)


### Inner testing [PARA IRENE]

1. Compile makefile for testers (bash)
	- `test_operations` -> test all operations and sorting algorithms
	- `test_parser` -> test parser functions
	- `test_utils` -> test util auxiliary functions
	- `test_bench` -> test bench functions
	- `test_stack` -> test stack functions
	- `test` -> test all of the above (note that if one test fails, the execution of the tests stops)

2. Compile makefile for debugged main (bash)
	- `make all` -> to compile the whole program
	- `./push_swap [--BENCH] [--FLAG] "array of ints"` -> to execute the program

	LIVE CODING: Nos van a pedir crear una flag para imprimir el número total de operaciones (SOLO), sin los movimientos. Ya tenemos el sistema creado, pero para tenerlo en cuenta.

