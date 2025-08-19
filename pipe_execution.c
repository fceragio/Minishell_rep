/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_execution.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 16:37:31 by federico          #+#    #+#             */
/*   Updated: 2025/08/19 19:11:12 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	exec_pipe_exit(pid_t *pid1, pid_t *pid2, t_program *shell);

void	exec_pipe(t_tree *node, t_program *shell)
{
	int		pipe_fds[2];
	pid_t	pid1;
	pid_t	pid2;

	if (pipe(pipe_fds) == -1)
		manage_critical_error(SYS_ERR, "exec_pipe pipe()", shell);
	shell->pipe += 1;
	exec_pipe_left(node, pipe_fds, &pid1, shell);
	exec_pipe_right(node, pipe_fds, &pid2, shell);
	close(pipe_fds[0]);
	close(pipe_fds[1]);
	exec_pipe_exit(&pid1, &pid2, shell);
}

void	exec_pipe_left(t_tree *node,
			int *pipe_fds, pid_t *pid1, t_program *shell)
{
	struct sigaction	child_sa;

	*pid1 = fork();
	if (*pid1 == -1)
		manage_critical_error(SYS_ERR, "exec_pipe_left fork()", shell);
	if (*pid1 == 0)
	{
		child_sig_init(&child_sa, shell->sa);
		close(pipe_fds[0]);
		dup2(pipe_fds[1], STDOUT_FILENO);
		close(pipe_fds[1]);
		exec_node(node->left_node, shell);
		exit(shell->exit_status);
	}
}

void	exec_pipe_right(t_tree *node,
			int *pipe_fds, pid_t *pid2, t_program *shell)
{
	struct sigaction	child_sa;

	*pid2 = fork();
	if (*pid2 == -1)
		manage_critical_error(SYS_ERR, "exec_pipe fork()", shell);
	if (*pid2 == 0)
	{
		child_sig_init(&child_sa, shell->sa);
		close(pipe_fds[1]);
		dup2(pipe_fds[0], STDIN_FILENO);
		close(pipe_fds[0]);
		exec_node(node->right_node, shell);
		exit(shell->exit_status);
	}
}

static void	pipe_wait_pid(pid_t *pid, t_program *shell)
{
	int	sig;
	int	wstatus;

	wstatus = 0;
	waitpid(*pid, &wstatus, 0);
	if (WIFSIGNALED(wstatus))
	{
		sig = WTERMSIG(wstatus);
		shell->exit_status = 128 + sig;
	}
	else if (WIFEXITED(wstatus))
	{
		shell->exit_status = WEXITSTATUS(wstatus);
	}
}

static void	exec_pipe_exit(pid_t *pid1, pid_t *pid2, t_program *shell)
{
	struct sigaction	parent_sa;

	pipe_sig_init(&parent_sa, shell->sa);
	pipe_wait_pid(pid1, shell);
	pipe_wait_pid(pid2, shell);
	shell->pipe -= 1;
	if (shell->exit_status == 130 && shell->pipe == 0 && g_sig == SIGINT)
	{
		write(STDERR_FILENO, "\n", 1);
		g_sig = 0;
	}
	if (shell->exit_status == 131 && shell->pipe == 0 && g_sig == SIGQUIT)
	{
		write(STDERR_FILENO, "Quit (core dumped)\n", 20);
		g_sig = 0;
	}
	restore_sigaction(shell->sa);
}

// static void	exec_pipe_exit(pid_t *pid1, pid_t *pid2, t_program *shell)
// {
// 	int					sig;
// 	int					wstatus;
// 	struct sigaction	parent_sa;

// 	parent_sig_init(&parent_sa, shell->sa);
// 	wstatus = 0;
// 	waitpid(*pid1, &wstatus, 0);
// 	if (WIFSIGNALED(wstatus))
// 	{
// 		sig = WTERMSIG(wstatus);
// 		shell->exit_status = 128 + sig;
// 	}
// 	else if (WIFEXITED(wstatus))
// 	{
// 		shell->exit_status = WEXITSTATUS(wstatus);
// 	}
// 	waitpid(*pid2, &wstatus, 0);
// 	if (WIFSIGNALED(wstatus))
// 	{
// 		sig = WTERMSIG(wstatus);
// 		shell->exit_status = 128 + sig;
// 	}
// 	else if (WIFEXITED(wstatus))
// 	{
// 		shell->exit_status = WEXITSTATUS(wstatus);
// 	}
// 	shell->pipe -= 1;
// 	printf("shell->pipe - 1 = %d\texit-> %d\t g_sig = %d\n",
// 		shell->pipe, shell->exit_status, g_sig);
// 	if (shell->exit_status == 130 && shell->pipe == 0 && g_sig == SIGINT)
// 	{
// 		write(STDERR_FILENO, "\n", 1);
// 		g_sig = 0;
// 	}
// 	if (shell->exit_status == 131 && shell->pipe == 0 && g_sig == SIGQUIT)
// 	{
// 		write(STDERR_FILENO, "Quit (core dumped)\n", 20);
// 		g_sig = 0;
// 	}
// 	restore_sigaction(shell->sa);
// }
