/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rheidary <rheidary@student.42vienna.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 20:18:19 by rheidary          #+#    #+#             */
/*   Updated: 2025/07/06 21:21:16 by rheidary         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
}

int	has_new(char *read_string)
{
	int	i;

	i = 0;
	while (read_string[i] != '\0')
	{
		if (read_string[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

char	*ft_strcpy(char *destination, char *origin, int mode)
{
	int	i;

	i = 0;
	if (mode == 0)
	{
		while (origin[i] != '\0')
		{
			destination[i] = origin[i];
			i++;
		}
		destination[i] = '\0';
	}
	else
	{
		while (origin[i] != '\0')
		{
			destination[mode - ft_strlen(origin)] = origin[i];
			i++;
			mode++;
		}
	}
	return (destination);
}
