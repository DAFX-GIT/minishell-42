/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_split.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 10:38:48 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:45:38 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

char	*token_dup(char *cmd, int lexer_state, int *i, t_ms *ms)
{
	int		j;
	int		word_len;
	char	*word;

	j = 0;
	word_len = lexer_strlen(cmd + *i, lexer_state);
	word = malloc(word_len + 1);
	if (!word)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (j < word_len)
		word[j++] = cmd[(*i)++];
	word[j] = '\0';
	return (word);
}

void	ctok_escape(int *inside, int *count, int *i)
{
	if (!*inside)
	{
		(*count)++;
		*inside = 1;
	}
	(*i)++;
}

void	ctok_delim(int *inside, char *cmd, int *count, int *i)
{
	*inside = 0;
	if ((cmd[*i] == '&' && cmd[*i + 1] == '&') || (cmd[*i] == '|' && cmd[*i
				+ 1] == '|') || (cmd[*i] == '<' && cmd[*i + 1] == '<')
		|| (cmd[*i] == '>' && cmd[*i + 1] == '>'))
	{
		(*count)++;
		(*i)++;
	}
	else if (cmd[*i] != ' ' && !(cmd[*i] >= 9 && cmd[*i] <= 13)
		&& cmd[*i] != ';' && cmd[*i] != '\n')
		(*count)++;
}

int	count_tokens(char *cmd, int lexer_state)
{
	int	i;
	int	count;
	int	inside;

	i = 0;
	count = 0;
	inside = 0;
	while (cmd[i])
	{
		cc_ls(cmd[i], &lexer_state);
		if (lexer_state == ESCAPE)
			ctok_escape(&inside, &count, &i);
		if (!is_delimiter(cmd[i], lexer_state) && !inside)
		{
			count++;
			inside = 1;
		}
		else if (is_delimiter(cmd[i], lexer_state))
			ctok_delim(&inside, cmd, &count, &i);
		i++;
	}
	return (count);
}

t_token	**lexer_split(char *cmd, t_token **tokens, int lexer_state, t_ms *ms)
{
	int	i;
	int	j;
	int	words;

	i = 0;
	j = 0;
	words = count_tokens(cmd, GENERAL);
	tokens = malloc((words + 1) * sizeof(t_token *));
	if (!tokens)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (j < words)
	{
		lexer_state = GENERAL;
		tokens[j] = malloc(sizeof(t_token));
		if (!tokens[j])
			return (ms->l_e_s = 1, free_all_exit(ms), NULL);
		while (cmd[i] == ' ' || (cmd[i] >= 9 && cmd[i] <= 13))
			i++;
		cc_ls(cmd[i], &lexer_state);
		tokens[j]->type = attrib_type(cmd + i);
		tokens[j++]->content = token_dup(cmd, lexer_state, &i, ms);
		if (!tokens[j - 1]->content)
			return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	}
	return (tokens[j] = NULL, tokens);
}
