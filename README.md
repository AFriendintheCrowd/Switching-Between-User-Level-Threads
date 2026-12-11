# Switching-Between-User-Level-Threads

# Code
Main initializes an array of structs that represent threads, with the first pointer at zeroth index. The thread_create function takes a void function, assign a new id number, create space for its stack and pointer to that stack, then runs its given function.

thread_yield stops the current thread and schedules a new thread to be run.

thread_schedule searches for the next thread struct in the array that is runnable. Once the next thread is found, it calls thread_switch to save its own context, set the next thread as the current one, and restore the saved registers from the next thread.

Chatgpt was used to translate the xv6 code into c code.

# Results

<img width="259" height="308" alt="image" src="https://github.com/user-attachments/assets/615c0055-b0de-42a9-9765-5ee729696d69" />

The code changes between the two threads, printing its current loop iteration before swapping to the next thread. Based on how the schedule code is set up, if a third thread is created, it will print all of its iterations last since the thread searching goes from the smallest index to the largest index. (It will never reach the third thread until thread one and two are complete. 
