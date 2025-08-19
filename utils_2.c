/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 01:58:58 by federico          #+#    #+#             */
/*   Updated: 2025/08/17 01:59:11 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	merge_strings(char **result, char *str1, char *str2)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < string_len(str1))
	{
		(*result)[j] = str1[i];
		i++;
		j++;
	}
	i = 0;
	while (i < string_len(str2))
	{
		(*result)[j] = str2[i];
		i++;
		j++;
	}
	(*result)[j] = '\0';
}

char	*str_concat(char *str1, char *str2)
{
	char	*result;
	int		len;

	len = string_len(str1) + string_len(str2);
	result = malloc(sizeof(char) * (len + 1));
	if (result == NULL)
	{
		perror("str_concat ERROR: malloc\n");
		exit(MALLOC_ERR);
	}
	merge_strings(&result, str1, str2);
	return (result);
}
