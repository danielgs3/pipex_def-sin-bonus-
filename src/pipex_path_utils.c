/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_path_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danielg3 <danielg3@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 00:00:00 by danielg3          #+#    #+#             */
/*   Updated: 2026/02/12 11:28:06 by danielg3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	*ft_getenv(char *name, char **env)
{
	int		i;
	int		j;
	char	*sub;

	i = 0;
	while (env[i])
	{
		j = 0;
		while (env[i][j] && env[i][j] != '=')
			j++;
		sub = ft_substr(env[i], 0, j);
		if (ft_strncmp(sub, name, j) == 0)
		{
			free(sub);
			return (env[i] + j + 1);
		}
		free(sub);
		i++;
	}
	return (NULL);
}

static char	*find_path(char **allpath, char *cmd)
{
	int		i;
	char	*exec;
	char	*path_part;

	i = -1;
	while (allpath[++i])
	{
		path_part = ft_strjoin(allpath[i], "/");
		exec = ft_strjoin(path_part, cmd);
		free(path_part);
		if (access(exec, F_OK | X_OK) == 0)
			return (exec);
		free(exec);
	}
	return (NULL);
}

char	*obt_path(char *cmd, char **env)
{
	char	*exec;
	char	**allpath;

	if (!cmd || !*cmd)
		return (NULL);
	allpath = ft_split(ft_getenv("PATH", env), ':');
	if (!allpath)
		return (NULL);
	exec = find_path(allpath, cmd);
	ft_free_tab(allpath);
	if (exec)
		return (exec);
	return (ft_strdup(cmd));
}
