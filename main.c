/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: federico <federico@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 17:07:17 by federico          #+#    #+#             */
/*   Updated: 2025/08/18 20:57:28 by federico         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_sig = 0;

int	main(int argc, char **argv, char **envp)
{
	t_program			shell;
	char				*input;
	struct sigaction	sa;

	shell_init(&shell, &argc, argv, envp);
	sig_init(&sa);
	shell.sa = &sa;
	input = get_input(&shell);
	while (input)
	{
		shell.pipe = 0;
		if (g_sig == SIGINT)
		{
			shell.exit_status = 130;
			g_sig = 0;
		}
		parsing_and_executing(input, &shell);
		input = get_input(&shell);
	}
	shell_clean(&shell);
	printf("exit\n");
	return (0);
}

void	shell_init(t_program *shell, int *argc, char **argv, char **envp)
{
	(void)argc;
	(void)argv;
	shell->cur_dir = NULL;
	set_current_directory(shell);
	shell->prev_dir = NULL;
	shell->exit_status = 0;
	shell->input_queue = NULL;
	shell->token_list = NULL;
	shell->execution_tree = NULL;
	shell->local_envs = NULL;
	shell->envs = NULL;
	shell->envs = copy_envp(envp, shell);
	set_shell_level(shell);
	shell->local_envs = malloc(sizeof(char *));
	if (shell->local_envs == NULL)
	{
		manage_critical_error(MALLOC_ERR, "shell init", shell);
	}
	shell->local_envs[0] = NULL;
	set_underscore("_=/usr/bin/env", shell);
}

static int	check_completion(t_program *shell)
{
	if (input_is_complete(shell->input_queue) == YES)
		return (YES);
	if (SCHOOL_MODE)
	{
		manage_error(SYNTAX_ERR, "input is not complete", shell);
		add_history(shell->input_queue->content);
		queue_free(&shell->input_queue);
		return (NO);
	}
	while (input_is_complete(shell->input_queue) == NO)
	{
		if (*shell->input_queue->pipe_mode == NO)
			queue_newline(&shell->input_queue, shell);
		queue_append(&shell->input_queue, shell);
	}
	return (YES);
}

char	*get_input(t_program *shell)
{
	char	*result;
	char	*line_read;
	int		tot_len;

	line_read = readline(PROMPT);
	if (!line_read)
		return (NULL);
	queue_init(&shell->input_queue, line_read, shell);
	if (shell->input_queue == NULL)
	{
		manage_error(SYNTAX_ERR, "input can not start with |", shell);
		add_history(line_read);
		free(line_read);
		return (str_copy(""));
	}
	if (check_completion(shell) == NO)
		return (str_copy(""));
	tot_len = queue_len(shell->input_queue);
	queue_cat(shell->input_queue, &result, tot_len, shell);
	queue_free(&shell->input_queue);
	return (result);
}

void	parsing_and_executing(char *input, t_program *shell)
{
	if (input == NULL || input[0] == '\0')
	{
		free(input);
		return ;
	}
	if (input[0] != ' ' && input[0] != '\t')
	{
		add_history(input);
	}
	shell->token_list = tokenize(input, shell);
	shell->execution_tree = parsing(shell->token_list, shell);
	execute_tree(shell->execution_tree, shell);
}
