#include "get_next_line.h"

static char* ft_find_n(char *buff, char *to_hold)
{
    int i;
    char *str;
    int len;

    i = 0;
    while (buff[i])
    {
        if (buff[i] == '\n')
        {
            i++;
            str = ft_allocator(buff, i);
            break;
        }
    }
    if (buff[i])
    {
        len = ft_strlen(buff);
        to_hold = ft_allocator(buff + i, len);
    }
    return (str);
}

static char *ft_handler(char *to_return, int fd, char *holder)
{
    char *buff;
    char *to_hold;
    ssize_t bytes;
    (void)holder;

    buff = malloc(BUFFER_SIZE + 1);
    bytes = read(fd, buff, BUFFER_SIZE);
    to_return = ft_find_n(buff, to_hold);
    return (to_hold);
}

char *get_next_line(int fd)
{
    static char* holder;
    char *to_return;

    holder = ft_handler(to_return, fd);
}

#include <fcntl.h>
#include <stdio.h>

int main(){

    int fd;
    char *str;

    fd = open("file.txt", O_RDONLY);

    while (str = get_next_line(fd) != NULL)
    {
        printf("String : <%s>", str);
    }
    return (0);
}