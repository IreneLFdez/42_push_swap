/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:04:42 by helemart          #+#    #+#             */
/*   Updated: 2026/11/16 14:04:43 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Checks if the values in the stack are already sorted.
/// @param stack Struct from which to extract each node's value and index.
/// @return 1 if stack is sorted, 0 if not.
int	is_sorted(t_stack *stack)
{
	int		i;
	t_node	*node;

	if (!stack || stack->size == 1)
		return (1);
	i = 0;
	node = stack->top;
	while (i < stack->size)
	{
		if (node->index != i)
			return (0);
		i++;
		node = node->next;
	}
	return (1);
}

/// @brief Converts values in stack into array of integers.
/// @param stack Stack struct from which to extract each node's value.
/// @return Array of integer values from stack.
int	*list_to_array(t_stack *stack)
{
	int		i;
	int		*list_to_array;
	t_node	*current_node;

	if (!stack || stack->size <= 0)
		return (NULL);
	i = 0;
	list_to_array = (int *) malloc ((stack->size) * sizeof(int));
	if (!list_to_array)
		return (NULL);
	current_node = stack->top;
	while (current_node)
	{
		list_to_array[i] = current_node->value;
		current_node = current_node->next;
		i++;
	}
	return (list_to_array);
}

/// @brief Counts total numbers passed for array.
/// @param argv Array of strings passed as arguments to program.
/// @param index Index where string of numbers starts (skip flags).
/// @return Total count of numbers in string array.
int	count_numbers(char **argv, int index)
{
	int		count;
	int		flag;
	int		i;

	count = 0;
	if (!*argv)
		return (0);
	while (argv[index])
	{
		i = 0;
		flag = 0;
		while (argv[index][i])
		{
			if (argv[index][i] != ' ' && flag == 0)
			{
				flag = 1;
				count++;
			}
			else if (argv[index][i] == ' ')
				flag = 0;
			i++;
		}
		index++;
	}
	return (count);
}

/// @brief Sorts array of integers ascendingly.
/// @param nums Array of numbers to sort.
/// @param size Size of array.
/// @return Sorted array.
int	*sort_array(int *nums, int size)
{
	int	i;
	int	j;
	int	min;
	int	*nums_sorted;

	i = 0;
	nums_sorted = (int *) malloc (size * sizeof(int));
	if (!nums_sorted)
		return (NULL);
	while (i < size)
	{
		j = 0;
		min = INT_MAX;
		while (j < size)
		{
			if (i == 0 || nums[j] > nums_sorted[i - 1])
			{
				if (nums[j] < min)
					min = nums[j];
			}
			j++;
		}
		nums_sorted[i++] = min;
	}
	return (nums_sorted);
}

/// @brief Computes disorder of array of integers to sort.
/// @param arr Array of integers to check.
/// @param size Size of array.
/// @return Disorder value between 00.00 and 100.00.
double	compute_disorder(t_stack *stack, int size)
{
	int	*arr;
	int	mistakes;
	int	total_pairs;
	int	i;
	int	j;

	arr = list_to_array(stack);
	mistakes = 0;
	total_pairs = 0;
	i = 0;
	if (size == 1)
		return (free(arr), 0);
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			total_pairs++;
			if (arr[i] > arr[j])
				mistakes++;
			j++;
		}
		i++;
	}
	return (free(arr), ((double)mistakes / (double)total_pairs));
}
