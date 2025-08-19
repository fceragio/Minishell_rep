/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_execution_null.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 16:31:12 by federico          #+#    #+#             */
/*   Updated: 2025/08/19 17:15:26 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	command_is_null(t_tree *node)
{
	if (node->name == NULL)
	{
		return (YES);
	}
	return (NO);
}

void	exec_null(t_tree *node, t_program *shell)
{
	int	spare_stdout;
	int	spare_stdin;

	if (builtin_setups_ok(node, &spare_stdout, &spare_stdin, shell) == NO)
		return ;
	restore_streams(spare_stdout, spare_stdin, shell);
}
