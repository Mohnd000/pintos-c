#include "list.h"
#include <stdlib.h>
#include <stdio.h>

/* Puts x at the end of the list */
void append(struct list_item *first, int x){
    
    struct list_item *curr ;
	struct list_item *new = NULL;
	new = malloc(sizeof(struct list_item));
	new->value = x;
	new->next  = NULL;
	
	curr = first;
  	while (curr != NULL) {
		if(curr->next == NULL){
			curr->next = new;
			curr = new;
		}
    	curr = curr->next;}

}

/* Puts x at the start of the list */
void prepend(struct list_item *first, int x){ 
	
  	struct list_item *new = NULL;
	new = malloc(sizeof(struct list_item));

	new->value = first->value;
	new->next  = first->next;

	first->value = x;
	first->next = new;

	}

/* Find the first element in the list larger than x and
 * put x right before that element */
void input_sorted(struct list_item *first, int x){
	struct list_item *curr ;
	struct list_item *temp ;
	struct list_item *new = NULL;
	new = malloc(sizeof(struct list_item));
	new->value = x;
	new->next  = NULL;
	curr = first;

	while (curr != NULL) {
		if(curr->value > x){
			new->next = curr;
			temp->next = new;
			break;
		}
		temp = curr;
    	curr = curr->next;
	}
}

/* Prints all elements in the list */
void print(struct list_item *first){
printf("\n");

	while (first != NULL) {
	 	printf("%d ", first->value);
		//printf("%d ",first->next);
    	first = first->next;
		}
		printf("\n");
}

/* Free everything that is dynamically allocated */
void clear(struct list_item *first){

	struct list_item *temp ;
	struct list_item *curr ;

	curr = first->next;
	while (curr != NULL) {
		
	 	temp = curr;
    	curr = curr->next;
		free(temp);
		printf("Deleted! ");
		}

	
	
}

