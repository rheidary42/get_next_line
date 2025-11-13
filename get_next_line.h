/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rheidary <rheidary@student.42vienna.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 16:51:24 by rheidary          #+#    #+#             */
/*   Updated: 2025/07/06 21:20:51 by rheidary         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# if BUFFER_SIZE > 8192000
#  error "Buffer size too large"
# endif

# include <unistd.h>
# include <stdlib.h>

//get_next_line.c
char	*get_next_line(int fd);
char	*get_line(char *read_string, int fd);
char	*ft_resize(char *read_string, char *read_buffer, int times_read);
char	*extract_leftovers(char *leftovers, int n_pos);
char	*extract_line(char *leftovers, int n_pos);
//get_next_line_utils
char	*ft_strcpy(char *destination, char *origin, int mode);
int		has_new(char *read_string);
int		ft_strlen(char *str);

#endif