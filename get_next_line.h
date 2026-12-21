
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
char	*ft_strdup(const char *s);
void	*ft_memcpy(void *dst, const void *src, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
void extract_line(char **holder, char **to_return);
void add_data(int fd, char **to_return, char **holder);
char	*ft_substr(char const *s, unsigned int start);
size_t	len_helper(char const *s, size_t i, size_t len);

# endif