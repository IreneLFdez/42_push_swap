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
int	print_err(t_error err)
{
	if (err != ERR_INVALID_INPUT)
		write(2, "Error\n", 6);
	return (-err);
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

/// @brief Checks if number string is in range (MIN and MAX integers).
/// @param s String to check (already verified that contains a signed int).
/// @return 1 if number string is in range, 0 if not.
int	in_range(char *s)
{
	long	num;

	num = ft_atoi(s);
	if (ft_strncmp(s, "0", 2) != 0 && num == 0)
		return (0);
	return (1);
}

/// @brief Checks if string contains only digits.
/// @param s String to check.
/// @return 1 if string is signed integers or a space, 0 if not.
int	is_valid_number(char *s)
{
	int		i;

	i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (!ft_isdigit(s[i++]))
			return (0);
	}
	if (!in_range(s))
		return (0);
	return (1);
}

/// @brief Checks if an array of strings contains valid digits.
/// @param s Array of strings to check.
/// @return 1 if all strings are either signed integers, 0 if not.
int	is_numeric_arr(char **s)
{
	int	i;

	if (!s || !*s)
		return (0);
	i = 0;
	while (s[i])
		if (!is_valid_number(s[i++]))
			return (0);
	return (1);
}
