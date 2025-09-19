/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vinpache <vinpache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 14:41:01 by vinpache          #+#    #+#             */
/*   Updated: 2025/09/16 17:18:20 by vinpache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	signal_handler(int signal, siginfo_t *info, void *context)
{
	static char	chr = 0;
	static int	bit_count = 0;

	(void)context;
	chr = (chr << 1) | (signal == SIGUSR1);
	bit_count++;
	if (bit_count == 8)
	{
		if (chr)
			write(1, &chr, 1);
		else
			write(1, "\n", 1);
		bit_count = 0;
		chr = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	ft_printf("🖥️  Server running\nPID: %d\n", getpid());
	sa.sa_sigaction = signal_handler;
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
}
