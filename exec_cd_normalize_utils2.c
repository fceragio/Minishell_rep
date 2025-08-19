/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cd_normalize_utils2.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 03:12:00 by federico          #+#    #+#             */
/*   Updated: 2025/08/20 03:16:04 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_dirs(char *path)
{
	int	result;
	int	i;

	i = 0;
	result = 0;
	while (path[i])
	{
		if (path[i] == '/' && path[i + 1] != '\0')
			result++;
		i++;
	}
	return (result);
}

void	free_dirs(char **dirs, int count)
{
	int	i;

	if (dirs == NULL)
	{
		return ;
	}
	i = 0;
	while (i < count)
	{
		if (dirs[i])
		{
			free(dirs[i]);
			dirs[i] = NULL;
		}
		i++;
	}
	free(dirs);
	dirs = NULL;
}

void	remove_single_dots(char **dirs)
{
	int	i;

	i = 0;
	while (dirs[i])
	{
		if (strings_are_equal(".", dirs[i]) == YES)
		{
			free(dirs[i]);
			dirs[i] = NULL;
		}
		i++;
	}
}

int	double_dots_left(char **dirs, int count)
{
	while (count >= 0)
	{
		if (strings_are_equal("..", dirs[count]) == YES)
			return (YES);
		count--;
	}
	return (NO);
}
