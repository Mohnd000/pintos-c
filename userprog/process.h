#ifndef USERPROG_PROCESS_H
#define USERPROG_PROCESS_H

#include "threads/thread.h"
#include "threads/synch.h"
#include <stdbool.h>
#include "lib/kernel/list.h"


////////////////////lab4////////////////////////
struct child {
	
	const char* child_name;
	struct semaphore child_sema;
	struct list_elem child_elem;
	int exit_status;
	tid_t  child_tid;
};


////////////////////////////////////////////////

tid_t process_execute(const char* cmd_line);
int process_wait(tid_t);
void process_exit(void);
void process_activate(void);



// struct tid_threads{
// 	struct thread * thread;
// 	tid_t tid;
// 	struct list_elem elem;
// 	char* cmd;
// 	struct list *  child_list;
// 	int type;

// };

// void tid_threads_init(struct tid_threads * tt );

#endif /* userprog/process.h */
