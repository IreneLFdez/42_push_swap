/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilopez-f <ilopez-f@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 16:08:55 by helemart          #+#    #+#             */
/*   Updated: 2026/11/30 12:47:00 by ilopez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// --- 1. Guards ---
#ifndef CHECKER_H
# define CHECKER_H

// --- 2. System Headers ---
# include "../include/push_swap.h"
# include "../libft/get_next_line/get_next_line.h"

// --- 3. Function Prototypes (Declarations) ---
void	free_stacks(t_stack *stack_a, t_stack *stack_b);
int		perform_operation(t_stack *stack_a, t_stack *stack_b, char *move,
			t_options *options);
int		count_numbers_checker(char **str);
int		sort_stack_checker(t_stack *stack_a, t_stack *stack_b);
t_stack	*create_stack_checker(int *arr, int size);

#endif