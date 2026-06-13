/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 09:32:22 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/12 17:13:12 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

int	attrib_hd(char *cmd)
{
	int	i;

	i = 2;
	if (cmd[2] == ' ')
		i++;
	while (cmd[i] && (cmd[i] != ' ' && cmd[i - 1] != '\\'))
	{
		if (cmd[i] == '\'' || cmd[i] == '\"')
			return (R_HD_NO);
		i++;
	}
	return (R_HD);
}

int	attrib_type(char *cmd)
{
	if (cmd[0] == '>' && cmd[1] == '>')
		return (R_APPEND);
	if (cmd[0] == '<' && cmd[1] == '<')
		return (attrib_hd(cmd));
	else if (cmd[0] == '<')
		return (R_IN);
	else if (cmd[0] == '>')
		return (R_OUT);
	else if (cmd[0] == '(')
		return (L_PAREN);
	else if (cmd[0] == ')')
		return (R_PAREN);
	else if (cmd[0] == '&' && cmd[1] == '&')
		return (AND);
	else if (cmd[0] == '|' && cmd[1] == '|')
		return (OR);
	else if (cmd[0] == '|')
		return (PIPE);
	else
		return (WORD);
}

void	cc_ls(char c, int *lexer_state)
{
	if (*lexer_state == ESCAPE)
	{
		*lexer_state = GENERAL;
		return ;
	}
	if (c == '\\' && *lexer_state == GENERAL)
	{
		*lexer_state = ESCAPE;
		return ;
	}
	if (c == '\'' && *lexer_state == GENERAL)
		*lexer_state = SQUOTE;
	else if (c == '\'' && *lexer_state == SQUOTE)
		*lexer_state = GENERAL;
	if (c == '\"' && *lexer_state == GENERAL)
		*lexer_state = DQUOTE;
	else if (c == '\"' && *lexer_state == DQUOTE)
		*lexer_state = GENERAL;
}

int	is_delimiter(char c, int lexer_state)
{
	if (lexer_state == ESCAPE)
		return (0);
	if (lexer_state == GENERAL)
		return (c == ' ' || c == '\t' || c == '\n' || c == '|' || c == '<'
			|| c == '>' || c == '&' || c == '(' || c == ')' || c == ';'
			|| c == '\n');
	return (0);
}

int	lexer_strlen(char *cmd, int lexer_state)
{
	int	i;

	i = 0;
	if (!cmd)
		return (0);
	if (lexer_state == SQUOTE && cmd[i] == '\'')
		i++;
	if (lexer_state == DQUOTE && cmd[i] == '\"')
		i++;
	while (cmd[i] && !is_delimiter(cmd[i], lexer_state))
	{
		cc_ls(cmd[i], &lexer_state);
		if (lexer_state == ESCAPE)
			i++;
		if (lexer_state == ESCAPE)
			lexer_state = GENERAL;
		i++;
	}
	if (is_double_delem(cmd))
		i = 2;
	if (i == 0 && is_delimiter(cmd[i], lexer_state) && cmd[i] != ' '
		&& !(cmd[i] >= 9 && cmd[i] <= 13) && cmd[i] != ';' && cmd[i] != '\n')
		i++;
	return (i);
}
