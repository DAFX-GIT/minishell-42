/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 15:50:01 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:45:11 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heredoc.h"

int	check_nl(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

void	print_err_hd(t_ms *ms, char *delimiter)
{
	char	*to_print;

	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	if (ms->non_interactive)
	{
		to_print = ft_strjoin_ff_p(to_print, "line ", ms);
		to_print = ft_strjoin_df_p(to_print, ft_itoa_p(ms->cmd_nb, ms), ms);
		to_print = ft_strjoin_ff_p(to_print, ": ", ms);
	}
	to_print = ft_strjoin_ff_p(to_print, "warning: here-document at line ", ms);
	to_print = ft_strjoin_df_p(to_print, ft_itoa_p(ms->hd_line, ms), ms);
	to_print = ft_strjoin_ff_p(to_print, " delimited by end-of-file (wanted '",
			ms);
	to_print = ft_strjoin_ff_p(to_print, delimiter, ms);
	to_print = ft_strjoin_ff_p(to_print, "')\n", ms);
	write(2, to_print, ft_strlen(to_print));
	free(to_print);
}

int	ft_len_delimiter(char *cmd, int state)
{
	int	i;

	i = 0;
	if (!cmd)
		return (0);
	if (state == SQUOTE && cmd[i] == '\'')
		i++;
	if (state == DQUOTE && cmd[i] == '\"')
		i++;
	while (cmd[i] && !is_delimiter(cmd[i], state))
	{
		cc_ls(cmd[i], &state);
		if (state == ESCAPE)
			i++;
		if (state == ESCAPE)
			state = GENERAL;
		i++;
	}
	if (i == 0 && is_delimiter(cmd[i], state) && cmd[i] != ' '
		&& !(cmd[i] >= 9 && cmd[i] <= 13) && cmd[i] != ';' && cmd[i] != '\n')
		i++;
	return (i);
}
