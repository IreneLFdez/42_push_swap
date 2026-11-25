/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:06:19 by helemart          #+#    #+#             */
/*   Updated: 2026/11/16 14:06:31 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

/// @brief Prints out error in terminal and returns error number.
/// @param err t_error enum for error types.
/// @return Integer unsigned value of error.
int	print_err(t_error err, char *s)
{
	if (err == ERR_INVALID_INPUT)
		print_invalid_input(s);
	else
		write(2, "Error\n", 6);
	return (-err);
}

/// @brief Prints out invalid input error in terminal and returns error number.
/// @param s string to print out.
/// @return Integer unsigned value of invalid input error.
int	print_invalid_input(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		write(2, &s[i++], 1);
	write(2, "\n", 1);
	return (-ERR_INVALID_INPUT);
}

/// @brief Checks if there are duplicates in an array of integers.
/// @param nums Array of integers to check.
/// @param size Size of array.
/// @return Error code.
int	check_duplicates(int *nums, int size)
{
	int	i;
	int	j;

	if (!nums)
		return (ERR_INVALID_INPUT);
	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < i)
		{
			if (nums[i] == nums[j])
				return (ERR_PARSING);
			j++;
		}
		i++;
	}
	return (SUCCESS);
}

/// @brief Checks if string contains only digits.
/// @param s String to check.
/// @return 1 if chars in the string are either digit or space, 0 if not.
int	is_numeric(char *s)
{
	int	i;

	i = 0;
	if (!s || !s[0])
		return (0);
	while (s[i])
	{
		if (!ft_isdigit(s[i]) && s[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}
