/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils_3.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 14:55:33 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 14:32:37 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_create_list(t_list **head, char **args, t_ms *ms)
{
	int	i;

	i = 0;
	while (args[i])
	{
		ft_lstadd_back(head, ft_lstnew_p(args[i], ms));
		i++;
	}
}

void	ft_del_the_cringe_dollar(char **args, t_ms *ms)
{
	t_var_bullshit	bs;

	bs.i = 0;
	bs.type = GENERAL;
	while (args[bs.i])
	{
		bs.j = 0;
		while (args[bs.i][bs.j] && args[bs.i][bs.j + 1])
		{
			bs.type = ft_type(args[bs.i], bs.j, bs.type);
			if (bs.type == GENERAL && args[bs.i][bs.j] == '$'
				&& (args[bs.i][bs.j + 1] == '\'' ||
					args[bs.i][bs.j + 1] == '\"'))
			{
				bs.start = ft_strndup_p(args[bs.i], bs.j, ms);
				bs.end = ft_strdup_p(args[bs.i] + bs.j + 1, ms);
				bs.j--;
				free(args[bs.i]);
				args[bs.i] = ft_strjoin_p(bs.start, bs.end, ms);
				(free(bs.start), free(bs.end));
			}
			bs.j++;
		}
		bs.i++;
	}
}

void	ft_del_the_cringe_dollar_file(char *args, t_ms *ms)
{
	t_var_bullshit	bs;

	bs.i = 1;
	bs.type = GENERAL;
	while (args[bs.i])
	{
		bs.type = ft_type(args, bs.i, bs.type);
		if (bs.type != GENERAL && args[bs.i - 1]
			== '$' && (args[bs.i] == '\''
				|| args[bs.i] == '\"'))
		{
			bs.start = ft_strndup_p(args, bs.i - 1, ms);
			bs.end = ft_strdup_p(args + bs.i, ms);
			free(args);
			args = ft_strjoin_p(bs.start, bs.end, ms);
			free(bs.start);
			free(bs.end);
		}
		bs.i++;
	}
}

char	**ft_trsfm_list_in_args(t_list **head, t_ms *ms)
{
	t_list	*current;
	char	**new_args;
	int		i;

	new_args = malloc(sizeof(char *) * (ft_lstsize(*head) + 1));
	if (!new_args)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	current = *head;
	i = 0;
	while (current)
	{
		new_args[i] = ft_remove_sentinels(current->content, ms);
		i++;
		current = current->next;
	}
	new_args[i] = NULL;
	return (new_args);
}

int	ft_nb_pattern(char *arg)
{
	int	nb;
	int	i;

	nb = 0;
	i = 0;
	while (arg[i])
	{
		if (ft_is_wildcard(arg[i]))
		{
			while (arg[i] && arg[i] != '/')
				i++;
			nb++;
		}
		else
			i++;
	}
	return (nb);
}
