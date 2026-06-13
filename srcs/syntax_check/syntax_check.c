/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 14:04:03 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 16:09:52 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "syntax_check.h"

int	ft_check_syntax(char *cmd, t_ms *ms)
{
	if (!ft_check_quote(cmd, ms))
		return (ms->l_e_s = 2, set_err_code(ms), free_main_loop(ms), 0);
	return (1);
}

int	ft_syntax_error(char *unexpected_token, t_ms *ms)
{
	char	*error_msg;
	char	*old;

	error_msg = "Minishell: syntax error near unexpected token `";
	error_msg = ft_strjoin_p(error_msg, unexpected_token, ms);
	old = error_msg;
	error_msg = ft_strjoin(error_msg, "'");
	if (!error_msg)
	{
		free(old);
		ms->l_e_s = 1;
		free_all_exit(ms);
	}
	free(old);
	ft_putendl_fd(error_msg, 2);
	free(error_msg);
	ms->l_e_s = 2;
	set_err_code(ms);
	if (ms->non_interactive)
	{
		free_all_exit(ms);
	}
	return (0);
}

int	ft_check_quote(char *cmd, t_ms *ms)
{
	int	i;

	i = 0;
	while (cmd[i])
	{
		if (cmd[i] == '\"' && (i == 0 || cmd[i - 1] != '\\'))
		{
			i++;
			if (!ft_check_dquote(cmd, &i))
				return (ft_syntax_error("\"", ms));
		}
		if (cmd[i] == '\'' && (i == 0 || cmd[i - 1] != '\\'))
		{
			i++;
			if (!ft_check_squote(cmd, &i))
				return (ft_syntax_error("\'", ms));
		}
		i++;
	}
	return (1);
}

int	ft_check_dquote(char *cmd, int *i)
{
	while (cmd[*i])
	{
		if (cmd[*i] == '\"' && (i == 0 || cmd[*i - 1] != '\\'))
			return (1);
		(*i) = (*i) + 1;
	}
	return (0);
}

int	ft_check_squote(char *cmd, int *i)
{
	while (cmd[*i])
	{
		if (cmd[*i] == '\'')
			return (1);
		(*i) = (*i) + 1;
	}
	return (0);
}
