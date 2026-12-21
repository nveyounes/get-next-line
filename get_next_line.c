/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:42:57 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/21 13:03:50 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*ft_strdup(const char *s)
{
	size_t	len;
	char	*ptr;

	len = ft_strlen(s);
	ptr = malloc((len + 1) * sizeof(char));
	if (!ptr)
		return (NULL);
	while (*s)
	{
		*ptr = *s;
		ptr++;
		s++;
	}
	*ptr = '\0';
	return (ptr - len);
}

void extract_line(char **holder, char **to_return)
{
	int len;
	int i;
	char *temp_holder;
	
	i = 0;
	if ((len = is_there_line(*holder)) == 0)
		len = ft_strlen(*holder);
	*to_return = malloc(len + 1);
	if (!to_return)
		return;	
	while (i < len)
	{
		(*to_return)[i] = (*holder)[i];
		i++;
	}
	(*to_return)[len] = '\0';
	temp_holder = *holder;
	*holder = ft_substr(*holder, len);
	free(temp_holder);
}

void add_data(int fd, char **to_return, char **holder)
{
	char *buff;
	ssize_t read_bytes;
	char *temp_holder;
	
	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
	{
		free(*holder);
		*holder = NULL;
		return;
	}
	read_bytes = read(fd, buff, BUFFER_SIZE);
	read_bytes = read(fd, buff, BUFFER_SIZE);
	if (read_bytes < 0)
	{
   		 free(buff);
    	return;
	}
buff[read_bytes] = '\0';
	if (!*holder)
		*holder = ft_strdup("");
	while (read_bytes > 0)
	{
		temp_holder = *holder;
		*holder = ft_strjoin(temp_holder, buff);
		free(temp_holder);
		if (!*holder)
		{
   			 free(buff);
  	  		 return;
		}
		if (is_there_line(buff) != 0)
			break;
		read_bytes = read(fd, buff, BUFFER_SIZE);
		buff[read_bytes] = '\0';
	}
	free(buff);
	if (read_bytes == 0 && !**holder)
	{
		free(*holder);
		*holder = NULL;
		return;
	}
	extract_line(holder, to_return);	
}

char	*get_next_line(int fd)
{
	static char	*holder;
	char *to_return;
	
	to_return = NULL;
	add_data(fd, &to_return, &holder);
	if (!holder) 
	{
		free(to_return);
		free(holder);
		to_return = NULL;
		holder = NULL;
	}
	return (to_return);
}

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