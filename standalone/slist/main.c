#include "list.h"
#include <stdlib.h>
#include <stdio.h>

int main()
{
	struct list_item root;
	
	root.value = -1;
	root.next = NULL;
	
	append(&root , 4);
	append(&root, 2);
	append(&root, 3);

	input_sorted(&root,1);
	input_sorted(&root,3);
	input_sorted(&root,2);

	prepend(&root, 10);

	print(&root);
	clear(&root);

   


	
	/* Write your test cases here */
	return 0;
}

