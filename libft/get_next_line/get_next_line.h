/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 12:39:00 by helemart          #+#    #+#             */
/*   Updated: 2026/10/16 12:39:20 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// --- 1. Guards ---
#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

// --- 2. System Headers ---
# include <unistd.h>
# include <stdlib.h>

// --- 3. Macros ---
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

// --- 4. Function Prototypes (Declarations) ---
char	*get_next_line(int fd);

void	*free_null(char **buffer1, char **buffer2);
void	*read_line(int fd, char **stash, char **buffer, ssize_t *bytes_read);
void	*append_line(ssize_t bytes_read, char **stash);

char	*ft_strdup_gnl(const char *s);
char	*ft_strjoin_gnl(const char *s1, const char *s2);
char	*ft_substr_gnl(const char *s, unsigned int start, size_t len);
void	*ft_calloc_gnl(size_t total_bytes);
int		search(const char *s, int c);

#endif
