#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {

    /* ---------- PIPE COMMUNICATION ---------- */

    int fd[2];
    pid_t pid;
    char write_msg[] = "Hello from Parent using Pipe";
    char read_msg[100];

    pipe(fd);

    pid = fork();

    if (pid > 0) {
        // Parent Process

        close(fd[0]); // Close read end

        write(fd[1], write_msg, strlen(write_msg) + 1);

        close(fd[1]);

        wait(NULL);
    }
    else {
        // Child Process

        close(fd[1]); // Close write end

        read(fd[0], read_msg, sizeof(read_msg));

        printf("PIPE MESSAGE:\n");
        printf("Child received: %s\n\n", read_msg);

        close(fd[0]);


        /* ---------- SHARED MEMORY ---------- */

        int shmid;
        char *str;

        // Create shared memory
        shmid = shmget((key_t)1234, 1024, 0666 | IPC_CREAT);

        // Attach shared memory
        str = (char*) shmat(shmid, NULL, 0);

        // Write data
        strcpy(str, "Hello using Shared Memory");

        printf("SHARED MEMORY MESSAGE:\n");
        printf("Data written and read: %s\n", str);

        // Detach shared memory
        shmdt(str);
    }

    return 0;
}