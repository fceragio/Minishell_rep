/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 17:08:09 by federico          #+#    #+#             */
/*   Updated: 2025/08/19 19:12:17 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sig_handler(int s_num)
{
	if (s_num == SIGINT)
	{
		g_sig = SIGINT;
		rl_replace_line("", 0);
		write(STDERR_FILENO, "\n", 1);
		rl_on_new_line();
		rl_redisplay();
	}
	if (s_num == SIGQUIT)
	{
		rl_on_new_line();
		rl_redisplay();
		write(STDERR_FILENO, "  \b\b", 4);
	}
}

void	sig_init(struct sigaction *sa)
{
	sa->sa_handler = sig_handler;
	sigemptyset(&sa->sa_mask);
	sa->sa_flags = 0;
	if (sigaction(SIGINT, sa, NULL) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
	if (sigaction(SIGQUIT, sa, NULL) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
}

void	pipe_sig_handler(int s_num)
{
	if (s_num == SIGINT)
	{
		g_sig = SIGINT;
	}
	if (s_num == SIGQUIT)
	{
		g_sig = SIGQUIT;
	}
}

void	pipe_sig_init(struct sigaction *sa, struct sigaction *old)
{
	(void)old;
	sa->sa_handler = pipe_sig_handler;
	sigemptyset(&sa->sa_mask);
	sa->sa_flags = 0;
	if (sigaction(SIGINT, sa, NULL) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
	if (sigaction(SIGQUIT, sa, NULL) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
}
