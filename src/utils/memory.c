/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 19:31:52 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/21 20:20:10 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Returns a pointer to the static list head for memory tracking.
 *
 * This function provides access to a static linked list that tracks all
 * dynamically allocated memory in the minishell program. The list is used
 * by wrapper functions to automatically manage memory cleanup.
 *
 * @return A double pointer to the static t_list head node. This allows
 *         modification of the list head pointer itself.
 *
 * @note This function uses a static variable to maintain the list across
 *       function calls. The list head is initialized to NULL on first call.
 * @note The returned pointer should be used carefully to avoid corrupting
 *       the memory tracking system.
 */
t_list	**get_list_head(void)
{
	static t_list	*list_head = NULL;

	return (&list_head);
}

// docs
void	*track(void *ptr)
{
	t_list	*new_node;

	if (!ptr)
	{
		ft_lstclear(get_list_head(), &free);
		std_error(NULL, MEM_FAIL);
		exit (ERROR);
	}
	new_node = ft_lstnew(ptr);
	if (!new_node)
	{
		free(ptr);
		std_error(NULL, MEM_FAIL);
		return (NULL);
	}
	ft_lstadd_front(get_list_head(), new_node);
	return (ptr);
}

// docs
char	*w_readline(int sig_type)
{
	t_list	*new_node;
	char	*prompt;
	char	*input;

	set_signals(sig_type);
	if (sig_type == SIG_HEREDOC)
		prompt = "here-document> ";
	else
		prompt = "minishell> ";
	input = readline((const char *)prompt);
	if (!input)
		return (NULL);
	new_node = ft_lstnew(input);
	if (!new_node)
	{
		free(input);
		std_error(NULL, MEM_FAIL);
		return (NULL);
	}
	ft_lstadd_front(get_list_head(), new_node);
	return (input);
}

// docs
void	w_free(void *ptr_to_free)
{
	t_list	**lst_head;
	t_list	*current_node;
	t_list	*previous_node;

	if (!ptr_to_free)
		return ;
	lst_head = get_list_head();
	current_node = *lst_head;
	previous_node = NULL;
	while (current_node && current_node->content != ptr_to_free)
	{
		previous_node = current_node;
		current_node = current_node->next;
	}
	if (!current_node)
	{
		free(ptr_to_free);
		return ;
	}
	if (!previous_node)
		*lst_head = current_node->next;
	else
		previous_node->next = current_node->next;
	ft_lstdelone(current_node, &free);
}

// delete after everywhere this is replaced by the original function
// also in utils.h
// for testing only
void	*w_malloc(size_t size)
{
	return (track(malloc(size)));
}

// delete after everywhere this is replaced by the original function
// also in utils.h
// for testing only
void	*w_calloc(size_t count, size_t size)
{
	return (track(ft_calloc(count, size)));
}
