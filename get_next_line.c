/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:42:57 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/22 18:07:44 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extracted_line(char **holder)
{
	char	*part;
	int		len;
	char	*temp;

	len = is_there_line(*holder);
	if (!len)
		len = ft_strlen(*holder);
	part = malloc(len + 1);
	if (!part)
		return (free(*holder), *holder = NULL, NULL);
	part = ft_memcpy(part, *holder, len);
	part[len] = '\0';
	if (!is_there_line(*holder))
		return (free(*holder), *holder = NULL, part);
	temp = *holder;
	*holder = ft_substr(*holder, len);
	if (!*holder)
		return (free(temp), free(part), NULL);
	return (free(temp), part);
}

int	append_buffer(char **holder, char *buff)
{
	char	*temp;

	temp = *holder;
	*holder = ft_strjoin(*holder, buff);
	if (!*holder)
	{
		free(temp);
		return (-1);
	}
	free(temp);
	return (1);
}

int	fill_holder(int fd, char **holder)
{
	ssize_t	read_bytes;
	char	*buff;

	if (BUFFER_SIZE > SIZE_MAX - 1)
		return (-1);
	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
		return (-1);
	while (!is_there_line(*holder))
	{
		read_bytes = read(fd, buff, BUFFER_SIZE);
		if (read_bytes <= 0)
			return (free(buff), read_bytes);
		buff[read_bytes] = '\0';
		if (append_buffer(holder, buff) == -1)
			return (free(buff), -1);
	}
	free(buff);
	return (1);
}

char	*get_next_line(int fd)
{
	static char	*holder;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (fill_holder(fd, &holder) == -1)
		return (free(holder), holder = NULL, NULL);
	if (!holder || !*holder)
		return (free(holder), NULL);
	return (extracted_line(&holder));
}
/*
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int fd;
	char *str;

	fd = open("file1.txt", O_RDONLY);

	while ((str = get_next_line(fd)) != NULL)
	{
		printf("---------main---------\n");
		printf("String : <%s>\n", str);
		free(str);
		printf("---------main---------\n");
	}
	return (0);
}
*/