/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals_temp.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 16:35:50 by federico          #+#    #+#             */
/*   Updated: 2025/08/19 19:12:00 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	restore_sigaction(struct sigaction *old)
{
	if (sigaction(SIGINT, old, NULL) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
	if (sigaction(SIGQUIT, old, NULL) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
}

void	parent_sig_init(struct sigaction *sa, struct sigaction *old)
{
	(void)old;
	sa->sa_handler = SIG_IGN;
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

void	child_sig_init(struct sigaction *sa, struct sigaction *old)
{
	(void)old;
	sa->sa_handler = SIG_DFL;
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

void	temp_sig_handler(int s_num)
{
	if (s_num == SIGINT)
	{
		g_sig = SIGINT;
		write(2, "\n", 1);
		rl_done = 1;
	}
	if (s_num == SIGQUIT)
	{
		rl_on_new_line();
		rl_redisplay();
		write(2, "  \b\b", 4);
	}
}

void	temp_sig_init(struct sigaction *sa, struct sigaction *old)
{
	sa->sa_handler = temp_sig_handler;
	sigemptyset(&sa->sa_mask);
	sa->sa_flags = 0;
	if (sigaction(SIGINT, sa, old) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
	if (sigaction(SIGQUIT, sa, old) == -1)
	{
		perror("sigaction");
		exit(SYS_ERR);
	}
}
