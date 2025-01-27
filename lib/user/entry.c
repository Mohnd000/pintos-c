#include <syscall.h>
#include "threads/vaddr.h"
#include <stddef.h>
#include <string.h>
#include <threads/init.h>

#include <stddef.h>
#include <string.h>
/////////////////////////7
int main(int, char*[]);
void _start(int argc, char* argv[]);

void _start(int argc, char* argv[])
{
	exit(main(argc, argv));
}
