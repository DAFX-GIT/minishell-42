/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 13:18:14 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 14:54:34 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heredoc.h"

int	get_hd_fd(t_ms *ms)
{
	char	*fname;
	int		fd;

	ms->getting_hd = 1;
	fname = ft_strjoin_fs_p("/tmp/.", ft_ultoa_p((long)ms, ms), ms);
	fname = ft_strjoin_ff_p(fname, "heredoc_tmp", ms);
	fname = ft_strjoin_df_p(fname, ft_itoa_p(ms->hd_nb, ms), ms);
	fd = open(fname, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	free(fname);
	ms->hd_nb++;
	if (fd < 0)
		return (write(1, "minishell: Can't open heredoc \n", 32), 1);
	return (fd);
}

int	handle_gstatus_hd(t_ms *ms, int fd)
{
	char	*fname;

	if (g_status == 130)
	{
		while (ms->hd_nb >= 0)
		{
			fname = ft_strjoin_fs_p("/tmp/.", ft_ultoa_p((long)ms, ms), ms);
			fname = ft_strjoin_ff_p(fname, "heredoc_tmp", ms);
			fname = ft_strjoin_df_p(fname, ft_itoa_p(ms->hd_nb--, ms), ms);
			unlink(fname);
			free(fname);
		}
		rl_done = 1;
		ms->getting_hd = 0;
		ms->l_e_s = 130;
		assign(ms, NULL, "?=130");
		soft_exit(ms);
		close(fd);
		return (EXIT_FAILURE);
	}
	return (0);
}

int	get_heredoc(char *delimiter, t_ms *ms)
{
	int	fd;

	fd = get_hd_fd(ms);
	if (fd < 0)
		return (1);
	g_status = STATE_HEREDOC;
	while (++ms->hd_line)
	{
		shell_gnl(ms);
		if (handle_gstatus_hd(ms, fd))
			return (EXIT_FAILURE);
		if ((!ms->line && !ms->input) || (!ms->line && ms->non_interactive))
			print_err_hd(ms, delimiter);
		if ((!ms->line && !ms->input) || (!ms->line && ms->non_interactive)
			|| ft_strcmp(ms->line, delimiter) == 0)
			break ;
		write(fd, ms->line, ft_strlen(ms->line));
		write(fd, "\n", 1);
		free(ms->line);
		ms->line = NULL;
	}
	return (g_status = STATE_PROMPT, ms->getting_hd = 0, close(fd), 0);
}

int	check_heredoc2(t_ms *ms, int *i, int *lexer_state)
{
	int		start;
	char	*delim;

	cc_ls(ms->cmd[*i], lexer_state);
	if (*lexer_state == GENERAL && ms->cmd[*i] == '<' && ms->cmd[*i + 1] == '<')
	{
		*i += 2;
		if (ms->cmd[*i] == '<')
			return (EXIT_FAILURE);
		while (ms->cmd[*i] == ' ')
			(*i)++;
		start = *i;
		delim = ft_strndup_p(ms->cmd + start, ft_len_delimiter(ms->cmd + *i,
					GENERAL), ms);
		ft_clean_delimiter(delim, ms);
		if (get_heredoc(delim, ms))
			return (free(delim), g_status = 1, free_main_loop(ms),
				EXIT_FAILURE);
		free(delim);
	}
	return (0);
}

int	check_heredoc(t_ms *ms)
{
	int	i;
	int	lexer_state;

	i = 0;
	ms->hd_nb = 0;
	lexer_state = GENERAL;
	while (ms->cmd && ms->cmd[i])
	{
		if (check_heredoc2(ms, &i, &lexer_state))
			return (EXIT_FAILURE);
		if (ms->cmd && ms->cmd[i])
			i++;
	}
	return (g_status = 0, 0);
}
