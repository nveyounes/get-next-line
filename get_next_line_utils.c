/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfarhat <yfarhat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:30:20 by yfarhat           #+#    #+#             */
/*   Updated: 2026/12/21 12:37:02 by yfarhat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*ptr_dst;
	const unsigned char	*ptr_src;
	size_t				i;

	ptr_dst = (unsigned char *) dst;
	ptr_src = (const unsigned char *) src;
	i = 0;
	while (i < n)
	{
		*(ptr_dst + i) = *(ptr_src + i);
		i++;
	}
	return (dst);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

int is_there_line(char *str)
{
    int len;

    len = 0;
    while (*str)
    {
        if (*str == '\n')
            return (len + 1);
        len++;
        str++;
    }
    return (0);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	len_1;
	size_t	len_2;
	char	*str;

	if (!s1 || !s2)
		return (NULL);
	len_1 = ft_strlen(s1);
	len_2 = ft_strlen(s2);
	str = malloc(len_1 + len_2 + 1);
	if (!str)
		return (NULL);
	ft_memcpy(str, s1, len_1);
	ft_memcpy(str + len_1, s2, len_2);
	str[len_1 + len_2] = '\0';
	return (str);
}

char	*ft_substr(char const *s, unsigned int start)
{
	char	*str;
	size_t	final_len;

	if (!s)
		return (NULL);
	if (start >= ft_strlen(s))
		return (ft_strdup(""));
	final_len = ft_strlen(s + start);
	str = malloc(final_len + 1);
	if (!str)
		return (NULL);
	str[final_len] = '\0';
	ft_memcpy(str, s + start, final_len);
	return (str);
}
