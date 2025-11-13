/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rheidary <rheidary@student.42vienna.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 16:50:24 by rheidary          #+#    #+#             */
/*   Updated: 2025/07/07 21:32:39 by rheidary         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_line(char *leftovers, int n_pos)
{
	char	*buffer;
	int		i;
	int		len;

	len = ft_strlen(leftovers);
	buffer = malloc(sizeof(char) * len + 1);
	if (!buffer)
		return (NULL);
	i = 0;
	while (i < n_pos)
	{
		buffer[i] = leftovers[i];
		i++;
	}
	buffer[i] = '\0';
	return (buffer);
}

char	*extract_leftovers(char *leftovers, int n_pos)
{
	char	*buffer;
	int		i;
	int		j;

	i = 0;
	if (!leftovers)
		return (NULL);
	while (leftovers[n_pos + i] != '\0')
		i++;
	buffer = malloc(sizeof(char) * i + 1);
	if (!buffer)
		return (NULL);
	j = 0;
	while (j < i)
		buffer[j++] = leftovers[n_pos++];
	buffer[j] = '\0';
	return (free (leftovers), buffer);
}

char	*ft_resize(char *read_string, char *read_buffer, int times_read)
{
	char	*buffer;

	if (times_read <= BUFFER_SIZE && read_string == NULL)
	{
		read_string = malloc(BUFFER_SIZE + 1);
		if (!read_string)
			return (NULL);
		ft_strcpy(read_string, read_buffer, 0);
		read_string[BUFFER_SIZE] = '\0';
		return (read_string);
	}
	buffer = malloc(times_read);
	if (!buffer)
		return (free(read_string), NULL);
	ft_strcpy(buffer, read_string, 0);
	free(read_string);
	read_string = malloc(times_read + 1);
	if (!read_string)
		return (NULL);
	ft_strcpy(read_string, buffer, 0);
	ft_strcpy(read_string, read_buffer, times_read);
	read_string[times_read] = '\0';
	free(buffer);
	return (read_string);
}

char	*get_line(char *read_string, int fd)
{
	int		ret_val;
	char	read_buffer[BUFFER_SIZE + 1];
	int		times_read;

	times_read = 0;
	if (ft_strlen(read_string))
		times_read += ft_strlen(read_string);
	while (1)
	{
		ret_val = read(fd, read_buffer, BUFFER_SIZE);
		if (ret_val == -1)
			return (free (read_string), NULL);
		times_read += ret_val;
		read_buffer[ret_val] = '\0';
		if (ret_val == 0)
			return (read_string);
		read_string = ft_resize(read_string, read_buffer, times_read);
		if (read_string == NULL)
			return (NULL);
		if (has_new(read_string) >= 0)
			return (read_string);
	}
}

char	*get_next_line(int fd)
{
	static char	*leftovers;
	char		*line_read;
	int			n_pos;

	if (fd < 0 || BUFFER_SIZE < 1 || BUFFER_SIZE > 8192000)
		return (NULL);
	leftovers = get_line(leftovers, fd);
	if (leftovers == NULL)
		return (NULL);
	n_pos = has_new(leftovers);
	if (n_pos++ >= 0)
	{
		line_read = extract_line(leftovers, n_pos);
		leftovers = extract_leftovers(leftovers, n_pos);
	}
	else
	{
		line_read = leftovers;
		leftovers = NULL;
		if (!ft_strlen(line_read))
			return (free (line_read), NULL);
	}
	return (line_read);
}

// #include <fcntl.h>
// #include <stdio.h>
// #include <string.h>
// int main()
// {
// 	int fd = open("test.txt", O_RDONLY);
//     char *line;
// 	int i = 0;
// 	while ((line = get_next_line(fd)))
// 	{
// 		printf("%s", line);
// 		free(line);
// 		i++;
// 	}
// 	close(fd);
//     return 0;
// }