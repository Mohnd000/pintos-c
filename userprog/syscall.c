#include "userprog/syscall.h"
#include "threads/interrupt.h"
#include "threads/thread.h"

#include <stdio.h>
#include <syscall-nr.h>
#include <stdlib.h>
#include <stdbool.h>
#include <devices/timer.h>
#include <devices/input.h>
#include <userprog/process.h>
#include "pagedir.h"
#include "threads/vaddr.h"


static void syscall_handler(struct intr_frame*);
void syscall_init(void)
{
   intr_register_int(0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static void syscall_handler(struct intr_frame* f ) //UNUSED
{
   
	if (!is_buf_valid(f->esp,6)){
		exit(-1);
	}
    // if( !is_valid(f->esp)|| !is_valid(f->esp+4)|| !is_valid(f->esp+8)) {
    //     exit(-1);
    // }


    int operation = *(int*)f->esp;
   
    int fd ;            //= *(int*);
    void *bf ;          //= *(void**);
    unsigned size_ ;            //= *(int*);
    void * file_name;    //= *(char*);
    int status;
    unsigned pos;
    int ms ;
    int pid;
    const char* cmd_line;

switch (operation)
{
   case SYS_HALT: /* (0) Halt the operating system. */
        halt();
        break;
   case SYS_EXIT: /* (1) Terminate this process. */
    if (!is_valid(f->esp+4)){
        exit(-1);
     }
        status = *(int*)(f->esp+4);
        exit(status);
        break;
   case SYS_EXEC: /* (2) Start another process. */
        if (!is_valid(f->esp+4)){
            exit(-1);
         }
        cmd_line = *(char**)(f->esp+4);
        if(!is_str_valid(cmd_line)) {
            exit(-1);
            }    
        f->eax = exec(cmd_line);
        break;
   case SYS_WAIT: /* (3) Wait for a child process to die. */
        if (!is_valid(f->esp+4)){
            exit(-1);
        }
        pid = *(int*)(f->esp+4);
        f->eax = wait(pid);
        break;
   case SYS_CREATE:  /* (4) Create a file. */
   if (!is_valid(f->esp+4) || !is_valid(f->esp+8)){
        exit(-1);
     }
     file_name = *(char**)(f->esp+4);
        if( !is_str_valid(file_name)) {
            exit(-1);
        }
        size_ = *(int*)(f->esp+8);
        f->eax = create(file_name,size_);
        break;
   case SYS_REMOVE: /* (5) Delete a file. */
    if (!is_valid(f->esp+4)){
        exit(-1);
     }
   file_name = *(char**)(f->esp+4);
        if(!is_str_valid(file_name)) {
            exit(-1);
            }
        f->eax = remove(file_name);
        break;
   case SYS_OPEN: /* (6) Open a file. */
       if (!is_valid(f->esp+4)){
        exit(-1);
       }
         file_name = *(void**)(f->esp+4);
        if(!is_str_valid(file_name)) {
            exit(-1);
            }
        f->eax = open(file_name);
        break;
   case SYS_FILESIZE: /* (7) Obtain a file's size. */
        if (!is_valid(f->esp+4)){
        exit(-1);
     }
        fd =*(int*)(f->esp+4);
        if(!is_fd_valid(fd))  {
            exit(-1);
            }
        f->eax = filesize(fd); 
        break;
   case SYS_READ: /* (8) Read from a file. */
        if (!is_valid(f->esp+4) || !is_valid(f->esp+8) || !is_valid(f->esp+12)){
        exit(-1);
    	} 
        fd =*(int*)(f->esp+4);
        bf =*(void**)(f->esp+8);
        size_ =*(unsigned*)(f->esp+12);
		if(  !is_buf_valid(bf, size_) || !is_fd_valid(fd)){
			exit(-1);
		}
        f->eax = read(fd,bf,size_);
        break;
   case SYS_WRITE: /* (9) Write to a file. */
      if (!is_valid(f->esp+4) || !is_valid(f->esp+8) || !is_valid(f->esp+12)){
        exit(-1);
     } 
        fd =*(int*)(f->esp+4);
        bf =*(void**)(f->esp+8);
        size_ =*(unsigned*)(f->esp+12);
           if(  !is_buf_valid(bf, size_) || !is_fd_valid(fd)){
                exit(-1);
            }
        f->eax = write(fd,bf,size_);
        break;
   case SYS_SEEK: /* (10) Change position in a file. */
     if (!is_valid(f->esp+4) || !is_valid(f->esp+8)){
        exit(-1);
     } 
        fd =*(int*)(f->esp+4);
        pos =*(unsigned*)(f->esp+8);
        if(!is_fd_valid(fd)){
            exit(-1);
            } 
        seek( fd, pos);
        break;
   case SYS_TELL: /* (11) Report current position in a file. */
         if (!is_valid(f->esp+4)){
        exit(-1);
     }
         fd =*(int*)(f->esp+4);
        if(!is_fd_valid(fd)){
            exit(-1);
            }
        f->eax = tell( fd);
        break;
   case SYS_CLOSE: /* (12) Close a file. */
         if (!is_valid(f->esp+4)){
        exit(-1);
     }
        fd =*(int*)(f->esp+4);
        if( !is_fd_valid(fd)){
            exit(-1);
            }
        close(fd);
        break;
   case SYS_SLEEP: 
  if (!is_valid(f->esp+4)){
        exit(-1);
     }
        ms = *(int*)(f->esp+4);
        sleep(ms);
        break;
   default:
        exit(-1);
        break;
}
}   
    
pid_t exec(const char* cmd_line){
    pid_t pid = (pid_t) process_execute(cmd_line);
    return pid;
    }

void sleep(int millis){
   int64_t ml = (int64_t)millis;
   timer_msleep(ml);
}

int wait(int pid){
   tid_t tid = (tid_t)pid;
   return process_wait(tid);
}

void halt (void ){
   shutdown_power_off();
}

bool create (const char *file, unsigned initial_size){
   return filesys_create(file, initial_size);
}

int open(const char *file){
   struct thread *th = thread_current();
   int fd;
   if (filesys_open(file) == NULL){return -1;}
   for(int i=0; i<128; i++){
       if (th->file_descriptor[i].file==NULL){
           th->file_descriptor[i].file = filesys_open(file);
           th->file_descriptor[i].fd = i+2;
           fd = th->file_descriptor[i].fd;
           return fd;
       }
   }
   return -1;
}

void close (int fd){
    
   struct thread *th = thread_current();
   

   char * file;
   if(th->file_descriptor[fd-2].file != NULL){
       file = th->file_descriptor[fd-2].file;
       }

   th->file_descriptor[fd-2].file = NULL;
   th->file_descriptor[fd-2].fd = 0;
   file_close(file);
}

bool remove (const char *file_name){
   return filesys_remove(file_name);
}

void seek (int fd, unsigned position){
   struct thread *th = thread_current();
   

   file_seek(th->file_descriptor[fd-2].file, position);
}

unsigned tell (int fd){
   struct thread *th = thread_current();

   return file_tell(th->file_descriptor[fd-2].file);
}

int filesize (int fd){
   struct thread *th = thread_current();
   


   int file_size = (int) file_length(th->file_descriptor[fd-2].file);
   return file_size;
}

int write (int fd, const void *buffer, unsigned size){
   struct thread *th = thread_current();
   
   
   if(fd == 1){
       putbuf(buffer,size);
       return size;
   }

   if(th->file_descriptor[fd-2].file != NULL){
       
       int fileWrite = (int) file_write(th->file_descriptor[fd-2].file, buffer, size);
       return fileWrite;
   }
           
return -1;

}

int read (int fd, void *buffer, unsigned size){

struct thread *th = thread_current();

   
   if(fd == 0){
       for(int i = 0; i<size;i++){
       printf("%c",input_getc());
       }
       return size;
   }

   if(th->file_descriptor[fd-2].file != NULL){
       int fileRead = (int) file_read(th->file_descriptor[fd-2].file, buffer, size);
       return fileRead;
   } 
return -1;   
}






void exit (int status){
   struct thread *th = thread_current();

   if (th->current_child != NULL){
      th->current_child->exit_status=status;//not sure
   }

    printf( "%s: exit(%d)\n" , thread_name() , status);
   for(int i=0; i<128; i++){
       close(th->file_descriptor[i].fd);
       th->file_descriptor[i].file = NULL;
       th->file_descriptor[i].fd = 0;
   }

   thread_exit();
}

bool is_valid(const void * value){
    if ( value ==NULL ){
        return false;
    }
    if ( is_user_vaddr(value) && pagedir_get_page(thread_current()->pagedir, value) != NULL ){
            return true;
    }
    return false;
}
bool is_str_valid(const char *str_value) {
    if (str_value == NULL) {
        return false;
    }
    if (!is_valid(str_value)) {
        return false;
    }
    while (*str_value != '\0') {
        const char *temp = str_value;
        if (!is_valid(temp)) {
            return false;
        }
        str_value++;
    }
    return true;
}


bool is_buf_valid(void *buffer, unsigned size_of_buf){


 if (buffer ==NULL){
        return false;
      }
	if(!is_valid(buffer)) return false; 
if(!is_valid(buffer+size_of_buf)) return false; 

	
        for (unsigned i = 0; i < size_of_buf; i++){ 	
            if(i % PGSIZE == 0){
                if(!is_valid(buffer + i)) return false; 
                }
                if(!is_user_vaddr(buffer + i)){
                return false;
            }

	}
	return true;
}


bool is_fd_valid(int fd){
    if (fd<0 || fd >=128){
        return false;
    }
    return true;
}

