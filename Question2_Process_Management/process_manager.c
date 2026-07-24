#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        printf("Fork failed.\n");
        return 1;
    }

    if (pid == 0) {
        printf("Child Process Started. PID = %d\n", getpid());

        sleep(10);

        printf("Child Process Finished.\n");
        exit(0);
    } else {
        printf("Parent Process. PID = %d\n", getpid());

        sleep(3);

        printf("Child taking too long. Sending SIGTERM...\n");
        kill(pid, SIGTERM);

        wait(NULL);

        printf("Child process terminated and zombie prevented.\n");
    }

    return 0;
}