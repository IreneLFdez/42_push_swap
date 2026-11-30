*This project has been created as part of the 42 curriculum by ilopez-f and helemart*

# push_swap

## Because Swap_push doesn’t feel as natural

### Description

For this project, you must write a program named push_swap that calculates and displays the shortest sequence of instructions needed to sort the received list of integers using two stacks and specific operations.

#### Structure

The program is divided into several folders that help maintain a cohesion with the information they handle. The following is a description of the main categories:

##### include/
- **include**/push_swap.h	: Header file. Contains the libraries, structs, and enums used in the program, as well as the prototypes for all functions in the /src folder.

##### libft/

- **libft**/*.c				: Libft project. Contains auxiliary functions developed for a previous project that have been incorporated to the push_swap program, without the need to implement them again. This project has its own Makefile, which is compiled through the Makefile of the push_swap program.
- **libft**/printf/*.c		: Ft_printf project. Contains all necessary functions for the use of the ft_printf function, a (pseudo)copy of the printf function in stdio.h library. Additional scripts have been added to this project to accommodate the printing of float values, not required for the ft_printf project.
- **libft**/get_next_line/*.c	: Get_next_line project. Contains all necessary functions for the use of get_next_line function.

##### src/

- **src**/main.c					: Point of execution. With some auxiliary functions, this script is the one that kickstarts the logic of the program.
- **src/errors**/error_handler.c	: This script carries the logic of printing out errors, with the use of the t_error enum.
- **src/operations**/*.c			: Contains the scripts for the push, swap, rotate, and reverse rotate operations to the stacks.
- **src/parser**/parser.c			: This script handles the parsing logic. It processes a variable number of arguments passed to the program and interprets the strings as either flags or the array of integers that will comprise the stack.
- **src/sorting**/*.c				: Contains the scripts for the simple, medium, and complex sorting algorithms. An additional script has been added for "effective" sorting, which forces more effective sorting algorithms to arrays of 5 or less integers, ignoring the disorder metric.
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

#### Selected Algorithms Justification

- **Simple Algorithm — Selection Sort (O(n²))**:
This algorithm repeatedly locates the current minimum in stack `a`, rotates it to the top via the shortest path (`ra` or `rra`), and pushes it to stack `b` (`pb`) until only three elements remain. Selection sort is easy to verify and maintain for small inputs or explicit `--simple` executions.

- **Medium Algorithm — Chunk / Range-Based Sort (O(n√n))**:
A sliding-window chunk sort was chosen instead of a classic array-based bucket sort or fixed closed partitions, proving more efficient because advancing a dynamic upper bound (`i + chunk_size`) as elements are pushed to stack `b` avoids getting stuck rotating the stack in search of the last isolated elements of a fixed block, and conditional `rb`/`rr` rotations allow overlapping moves on `a` and `b` in a single instruction, reducing the total number of operations while keeping complexity within $O(n√{n})$.

	- **Chunk Size Formula Justification**:
The base integer square root $√{n}$ is computed via `(chunk_size + 1) <= a->size / (chunk_size + 1)` to stay within $O(n√{n})$ without overflows or external math functions. A scale proportional to $√{n}$ balances search rotations in `a` against maximum-extraction rotations in `b`, and applying `* 3 / 2` ($n \le 100$) or `* 4 / 3` ($n > 100$) slightly widens the active window to reduce redundant `ra`/`rra` moves in practice.

- **Complex Algorithm — Radix Sort (O(n log n)**):
Using a bit-based LSD radix approach over normalized value indices delivers consistent $O(n \log n)$ scaling in terms of stack operations. Each bit pass processes every element deterministically using push and rotate operations without relying on input-sensitive pivots, ensuring reliable operation counts for large inputs such as 100 and 500 elements.


#### Program logic

```c
int	main(int argc, char **argv)
{
	int			index;
	int			*original_arr;
	int			*sorted_arr;
	int			size;
	double		disorder;
	t_error		err;
	t_stack		*stack_a;
	t_options	*options;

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
		return (print_err(ERR_PARSING));

	/* =========================================
	   3. PARSE NUMBERS
	========================================= */

	original_arr = parse_numbers(argv, index, &size);

	if (!original_arr)
		return (print_err(ERR_PARSING));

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
		print_bench(disorder, options);

	/* =========================================
	   10. MEMORY CLEANUP
	========================================= */
	free_stack(stack_a);
	stack_a = NULL;

	free_options(options);
	options = NULL;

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

#### Bonus

For the bonus part of this project we were asked to recreate the **checker program** that is provided by default with the subject.

The `checker` program takes stack `a` as an argument in the form of a list of integers. If no argument is given, the program terminates and displays nothing. During execution, checker will wait for and read a list of instructions, and the program will execute them using the stack received as an argument. If, after executing all the instructions, stack `a` is sorted and stack `b` is empty, then checker will display `OK` on `stdout`. In any other case, it must display `KO` on `stdout`. In case of an error, it must display `Error` followed by a \n on `stderr`.

#### Error handling

The exit code can be viewed with the bash command `echo $?` after executing the program.

