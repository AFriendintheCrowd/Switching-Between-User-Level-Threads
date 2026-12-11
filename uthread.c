#include "stdio.h" // For printf().
#include "stdlib.h" // for exit().
#include "stdint.h" // type casting ints.

enum state{
    FREE,
    RUNNING,
    RUNNABLE
};

int thread_counter = 0;

#define STACK_SIZE 8192
#define MAX_THREAD 4

typedef struct thread thread_t, *thread_p;

struct thread {
	uintptr_t rsp; // Stack pointer, no idea whether this should be sp or rsp.
    char stack[STACK_SIZE];
    int state;
    int thread_id;
};

static thread_t all_thread[MAX_THREAD];
thread_p  current_thread;
thread_p  next_thread;
extern void thread_switch(void);

void thread_init() {
    // main is thread 0.
    current_thread = &all_thread[0];
    current_thread->state = RUNNING;
    current_thread->thread_id = 0;
}


static void thread_schedule(void) {

    thread_p t;

    // Find a runnable thread.
    for ( t = all_thread; t < all_thread + MAX_THREAD; t++ ) {
        if ( t->state == RUNNABLE && t != current_thread ) {
            next_thread = t;
            break;
        }
    }

    // If the current thread is the only runnable thread, run it.
    // next thread to current thread so that we run it as next.
    if ( t >= all_thread + MAX_THREAD && current_thread->state == RUNNABLE) {
        next_thread = current_thread;
    }

    // If the next thread is 0 (MAIN), then exit.
    if ( next_thread == 0 ) exit(EXIT_FAILURE);

    // Finally, switch the thread.
    // DONT FORGET TO SET THE CURRENT THREAD.
    if ( current_thread != next_thread ) {
        next_thread->state = RUNNING;
        printf("curr: %d, next: %d\n", current_thread->thread_id, next_thread->thread_id);
        thread_switch();
    } else { // No more runnable threads?
        next_thread = 0;
    }

}


void thread_create(void (*func)(void)) {
	
    thread_p t;

    for ( t = all_thread; t < all_thread + MAX_THREAD; t++ ) {
        if ( t->state == FREE ) break;
    }
    
    thread_counter++;
    t->thread_id = thread_counter; // The new thread should have a greater id than the old thread.
    t->rsp = (uintptr_t) (t->stack + STACK_SIZE); // Set the pointer to the top of the stack.
    t->rsp -= 8; // Make space for return address.
    * (uintptr_t *) (t->rsp) = (uintptr_t)func; // Push return address onto the stack
    t->rsp -= 120; // Make space for registers that thread_switch expects.
    t->state = RUNNABLE;

}

// Free up the current thread then schedule the next one.
void thread_yield() {
    current_thread->state = RUNNABLE;
    thread_schedule();
}

void my_thread() {
    printf("My thread running is %d.\n", current_thread->thread_id);
    for (int i = 0; i<10; i++) {
        printf("iteration: %d\n", i);
        fflush(stdout);
        thread_yield();
    }
    // Leave and go to the next thread.
    printf("My thread: exit.\n");
    current_thread->state = FREE;
    thread_schedule();
}



int main() {
	
	
    thread_init();
    
    thread_create(my_thread);
    thread_create(my_thread);
    thread_schedule();
    
    return 0;
}
