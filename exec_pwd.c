/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pwd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 16:01:16 by federico          #+#    #+#             */
/*   Updated: 2025/08/17 17:50:47 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exec_pwd(t_tree *node, t_program *shell)
{
	(void)node;
	if (shell->cur_dir)
	{
		printf("%s\n", shell->cur_dir);
		shell->exit_status = SUCCESS;
	}
	else
	{
		manage_error(CMD_ERR, "pwd: couldn't get working directory", shell);
		return ;
	}
}

void	set_previous_directory(t_program *shell)
{
	if (shell->prev_dir)
		free(shell->prev_dir);
	shell->prev_dir = str_copy(shell->cur_dir);
}

void	set_current_directory(t_program *shell)
{
	char	*buffer;

	buffer = malloc(sizeof(char) * BUFFER_LIMIT);
	if (buffer == NULL)
	{
		manage_critical_error(MALLOC_ERR, "set_current_diretory ERROR: malloc",
			shell);
	}
	buffer = getcwd(buffer, BUFFER_LIMIT);
	if (buffer == NULL)
	{
		manage_error(CMD_ERR, "couldn't set shell cur_dir", shell);
		return ;
	}
	if (shell->cur_dir)
		free(shell->cur_dir);
	shell->cur_dir = str_copy(buffer);
	free(buffer);
}
