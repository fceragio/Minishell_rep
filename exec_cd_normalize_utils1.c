/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cd_normalize_utils1.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 03:11:48 by federico          #+#    #+#             */
/*   Updated: 2025/08/20 03:16:36 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	measure_next_dir(char *path, int *bookmark)
{
	int	len;

	len = 0;
	while (path[*bookmark] && path[*bookmark] != '/')
	{
		len++;
		(*bookmark)++;
	}
	if (path[*bookmark] == '/')
		(*bookmark)++;
	return (len);
}

void	fill_splitted_dirs(char **dirs, char *path, int count, t_program *shell)
{
	int	i;
	int	j;
	int	k;
	int	bookmark;
	int	len;

	i = 0;
	bookmark = 1;
	while (i < count)
	{
		j = bookmark;
		len = measure_next_dir(path, &bookmark);
		dirs[i] = malloc(sizeof(char) * (len + 1));
		if (dirs[i] == NULL)
			manage_critical_error(MALLOC_ERR, "fill_splitted_dirs", shell);
		k = 0;
		while (k < len)
		{
			dirs[i][k++] = path[j++];
		}
		dirs[i][k] = '\0';
		i++;
	}
	dirs[i] = NULL;
}

void	remove_next_real_dir(char **dirs, int i)
{
	while (i >= 0)
	{
		if (dirs[i] && strings_are_equal("..", dirs[i]) == NO)
		{
			free(dirs[i]);
			dirs[i] = NULL;
			return ;
		}
		i--;
	}
}

void	remove_double_dots(char **dirs, int count)
{
	int	i;

	while (double_dots_left(dirs, count) == YES)
	{
		i = count;
		while (i >= 0)
		{
			if (strings_are_equal("..", dirs[i]) == YES)
			{
				free(dirs[i]);
				dirs[i] = NULL;
				remove_next_real_dir(dirs, i);
			}
			i--;
		}
	}
}
