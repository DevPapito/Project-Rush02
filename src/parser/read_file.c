#include "rush02.h"

char	*read_file(const char *path, size_t *len)
{
	int		fd;
	t_buf	b;
	char	chunk[4096];
	ssize_t	n;

	if (!path || !len)
		return (NULL);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (NULL);
	if (!buf_init(&b, 4096))
	{
		close(fd);
		return (NULL);
	}
	n = read(fd, chunk, sizeof(chunk));
	while (n > 0)
	{
		if (!buf_append_mem(&b, chunk, (size_t)n))
		{
			buf_free(&b);
			close(fd);
			return (NULL);
		}
		n = read(fd, chunk, sizeof(chunk));
	}
	if (n < 0)
	{
		buf_free(&b);
		close(fd);
		return (NULL);
	}
	if (close(fd) < 0)
	{
		buf_free(&b);
		return (NULL);
	}
	*len = b.len;
	return (buf_take(&b, NULL));
}
