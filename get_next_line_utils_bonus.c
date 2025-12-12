/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yghergho <yghergho@student.42.fr>          #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-12-04 12:06:06 by yghergho          #+#    #+#             */
/*   Updated: 2025-12-04 12:06:06 by yghergho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str && str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	return (i);
}

char	*add_to_line_bis(char *join, char *s1, char *s2)
{
	int	i;
	int	j;

	i = 0;
	while (s1[i])
	{
		join[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j] && s2[j] != '\n')
	{
		join[i] = s2[j];
		i++;
		j++;
	}
	if (s2[j] == '\n')
	{
		join[i] = '\n';
		i++;
	}
	join[i] = '\0';
	return (join);
}

char	*add_to_line(char *s1, char *s2)
{
	char	*join;

	if (!s1 || !s2)
	{
		free(s1);
		return (NULL);
	}
	join = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!join)
	{
		free(s1);
		return (NULL);
	}
	add_to_line_bis(join, s1, s2);
	free(s1);
	return (join);
}

char	*ft_strdup(char *str)
{
	char	*new;
	int		i;

	new = malloc((ft_strlen(str) + 1));
	if (!new)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
	{
		new[i] = str[i];
		i++;
	}
	if (str[i] == '\n')
	{
		new[i] = '\n';
		i++;
	}
	new[i] = '\0';
	return (new);
}
