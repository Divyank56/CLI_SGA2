#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        printf("Child (PID: %d) started processing...\n", getpid());
        sleep(10); 
        printf("Child finished naturally.\n");
        exit(0);
    } else {
        printf("Parent monitoring Child (PID: %d)\n", pid);
        int status;
        int time_elapsed = 0;
        int max_wait_time = 3;

        while (time_elapsed < max_wait_time) {
            pid_t result = waitpid(pid, &status, WNOHANG);
            if (result == pid) {
                printf("Child finished within time limit.\n");
                return 0;
            }
            sleep(1);
            time_elapsed++;
        }

        printf("\nTimeout reached! Child %d is unresponsive.\n", pid);
        printf("Sending SIGKILL...\n");
        kill(pid, SIGKILL); 

        waitpid(pid, &status, 0); 
        printf("Child terminated and reaped. Process table clean.\n");
    }
    
    return 0;
}
