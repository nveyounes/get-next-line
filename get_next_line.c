#include "get_next_line.h"

static char	*ft_find_n(char *buff, char **to_hold, ssize_t bytes)
{
	ssize_t	i;
	char	*str;
	int		len;
    int found;

    found = 0;
	i = 0;
	len = 0;
	while (buff[i])
	{
		if (buff[i] == '\n')
		{
            found = 1;
			i++;
			str = ft_allocator(buff, i);
			break ;
		}
		i++;
	}
	if (buff[i] && bytes - i != 0)
		*to_hold = ft_allocator(buff + i, bytes - i);
	else if (found == 0)
		str = ft_allocator(buff, bytes);
    return (str);
}

static char	*ft_handler(char **to_return, int fd)
{
	char	*buff;
	char	*to_hold;
	ssize_t	bytes;

	buff = malloc(BUFFER_SIZE + 1);
	bytes = read(fd, buff, BUFFER_SIZE);
	*to_return = ft_find_n(buff, &to_hold, bytes);
	return (to_hold);
}

char	*get_next_line(int fd)
{
	static char	*holder;

	char *to_return ;
	holder = ft_handler(&to_return, fd);
}

#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int fd;
	char *str;

	fd = open("file.txt", O_RDONLY);

	while (str = get_next_line(fd) != NULL)
	{
		printf("String : <%s>", str);
	}
	return (0);
}