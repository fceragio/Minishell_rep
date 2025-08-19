/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_underscore.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 17:33:09 by federico          #+#    #+#             */
/*   Updated: 2025/08/10 18:03:53 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_underscore(char *und, t_program *shell)
{
	add_env(und, &shell->envs, shell);
	return ;
}
