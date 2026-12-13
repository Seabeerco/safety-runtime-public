#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>

// Signal handler used to interrupt blocking system calls
void handle_signal(int signal)
{
    // No action required for this test
}

int main(void)
{
    // Register SIGUSR1 handler without automatic syscall restart
    struct sigaction s_sig = {};
    s_sig.sa_handler = handle_signal;
    s_sig.sa_flags = 0;
    sigemptyset(&s_sig.sa_mask);

    if(sigaction(SIGUSR1, &s_sig, nullptr) != 0){
        fprintf(stderr, "sigaction failed: %s", strerror(errno));
        return 3;
    }

    printf("Before fork\n");

    // Create a child process
    pid_t pid = fork();

    if(pid == 0)
    {
        // Child: replace process image with application
        execl("./build/app", "app", nullptr);

        // Executed only if execl() fails
        fprintf(stderr, "Exec failed: %s \n", strerror(errno));
        _exit(7);
    }
    else if(pid > 0)
    {
        // Parent: wait for child termination
        int status = 0;
        pid_t wait_status = 0;

        printf("Parent: %d \n", getpid());

        while(1)
        {
            wait_status = waitpid(pid, &status, 0);

            if(wait_status == -1){
                int l_errno = errno;

                // Retry if waitpid() was interrupted by a signal
                if(l_errno == EINTR)
                {
                    fprintf(stderr, "waitpid interrupted (EINTR), retrying\n");
                    continue;
                }
                else{
                    // Unrecoverable waitpid() error
                    fprintf(stderr, "waitpid() failed %s\n", strerror(l_errno));
                    return 2;
                }
            }
            else if(wait_status > 0)
            {
                printf("pid: %d vs waitpid: %d \n", pid, wait_status);

                // Child terminated normally
                if(WIFEXITED(status)){
                    printf("Exit code: %d\n", WEXITSTATUS(status));
                }
                // Child terminated by a signal
                else if(WIFSIGNALED(status)){
                    printf("Terminated by signal: %d\n", WTERMSIG(status));
                }

                break;
            }
        }
    }
    else
    {
        // Child creation failed
        fprintf(stderr, "Fork failed: %s", strerror(errno));
        return 1;
    }
}