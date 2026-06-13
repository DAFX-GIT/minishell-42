/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:46:15 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:37:27 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_flag(char **strs)
{
	int	i;
	int	j;

	i = 1;
	while (strs[i] && strs[i][0] == '-')
	{
		j = 1;
		while (strs[i][j] == 'n')
			j++;
		if (strs[i][j - 1] == 'n' && strs[i][j] == '\0')
			i++;
		else
			break ;
	}
	return (i - 1);
}

void	ft_echo_write(char **strs, int i)
{
	write(STDOUT_FILENO, strs[i], ft_strlen(strs[i]));
	write(STDOUT_FILENO, " ", 1);
}

int	ft_echo(char **strs)
{
	int	i;
	int	skip_nl;

	i = 1;
	if (!strs)
		return (EXIT_FAILURE);
	skip_nl = check_flag(strs);
	if (!strs[1])
	{
		if (!skip_nl)
			write(STDOUT_FILENO, "\n", 1);
		return (EXIT_SUCCESS);
	}
	if (skip_nl)
		i = skip_nl + 1;
	while (strs[i] && strs[i + 1])
	{
		ft_echo_write(strs, i);
		i++;
	}
	if (strs[i])
		write(STDOUT_FILENO, strs[i], ft_strlen(strs[i]));
	if (!skip_nl)
		write(STDOUT_FILENO, "\n", 1);
	return (EXIT_SUCCESS);
}
