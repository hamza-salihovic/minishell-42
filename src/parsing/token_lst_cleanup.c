/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_lst_cleanup.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/13 12:54:47 by hasaliho          #+#    #+#             */
/*   Updated: 2025/06/24 17:32:04 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Deallocates single token and resets pointer to NULL
 * @details Frees token's value string and token structure, then sets
 *          original pointer to NULL for safety
 *
 * @param token Double pointer to token (modified to NULL)
 * @return void
 *
 * @note Resets pointer to NULL after deallocation
 * @note Safe with NULL input or empty token
 * @see free_token_list(), create_token()
 */
void	free_token(t_token **token)
{
	if (!token || !*token)
		return ;
	w_free((*token)->value);
	w_free(*token);
	*token = NULL;
}

/**
 * @brief Deallocates entire token linked list and resets pointer
 * @details Traverses token list, frees value strings and token structures,
 *          then sets original pointer to NULL
 *
 * @param token_lst Double pointer to token list head (modified to NULL)
 * @return void
 *
 * @note Resets pointer to NULL after complete deallocation
 * @note Safe with NULL input or empty list
 * @note Frees all token values and structures recursively
 * @see free_token(), parse_input_to_tokens()
 */
void	free_token_list(t_token **token_lst)
{
	t_token	*current;
	t_token	*next;

	if (!token_lst || !*token_lst)
		return ;
	current = *token_lst;
	while (current)
	{
		next = current->next;
		w_free(current->value);
		w_free(current);
		current = next;
	}
	*token_lst = NULL;
}
