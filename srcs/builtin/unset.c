/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:46:23 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:29:27 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_node(t_envll *head)
{
	if (!head)
		return ;
	if (head->key)
		free(head->key);
	if (head->content)
		free(head->content);
	free(head);
}

t_envll	*choose_head(t_ms *ms)
{
	t_envll	*head;

	if (ms->tmp)
		head = ms->tmp;
	else
		head = ms->envll;
	return (head);
}

void	del_node(int position, t_ms *ms)
{
	int		i;
	t_envll	*head;
	t_envll	*to_del;

	i = 0;
	head = choose_head(ms);
	if (position == 0)
	{
		if (ms->tmp)
			ms->tmp = head->next;
		else
			ms->envll = head->next;
		free_node(head);
		return ;
	}
	while (head && i < position - 1)
	{
		head = head->next;
		i++;
	}
	to_del = head->next;
	if (!head || !head->next)
		return ;
	head->next = to_del->next;
	free_node(to_del);
}

t_envll	*attrib_head(t_ms *ms)
{
	t_envll	*head;

	if (ms->tmp)
		head = ms->tmp;
	else
		head = ms->envll;
	return (head);
}

int	ft_unset(char **strs, t_ms *ms)
{
	t_envll	*head;
	int		i;
	int		pos;

	i = 1;
	while (strs && strs[i])
	{
		pos = 0;
		head = attrib_head(ms);
		while (head)
		{
			if (!ft_strncmp(head->key, strs[i], ft_strlen(strs[i])))
			{
				del_node(pos, ms);
				break ;
			}
			else
			{
				head = head->next;
				pos++;
			}
		}
		i++;
	}
	return (EXIT_SUCCESS);
}