| Error code	| Name		| Description	|
| 	:---:		| :---		| :---			|
| 0				| SUCCESS	| Expected exit code. All worked correctly.	|
| 1				| ERR_INVALID_INPUT	| Missing or invalid parameters when executing the program.	|
| 2				| ERR_MEMORY	| There was an error when allocating memory for the stack or the arrays.	|
| 3				| ERR_PARSING	| Error when parsing arguments: Duplicate numbers were found in array of integers. Array of integers contains something that is not a decimal number. Flag is misspelled or is incorrect.	|

### Instructions

Information about compilation, installation, and/or execution.

#### Compilation

The project uses a Makefile to automate the compilation process. It compiles all source files, manages object files, and links the external Libft library to generate the final executable.

The Makefile uses the following configuration:

- **NAME**: Name of the final executable (`push_swap`).
- **CC**: C compiler (`cc`).
- **CFLAGS**: Compilation flags (`-Wall -Wextra -Werror`), enabling compiler warnings and treating them as errors.
- **G**: Debugging flag (`-g`), which includes debugging information in the object files.
- **INCLUDES**: Directories containing the header files (`include/` and `libft/`).
- **LIBFT**: Path to the compiled Libft static library (`libft/libft.a`).
- **SRC_DIR**: Directory containing the source files (`src/`).
- **OBJ_DIR**: Directory where the compiled object files (`.o`) are stored (`obj/`).

The source files are listed in the `SRCS` variable. The `OBJS` variable automatically converts their paths from `.c` source files to `.o` object files, preserving the directory structure inside `obj/`.

For example:

- `src/main.c` becomes `obj/main.o`.
- `src/parser/parser.c` becomes `obj/parser/parser.o`.
- `src/sorting/simple_sort.c` becomes `obj/sorting/simple_sort.o`.

The Makefile creates the necessary directories automatically using `mkdir -p`, so there is no need to create the object directory structure manually.

#### Makefile rules

The following commands are available:

| Command | Description |
| :--- | :--- |
| `make` or `make all` | Compiles the project and generates the `push_swap` executable. |
| `make clean` | Removes the object files and invokes `make clean` inside the Libft directory. |
| `make fclean` | Performs `clean`, removes the executable, and invokes `make fclean` inside the Libft directory. |
| `make re` | Performs a complete recompilation by executing `fclean` followed by `all`. |
| `make bonus` | Compiles the bonus project (checker program) and generates the `checker`executable. |

The compilation process follows these steps:

1. Checks whether the Libft static library (`libft/libft.a`) exists. If it does not, the Libft Makefile is executed to compile it.
2. Compiles each source file in `src/` into its corresponding object file inside `obj/`.
3. Links all object files together with `libft/libft.a`.
4. Generates the final executable named `push_swap`.

The `.PHONY` declaration ensures that `all`, `clean`, `fclean`, and `re` are treated as Makefile commands rather than filenames.

#### Execution

Once compiled, the program can be executed from the project root directory:

```bash
./push_swap <numbers>
```

For example:

```bash
./push_swap 4 67 3 87 23
```

The program also accepts multiple arguments containing numbers, as well as supported flags that modify its behaviour.

```bash
./push_swap --bench --medium 4 67 3 87 23
```

The output consists of the stack operations required to sort the input numbers. These operations can be used by the checker program to verify that the resulting stack is correctly sorted.

#### Checker

After executing `make bonus` to compile the checker program into an executable `checker`, we can test it via the two following syntaxes:

##### Check push_swap output

When executing both programs with a pipe `|` command, the output will either be OK or KO, depending on whether the push_swap program sorted the stack correctly or not, respectively, or it will output "Error" on any other case (e.g. duplicate numbers, parameter bigger than MAX_INT or not a decimal number, etc.).

```bash
./push_swap 5 4 3 2 1 | ./checker 5 4 3 2 1
```

##### Use checker on its own

We can also execute the checker program on its own. In this case, the program expects an input from the user: each step taken to sort the stack. So this syntax:

```bash
./checker 5 4 3 2 1
```

will stop execution until the user inputs a movement, for example, `sa`. After pressing enter, the move will be registered and processed by the program. The user may enter as many moves as they wish. For example:

```bash
./checker 5 4 3 2 1
rra
pb
rra
pb
sa
rra
pa
pa
```

after the user is done entering moves, the only thing required to finish the program's execution is to press `Ctrl+D`. After this command, the checker program will output either OK, KO, or Error, based on the user's input. In the example above, it should print out OK.


#### Valgrind check

To check for memory leaks, the following valgrind command can be executed:

```bash
 valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap <numbers>
```

### Resources

References related to the topic and use of AI.

#### AI use

AI has been used to understand the logic of the function read() from the library <unistd.h> when executing two programs using pipes.

#### Libraries used

##### <unistd.h>

Used for the functions write() and read(). The latter one used for the bonus part of the project.

##### <stdlib.h>

Used for memory allocation, i.e. functions malloc() and free().

##### <limits.h>

Used to check the INT_MAX and INT_MIN values for parsing.


### Contributions

#### ilopez-f

- Operations
- Sorting algorithms

#### helemart

- Parsing
- Bench
- Checker
