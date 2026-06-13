/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check_paren.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 12:13:08 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 14:36:16 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "syntax_check.h"

int	ft_nb_l_paren(t_token **token)
{
	int	i;
	int	nb;

	i = 0;
	nb = 0;
	while (token[i])
	{
		if (token[i]->type == L_PAREN)
			nb++;
		i++;
	}
	return (nb);
}

int	ft_nb_r_paren(t_token **token)
{
	int	i;
	int	nb;

	i = 0;
	nb = 0;
	while (token[i])
	{
		if (token[i]->type == R_PAREN)
			nb++;
		i++;
	}
	return (nb);
}

int	ft_empty_paren(t_token **token)
{
	int	i;

	i = 1;
	while (token[i])
	{
		if (token[i - 1]->type == L_PAREN && token[i]->type == R_PAREN)
			return (0);
		i++;
	}
	return (1);
}

int	ft_cmd_after_paren(t_token **token)
{
	int	i;

	i = 1;
	while (token[i])
	{
		if (token[i - 1]->type == R_PAREN && token[i]->type == WORD)
			return (i);
		i++;
	}
	return (0);
}

int	ft_cmd_before_paren(t_token **token)
{
	int	i;

	i = 1;
	while (token[i])
	{
		if (token[i]->type == L_PAREN && token[i - 1]->type == WORD)
			return (i);
		i++;
	}
	return (0);
}
