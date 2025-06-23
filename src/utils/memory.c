/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 19:31:52 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 14:14:00 by vpoka            ###   ########.fr       */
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

/**
 * @brief Tracks a dynamically allocated memory pointer in the global list.
 *
 * This function adds the provided pointer to the global memory tracking
 * list maintained by get_list_head(). It serves as a wrapper to ensure
 * automatic memory management throughout the minishell program. If the
 * pointer is NULL or if list node creation fails, the function performs
 * emergency cleanup and exits the program.
 *
 * @param ptr The memory pointer to be tracked. Can be any dynamically
 *            allocated memory that needs automatic cleanup management.
 *
 * @return The same pointer that was passed in, allowing for convenient
 *         assignment and tracking in a single operation.
 *
 * @note This function will terminate the program with ERROR exit code
 *       if memory allocation fails or if a NULL pointer is passed.
 * @note The function performs complete memory cleanup before exiting
 *       in case of failure.
 *
 * @see get_list_head()
 * @see w_free()
 */
void	*track(void *ptr)
{
	t_list	*new_node;

	if (!ptr)
	{
		ft_lstclear(get_list_head(), &free);
		std_error(NULL, MEM_FAIL);
		exit(ERROR);
	}
	new_node = ft_lstnew(ptr);
	if (!new_node)
	{
		free(ptr);
		ft_lstclear(get_list_head(), &free);
		std_error(NULL, MEM_FAIL);
		exit(ERROR);
	}
	ft_lstadd_front(get_list_head(), new_node);
	return (ptr);
}

/**
 * @brief Wrapper for readline that automatically tracks memory allocation.
 *
 * This function provides a safe wrapper around the readline library
 * function, automatically adding the returned string to the memory
 * tracking list. It sets appropriate signals based on the context
 * (normal shell or heredoc) and displays the corresponding prompt.
 *
 * @param sig_type The signal handling type to set. Use SIG_HEREDOC for
 *                 heredoc contexts, or other values for normal shell
 *                 operation. Determines both signal handling and prompt.
 *
 * @return A pointer to the input string read from stdin, or NULL if
 *         readline fails or memory allocation fails. The returned string
 *         is automatically tracked for memory management.
 *
 * @note The function handles two different prompts: "here-document> " for
 *       heredoc contexts and "minishell> " for normal operation.
 * @note If memory allocation for tracking fails, the input is freed and
 *       NULL is returned after displaying an error message.
 *
 * @see set_signals()
 * @see track()
 */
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

/**
 * @brief Safely frees memory and removes it from the tracking list.
 *
 * This function searches for the specified pointer in the global memory
 * tracking list and removes both the list node and the tracked memory.
 * If the pointer is not found in the tracking list, it falls back to
 * standard free() to handle untracked memory safely.
 *
 * @param ptr_to_free Pointer to the memory to be freed. Can be NULL
 *                    (in which case the function returns immediately),
 *                    tracked memory, or untracked memory.
 *
 * @note This function handles both tracked and untracked memory safely.
 *       If the pointer is not found in the tracking list, it will still
 *       attempt to free the memory using standard free().
 * @note The function properly maintains the linked list structure when
 *       removing nodes from any position (head, middle, or tail).
 *
 * @see get_list_head()
 * @see track()
 */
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
