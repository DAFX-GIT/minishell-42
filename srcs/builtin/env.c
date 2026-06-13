/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:46:25 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/14 13:38:41 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_env(t_ms *ms)
{
	t_envll	*head;

	if (ms->tmp)
		head = ms->tmp;
	else
		head = ms->envll;
	if (!head)
		return (EXIT_FAILURE);
	while (head)
	{
		if (head->export)
		{
			write(STDOUT_FILENO, head->key, ft_strlen(head->key));
			write(STDOUT_FILENO, "=", 1);
			write(STDOUT_FILENO, head->content, ft_strlen(head->content));
			write(STDOUT_FILENO, "\n", 1);
		}
		head = head->next;
	}
	return (EXIT_SUCCESS);
}
