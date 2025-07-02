#include "get_next_line.h"
#include <fcntl.h>

int main()
{
	int fd;
	char *line;

	fd = open("test.txt", O_RDONLY);
	int i = 10;
	if(fd == -1)
		perror("open");
	while (i > 0)
	{
		line = get_next_line(fd);
		prinf("%s", line);
		i--;
	}
	return(0);
}