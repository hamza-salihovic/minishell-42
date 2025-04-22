/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 18:37:39 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/22 23:40:27 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "minishell.h"

//----------pwd.c----------//

int	b_pwd(void);

//----------exit.c----------//

int	b_exit(bool interactive, int last_exit, char **args);

//----------env.c----------//

int	b_env(char **envp);

#endif