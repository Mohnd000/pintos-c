#include <stdbool.h>
#include "threads/interrupt.h"


#ifndef USERPROG_SYSCALL_H
#define USERPROG_SYSCALL_H

typedef int pid_t;
#define PID_ERROR ((pid_t) -1) /* Error value for pid_t. */


void syscall_init(void);

void sleep(int millis);
void halt (void);
bool create(const char *file, unsigned initial_size);
int open (const char *file);
void close (int fd);
bool remove (const char *file_name);
void seek (int fd, unsigned position);
unsigned tell (int fd);
int filesize (int fd);
int write (int fd, const void *buffer, unsigned size);
int read (int fd, void *buffer, unsigned size);
void exit (int status);
pid_t exec (const char *cmd_line);
int wait(int pid);


bool is_str_valid(const char * str_value);
bool is_valid(const void * value);
bool is_buf_valid(void * buffer, unsigned size_of_buf);

bool is_fd_valid(int fd);

#endif /* userprog/syscall.h */


// #ifndef USERPROG_SYSCALL_H
// #define USERPROG_SYSCALL_H
// #include <stdbool.h>
// #include "lib/user/syscall.h"

// //Validation:
// void validate_addr(void *addr);

// //System calls:
// void syscall_init(void);

// unsigned sys_tell(int fd);
// bool sys_create(const char* name, unsigned initial_size);
// int sys_open (const char *file);
// bool sys_remove(const char *file_name);

// #endif /* userprog/syscall.h */
