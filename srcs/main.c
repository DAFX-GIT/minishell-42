/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:11:33 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 16:29:05 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_status = 0;

void	set_err_code(t_ms *ms)
{
	char	*err_code;

	err_code = ft_strjoin_fs_p("?=", ft_itoa(ms->l_e_s), ms);
	assign(ms, NULL, err_code);
	free(err_code);
}

void	soft_reset(t_ms *ms)
{
	ms->l_e_s = 0;
	ms->cmd_nb = 0;
	assign(ms, NULL, "?=0");
}

void	main_loop(t_ms *ms)
{
	while (1)
	{
		shell_gnl(ms);
		ms->cmd_nb++;
		if (handle_gstatus(ms))
			continue ;
		if (!ms->cmd && !ms->input)
			if (!ms->non_interactive)
				write(1, "exit\n", 5);
		if (!ms->cmd && !ms->input)
			break ;
		if (!ms->cmd)
			soft_reset(ms);
		if (!ms->cmd)
			continue ;
		ms->tokens = lexer_split(ms->cmd, ms->tokens, GENERAL, ms);
		if (check_tokens(ms) || !ft_check_redir(ms->tokens, ms)
			|| check_heredoc(ms) || !ft_check_syntax_ast_1(ms->tokens, ms)
			|| !ms->cmd || !ft_check_syntax(ms->cmd, ms))
			continue ;
		ms->node = ft_ast(ms->tokens, ms);
		ms->l_e_s = exec(ms->node, ms);
		(set_err_code(ms), free_main_loop(ms));
	}
}

void	run_non_interactive(t_ms *ms)
{
	ms->non_interactive = 1;
	main_loop(ms);
	free_all_exit(ms);
}

int	main(int ac, char **av, char **envp)
{
	t_ms	ms;

	(void)ac;
	ft_memset(&ms, 0, sizeof(ms));
	ini_ms(&ms, av, envp);
	if (!isatty(STDIN_FILENO))
		run_non_interactive(&ms);
	ft_set_shlvl(&ms);
	init_signal();
	ft_make_history(&ms);
	main_loop(&ms);
	free_all_exit(&ms);
}
