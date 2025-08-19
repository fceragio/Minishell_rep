/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_shell_level.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:19:53 by federico          #+#    #+#             */
/*   Updated: 2025/08/10 17:59:17 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_shell_level(t_program *shell)
{
	int	i;
	int	value;

	i = find_env("SHLVL", shell->envs);
	if (i == -1)
	{
		print_error("Warning: SHLVL not present. Adding it");
		add_env("SHLVL=1", &shell->envs, shell);
		return ;
	}
	value = increment_shell_level(shell);
	if (value != -1)
		set_new_shell_level(value, shell);
}

int	str_to_int(char *s)
{
	size_t	num;

	num = 0;
	while ((*s >= 9 && *s <= 13) || *s == 32)
		s++;
	if (*s == '+')
		s++;
	else if (*s == '-')
		return (-2);
	else if (*s < '0' || *s > '9')
		return (-3);
	while (*s >= '0' && *s <= '9')
	{
		num = (num * 10) + (*s - '0');
		if (num > 1000)
			return (-1);
		s++;
	}
	return (num);
}

int	increment_shell_level(t_program *shell)
{
	int		int_val;
	char	*str_val;

	str_val = find_env_value("SHLVL", shell);
	int_val = str_to_int(str_val);
	free(str_val);
	if (int_val == -3)
	{
		print_error("Warning: non valid SHLVL. Resetting to 1");
		add_env("SHLVL=1", &shell->envs, shell);
		return (-1);
	}
	if (int_val == -2)
	{
		print_error("Warning: negative SHLVL. Resetting to 0");
		add_env("SHLVL=0", &shell->envs, shell);
		return (-1);
	}
	if (int_val == -1 || (int_val + 1) > 1000)
	{
		print_error("Warning: SHLVL is over 1000. Resetting to 1");
		add_env("SHLVL=1", &shell->envs, shell);
		return (-1);
	}
	return (int_val + 1);
}

void	set_shlvl_buffer(char *buffer)
{
	buffer[0] = 'S';
	buffer[1] = 'H';
	buffer[2] = 'L';
	buffer[3] = 'V';
	buffer[4] = 'L';
	buffer[5] = '=';
}

void	set_new_shell_level(int val, t_program *shell)
{
	int		i;
	int		j;
	char	*new_val;
	char	new_env[BUFFER_LIMIT];

	new_val = int_to_str(val, shell);
	set_shlvl_buffer(new_env);
	i = string_len("SHLVL=");
	j = 0;
	while (new_val[j])
		new_env[i++] = new_val[j++];
	new_env[i] = '\0';
	free(new_val);
	add_env(new_env, &shell->envs, shell);
}
