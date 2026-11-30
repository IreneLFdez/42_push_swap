/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:10:15 by helemart          #+#    #+#             */
/*   Updated: 2026/11/26 16:10:17 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

int	main(int argc, char **argv)
{
	t_stack	*stack_a;
	t_stack	*stack_b;
	int		*arr;
	int		result;
	int		size;

	if (argc < 2 || !argv[1])
		exit(-ERR_INVALID_INPUT);
	size = 0;
	arr = parse_numbers(argv, 1, &size);
	if (!arr)
		return (write(2, "Error\n", 6), -ERR_INVALID_INPUT);
	if (check_duplicates(arr, size))
		return (free(arr), -ERR_PARSING);
	stack_a = create_stack_checker(arr, size);
	free(arr);
	stack_b = initialize_stack();
	if (!stack_a || !stack_b)
		return (free_stacks(stack_a, stack_b), -ERR_PARSING);
	result = sort_stack_checker(stack_a, stack_b);
	free_stacks(stack_a, stack_b);
	return (result);
}
