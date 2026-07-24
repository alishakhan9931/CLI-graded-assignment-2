#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child Process: Simulating an unresponsive task (infinite loop)
        printf("Child process (PID: %d) started. Simulating unresponsive task...\n", getpid());
        while(1) {
            sleep(1); 
        }
    } else {
        // Parent Process: Monitoring
        printf("Parent process (PID: %d) monitoring child (PID: %d)...\n", getpid(), pid);
        
        // Wait for 3 seconds, then simulate timing out
        sleep(3);
        printf("Child process is unresponsive. Sending SIGKILL...\n");
        
        // Terminate the unresponsive child
        kill(pid, SIGKILL);
        
        // Wait for the child to prevent it from becoming a zombie
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFSIGNALED(status)) {
            printf("Child process terminated by signal %d. Zombie prevented.\n", WTERMSIG(status));
        }
    }
    return 0;
}