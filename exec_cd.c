/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 16:01:52 by federico          #+#    #+#             */
/*   Updated: 2025/08/20 00:54:26 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exec_cd(t_tree *node, t_program *shell)
{
	if (node->cmd_args[1] == NULL
		|| (strings_are_equal("~", node->cmd_args[1])
			&& node->cmd_args[2] == NULL))
	{
		cd_home(node, shell);
		return ;
	}
	if (node->cmd_args[2] != NULL)
	{
		manage_error(CD_ERR, "cd: too many arguments", shell);
		return ;
	}
	if (chdir(node->cmd_args[1]) != 0)
	{
		normalize_cd_path(&node->cmd_args[1], shell);
		if (chdir(node->cmd_args[1]) != 0)
		{
			manage_error(CD_ERR, "cd : couldn't change directory", shell);
			return ;
		}
	}
	set_new_and_old_pwd(node, shell);
	shell->exit_status = SUCCESS;
}

void	cd_home(t_tree *node, t_program *shell)
{
	char	*home;

	home = custom_get_env("HOME", node->vars);
	if (home == NULL)
	{
		manage_error(CD_ERR, "couldn't find HOME", shell);
		return ;
	}
	if (chdir(home) != 0)
	{
		manage_error(CD_ERR, "couldn't move to HOME", shell);
		free(home);
		return ;
	}
	free(home);
	set_new_and_old_pwd(node, shell);
	shell->exit_status = SUCCESS;
}

void	set_new_and_old_pwd(t_tree *node, t_program *shell)
{
	char	*new;
	char	*old;
	char	*temp;
	char	*buffer;

	(void)node;
	buffer = NULL;
	temp = str_copy(shell->cur_dir);
	set_previous_directory(shell);
	old = str_concat("OLDPWD=", temp);
	free(temp);
	buffer = getcwd(buffer, BUFFER_LIMIT);
	set_current_directory(shell);
	new = str_concat("PWD=", buffer);
	free(buffer);
	if (find_env("PWD", shell->envs) != -1)
		add_env(new, &shell->envs, shell);
	else
		add_env(new, &shell->local_envs, shell);
	if (find_env("OLDPWD", shell->envs) != -1)
		add_env(old, &shell->envs, shell);
	else
		add_env(old, &shell->local_envs, shell);
	free(old);
	free(new);
}
