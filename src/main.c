#include "rush02.h"
#include <stdio.h>

int main(int argc, char **argv)
{
	if (argc == 2)
	{
		if (!validate_positive_number(argv[1]))
		{
			write(STDOUT_FILENO, "Error\n", 6);
			return (0);
		}
		if (!validate_open_dicionary("numbers.dict"))
		{
			ft_putstr("Error: File numbers.dict no permitted or exist\n");
			return (0);
		}
	}
	else if (argc == 3)
	{
		if (!validate_positive_number(argv[2]))
		{
			ft_putstr("Error\n");
			return (0);
		}
		if (!is_valid_dicionary_file(argv[1]))
		{
			ft_putstr("Error: no prefix .dict in file ");
			ft_putstr(argv[1]);
			ft_putstr("\n");
			return (0);
		}
		if (!validate_open_dicionary(argv[1]))
		{
			ft_putstr("Error: File ");
			ft_putstr(argv[1]);
			ft_putstr(" no permitted or exist\n");
			return (0);
		}
	}
	else
		write(STDOUT_FILENO, "Error: Need args <number> or <dicionary ref> <number>\n", 54);
	return (0);
}
