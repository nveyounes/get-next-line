
# ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE 
# define BUFFER_SIZE 4
# endif

#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

char* get_next_line(int fd);
int is_there_line(char *str);
size_t	ft_strlen(const char *s);
void	*ft_memcpy(void *dst, const void *src, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
int append_buffer(char **holder, char *buff);
int fill_holder(int fd, char **holder);
char	*ft_substr(char const *s, unsigned int start);
char *extracted_line(char **holder);
# endif