/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cd_normalize.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 01:40:52 by federico          #+#    #+#             */
/*   Updated: 2025/08/20 03:21:23 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	normalize_cd_path(char **path, t_program *shell)
{
	if (path == NULL)
		return ;
	if ((*path)[0] == '/')
	{
		*path = normalize_absolute_path(*path, shell);
	}
	else
	{
		*path = normalize_relative_path(*path, shell);
	}
}

char	*normalize_absolute_path(char *path, t_program *shell)
{
	char	**splitted_dirs;
	char	*result;
	int		count;

	splitted_dirs = split_dirs(&count, path, shell);
	result = cat_clean_dirs(splitted_dirs, count);
	free_dirs(splitted_dirs, count);
	free(path);
	return (result);
}

char	*normalize_relative_path(char *path, t_program *shell)
{
	char	*ab_start;
	char	*ab_concat;

	ab_start = str_concat(shell->cur_dir, "/");
	ab_concat = str_concat(ab_start, path);
	free(ab_start);
	free(path);
	return (normalize_absolute_path(ab_concat, shell));
}

char	**split_dirs(int *count, char *path, t_program *shell)
{
	char	**result;

	*count = count_dirs(path);
	result = malloc(sizeof(char *) * ((*count) + 1));
	if (result == NULL)
		manage_critical_error(MALLOC_ERR, "split_dirs malloc", shell);
	fill_splitted_dirs(result, path, *count, shell);
	remove_single_dots(result);
	remove_double_dots(result, *count);
	return (result);
}

char	*cat_clean_dirs(char **dirs, int count)
{
	char	*result;
	char	*temp;
	int		i;

	result = str_concat("", "/");
	i = 0;
	while (i < count)
	{
		if (dirs[i])
		{
			temp = dirs[i];
			dirs[i] = str_concat("/", dirs[i]);
			free(temp);
			temp = result;
			result = str_concat(result, dirs[i]);
			free(temp);
		}
		i++;
	}
	return (result);
}

// void	print_result(char **result, int count)
// {
// 	int	i;

// 	i = 0;
// 	while (i < count)
// 	{
// 		printf("result[%d]-> %s\n", i, result[i]);
// 		i++;
// 	}
// 	printf("result[%d]-> %s\n", i, result[i]);
// }
