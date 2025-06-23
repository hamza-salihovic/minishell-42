/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_status.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 16:25:37 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 16:53:35 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**
 * @brief Returns a pointer to the static exit code variable.
 *
 * This function provides access to a static integer that stores the
 * program's exit status. The static variable is initialized to 0 and
 * persists throughout the program's execution, ensuring consistent
 * access to the exit status from anywhere in the program.
 *
 * @return Pointer to the static exit code integer variable.
 *
 * @note This function uses a static variable to maintain state across
 *       function calls, making it thread-unsafe in multithreaded
 *       environments.
 */
static int	*get_exit_code_ptr(void)
{
	static int	exit_code = 0;

	return (&exit_code);
}

/**
 * @brief Retrieves the current exit status of the program.
 *
 * This function returns the current exit status code stored in the
 * static variable. The exit status represents the success or failure
 * of the last executed command or operation in the shell.
 *
 * @return Current exit status code as an integer. Typically 0 for
 *         success and non-zero values for various error conditions.
 *
 * @see set_exit_status()
 */
int	get_exit_status(void)
{
	return (*get_exit_code_ptr());
}

/**
 * @brief Sets the program's exit status to a new value.
 *
 * This function updates the static exit status variable with the
 * provided exit code value. The exit status is used to indicate
 * the success or failure of shell operations and commands to the
 * parent process or calling environment.
 *
 * @param new_exit_code The new exit status code to set. Should follow
 *                      standard Unix conventions where 0 indicates
 *                      success and non-zero values indicate various
 *                      error conditions.
 *
 * @note Exit codes are typically masked to 8 bits (0-255 range) when
 *       returned to the parent process.
 *
 * @see get_exit_status()
 */
void	set_exit_status(int new_exit_code)
{
	int	*exit_code_ptr;

	exit_code_ptr = get_exit_code_ptr();
	*exit_code_ptr = new_exit_code;
}
