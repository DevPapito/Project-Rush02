#include "rush02.h"

int validate_positive_number(char *s)
{
	s = trim(s);
	int i = 0;
	while (s[i])
	{
		if (!is_digit(s[i]))
			return (0);
		i++;
	}
	return (1);
}

int validate_open_dicionary(char *ref)
{
	if (open(ref, O_RDWR) == -1)
		return (0);
	return (open(ref, O_RDWR));
}
