/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 18:37:39 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/27 16:34:23 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "minishell.h"

//---------------------------UTILS---------------------------//
//----------arrays.c----------//

int		get_array_length(const void **array);
void	free_ptr_array(void **array);
char	**duplicate_str_array(const char **array);

//---------------------------PWD---------------------------//
//----------pwd.c----------//

int		b_pwd(void);

//---------------------------EXIT---------------------------//
//----------exit.c----------//

int		b_exit(bool interactive, int last_exit, char **args);

//---------------------------ENV---------------------------//
//----------env.c----------//

int		b_env(char **envp);

//---------------------------EXPORT---------------------------//
//----------export.c----------//
//----------export_without_args.c----------//

int		print_all(const char **envp);

#endif