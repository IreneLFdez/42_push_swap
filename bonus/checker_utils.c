/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 18:33:48 by helemart          #+#    #+#             */
/*   Updated: 2026/11/30 12:49:19 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

void	free_stacks(t_stack *stack_a, t_stack *stack_b)
{
	if (stack_a)
		free_stack(stack_a);
	if (stack_b)
		free_stack(stack_b);
}

int	count_numbers_checker(char **str)
{
	int	count;
	int	flag;
	int	i;
	int	j;

	i = 0;
	count = 0;
	while (str[i])
	{
		j = 0;
		flag = 0;
		while (str[i][j])
		{
			if (str[i][j] != ' ' && flag == 0)
			{
				flag = 1;
				count++;
			}
			else if (str[i][j] == ' ')
				flag = 0;
			j++;
		}
		i++;
	}
	return (count);
}

t_stack	*create_stack_checker(int *arr, int size)
{
	int		*sorted_arr;
	t_stack	*stack_a;

	sorted_arr = sort_array(arr, size);
	stack_a = fill_stack(arr, sorted_arr, size);
	free(sorted_arr);
	return (stack_a);
}

int	perform_operation(t_stack *stack_a, t_stack *stack_b, char *move,
			t_options *options)
{
	if (ft_strncmp("sa\n", move, 3) == 0)
		sa(stack_a, options, 0);
	else if (ft_strncmp("sb\n", move, 3) == 0)
		sb(stack_b, options, 0);
	else if (ft_strncmp("ss\n", move, 3) == 0)
		ss(stack_a, stack_b, options);
	else if (ft_strncmp("pa\n", move, 3) == 0)
		pa(stack_a, stack_b, options);
	else if (ft_strncmp("pb\n", move, 3) == 0)
		pb(stack_a, stack_b, options);
	else if (ft_strncmp("ra\n", move, 3) == 0)
		ra(stack_a, options, 0);
	else if (ft_strncmp("rb\n", move, 3) == 0)
		rb(stack_b, options, 0);
	else if (ft_strncmp("rr\n", move, 3) == 0)
		rr(stack_a, stack_b, options);
	else if (ft_strncmp("rra\n", move, 4) == 0)
		rra(stack_a, options, 0);
	else if (ft_strncmp("rrb\n", move, 4) == 0)
		rrb(stack_b, options, 0);
	else if (ft_strncmp("rrr\n", move, 4) == 0)
		rrr(stack_a, stack_b, options);
	else
		return (0);
	return (1);
}

/// @brief Performs operations based on move output of push_swap program.
/// @param stack_a Stack to operate.
/// @return 0 on success or error type.
int	sort_stack_checker(t_stack *stack_a, t_stack *stack_b)
{
	int			exit;
	char		*move;
	t_options	*options;

	exit = 0;
	options = initialize_options();
	options->checker = 1;
	while (!exit)
	{
		move = get_next_line(STDIN_FILENO);
		if (!move)
			exit = 1;
		else
			if (!perform_operation(stack_a, stack_b, move, options))
				return (write(2, "Error\n", 6), free(move), free_options(options), -ERR_INVALID_INPUT);
		free(move);
	}
	free_options(options);
	if (is_sorted(stack_a) && stack_b->size == 0)
		return (write(1, "OK\n", 3), 0);
	else if (!is_sorted(stack_a) || stack_b->size != 0)
		return (write(1, "KO\n", 3), 0);
	else
		return (write(2, "Error\n", 6), -ERR_INVALID_INPUT);
}
