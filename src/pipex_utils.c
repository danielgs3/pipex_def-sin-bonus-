/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danielg3 <danielg3@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 11:06:28 by danielg3          #+#    #+#             */
/*   Updated: 2026/02/10 11:06:28 by danielg3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	exit_manager(int n_exit)
{
	if (n_exit == 1)
		ft_putstr_fd("./pipex infile cmd cmd outfile\n", 2);
	exit(0);
}

int	open_file(char *file, int in_or_out)
{
	int	fdr;

	if (in_or_out == 0)
		fdr = open(file, O_RDONLY, 0777);
	if (in_or_out == 1)
		fdr = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fdr == -1)
	{
		perror(file);
		exit(1);
	}
	return (fdr);
}

void	ft_free_tab(char **tab)
{
	size_t	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}
