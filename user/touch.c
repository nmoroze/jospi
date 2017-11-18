#include <inc/lib.h>

void
usage(void)
{
	printf("usage: touch file\n");
	exit();
}

void
umain(int argc, char **argv)
{
	if (argc < 2)
		usage();

	int fd = open(argv[1], O_WRONLY | O_CREAT); 
	close(fd);
	exit();
}

