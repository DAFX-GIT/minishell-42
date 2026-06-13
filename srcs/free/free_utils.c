/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 13:00:10 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/12 16:54:04 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"

void	ft_free_token(t_token **token)
{
	int	i;

	i = 0;
	while (token[i])
	{
		free(token[i]->content);
		free(token[i]);
		i++;
	}
	free(token);
}
