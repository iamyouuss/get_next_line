/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yghergho <yghergho@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-12-04 12:05:45 by yghergho          #+#    #+#             */
/*   Updated: 2025-12-04 12:05:45 by yghergho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

int	is_line(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n' || str[i] == '\0')
			return (1);
		i++;
	}
	return (0);
}

void	update_static(char *str)
{
	int	i;
	int	j;

	i = 0;
	while (str[i] != '\n' && str[i] != '\0')
		i++;
	if (str[i] == '\n')
		i++;
	j = 0;
	while (str[i])
	{
		str[j] = str[i];
		i++;
		j++;
	}
	while (j < BUFFER_SIZE)
	{
		str[j] = '\0';
		j++;
	}
}

void	clear_static(char *buffer)
{
	int	i;

	i = 0;
	while (buffer[i])
	{
		buffer[i] = '\0';
		i++;
	}
}

char	*read_and_add(char *line, char *buffer, int fd)
{
	ssize_t	bytes;

	bytes = 1;
	while (is_line(line) == 0 && bytes)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
		{
			clear_static(buffer);
			free(line);
			return (NULL);
		}
		buffer[bytes] = '\0';
		line = add_to_line(line, buffer);
		if (!line)
			return (NULL);
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE + 1];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	line = ft_strdup(buffer);
	if (!line)
		return (NULL);
	line = read_and_add(line, buffer, fd);
	if (!line)
		return (NULL);
	update_static(buffer);
	if (line[0] == '\0')
	{
		free(line);
		return (NULL);
	}
	return (line);
}

// int	main(void)
// {
// 	int	fd;

// 	fd = open("bible.txt", O_RDONLY);
// 	char	*line = get_next_line(fd);
// 	while (line)
// 	{
// 		__builtin_printf("%s", line);
// 		line = get_next_line(fd);
// 	}
// 	__builtin_printf("%s", line);
// }