#include "rush02.h"

static int	buf_reserve(t_buf *b, size_t extra)
{
	size_t	need;
	size_t	new_cap;
	char	*new_data;

	if (!b || b->cap == 0)
		return (0);
	if (extra > (size_t)-1 - b->len - 1)
		return (0);
	need = b->len + extra + 1;
	if (need <= b->cap)
		return (1);
	new_cap = b->cap;
	while (new_cap < need)
	{
		if (new_cap > (size_t)-1 / 2)
		{
			new_cap = need;
			break ;
		}
		new_cap *= 2;
	}
	new_data = malloc(new_cap);
	if (!new_data)
		return (0);
	if (b->data && b->len > 0)
		ft_memcpy(new_data, b->data, b->len);
	free(b->data);
	b->data = new_data;
	b->cap = new_cap;
	return (1);
}

int	buf_init(t_buf *b, size_t cap)
{
	if (!b)
		return (0);
	if (cap == 0)
		cap = 1;
	b->data = malloc(cap);
	if (!b->data)
		return (0);
	b->data[0] = '\0';
	b->len = 0;
	b->cap = cap;
	return (1);
}

int	buf_append_mem(t_buf *b, const char *data, size_t n)
{
	if (!b || (!data && n > 0))
		return (0);
	if (!buf_reserve(b, n))
		return (0);
	if (n > 0)
		ft_memcpy(b->data + b->len, data, n);
	b->len += n;
	b->data[b->len] = '\0';
	return (1);
}

int	buf_append_str(t_buf *b, const char *s)
{
	if (!s)
		return (0);
	return (buf_append_mem(b, s, ft_strlen(s)));
}

int	buf_append_char(t_buf *b, char c)
{
	return (buf_append_mem(b, &c, 1));
}

char	*buf_take(t_buf *b, size_t *len)
{
	char	*data;

	if (!b)
		return (NULL);
	data = b->data;
	if (len)
		*len = b->len;
	b->data = NULL;
	b->len = 0;
	b->cap = 0;
	return (data);
}

void	buf_free(t_buf *b)
{
	if (!b)
		return ;
	free(b->data);
	b->data = NULL;
	b->len = 0;
	b->cap = 0;
}
