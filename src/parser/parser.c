/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:03:18 by helemart          #+#    #+#             */
/*   Updated: 2026/11/16 14:03:24 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Checks if string is a valid flag.
/// @param s String to check.
/// @return Integer corresponding to selected flag or -1 on error.
int	is_flag(char *s)
{
	if (!s)
		return (-1);
	if (ft_strncmp(s, "--adaptive", 11) == 0)
		return (0);
	if (ft_strncmp(s, "--simple", 9) == 0)
		return (1);
	if (ft_strncmp(s, "--medium", 9) == 0)
		return (2);
	if (ft_strncmp(s, "--complex", 10) == 0)
		return (3);
	if (ft_strncmp(s, "--bench", 8) == 0)
		return (4);
	if (is_valid_number(s) || is_numeric_arr(ft_split(s, ' ')))
		return (5);
	return (-1);
}

/// @brief Fills options struct with selected flags.
/// @param argv Parameters entered to the program.
/// @param options Struct that will be updated with information found in argv.
/// @return Index where array of numbers starts in argv.
int	parse_flags(char **argv, t_options *options)
{
	int	flag;
	int	index;
	int	dup_flag;

	index = 1;
	dup_flag = 0;
	while (argv[index] && index < 3)
	{
		flag = is_flag(argv[index]);
		if (flag == 5)
			break ;
		if (flag == 4 && options->bench == 1)
			return (ERR_PARSING);
		if (flag == 4)
			options->bench = 1;
		else if (flag >= 0 && flag <= 3 && dup_flag == 0)
		{
			options->strategy = flag;
			dup_flag = 1;
		}
		else
			return (ERR_PARSING);
		index++;
	}
	return (index);
}

/// @brief Finds index of correct position for a given value in the stack.
/// @param value Value we are searching.
/// @param sorted_arr Array of sorted integers to search.
/// @param size Size of array.
/// @return Index of value in sorted array or -1 if not found.
int	find_index(int value, int *sorted_arr, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		if (sorted_arr[i] == value)
			return (i);
		i++;
	}
	return (-1);
}

/// @brief Parses numbers from multiple parameters to array of integers.
/// @param argv Parameters passed to program.
/// @param index Index where array starts (skip flags).
/// @param size Size of array (by reference).
/// @return Array of integers or NULL on error.
int	*parse_numbers(char **argv, int index, int *size)
{
	int		i;
	int		j;
	int		*arr_nums;
	char	**split;

	i = 0;
	*size = count_numbers(argv, index);
	arr_nums = (int *) malloc ((*size) * sizeof(int));
	if (*size == 0 || !arr_nums)
		return (free(arr_nums), NULL);
	while (argv[index])
	{
		split = ft_split(argv[index], ' ');
		if (!split)
			return (free(arr_nums), NULL);
		j = 0;
		if (!is_numeric_arr(split))
			return (free(arr_nums), free_split(split), NULL);
		while (split[j])
			arr_nums[i++] = ft_atoi(split[j++]);
		free_split(split);
		index++;
	}
	return (arr_nums);
}

/// @brief Parses array of numbers and validates flags.
/// @param argv Parameters passed to program (flags and integers).
/// @param options Struct that stores flags information.
/// @param size Size of array (by reference).
/// @return Array of integers or NULL on error.
int	*parser(char **argv, t_options *options, int *size)
{
	int	index;
	int	*original_arr;

	if (!options || !argv)
		return (NULL);
	index = parse_flags(argv, options);
	if (index < 1)
		return (NULL);
	original_arr = parse_numbers(argv, index, size);
	if (!original_arr)
		return (NULL);
	if (check_duplicates(original_arr, *size))
		return (free(original_arr), NULL);
	return (original_arr);
}
