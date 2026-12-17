#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>

#define RUNNING             0
#define S_DOWN_IN_PROGRESS  1
#define FINISHED            2

volatile sig_atomic_t shutdown_requested = 0;

void handle_sigchld(int signal){
    // no action for now: release sigsuspend
}

void handle_sigterm(int signal)
{
    shutdown_requested = 1;
}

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
        fprintf(stderr, "sigaction for SIGUSR1 failed: %s", strerror(errno));
        return 3;
    }

    struct sigaction term_sig = {};
    term_sig.sa_handler = handle_sigterm;
    term_sig.sa_flags = 0;
    sigemptyset(&term_sig.sa_mask);

    if(sigaction(SIGTERM, &term_sig, nullptr) != 0){        
        fprintf(stderr, "sigaction for SIGTERM failed: %s", strerror(errno));
        return 3;
    }

    struct sigaction chld_sig = {};
    chld_sig.sa_handler = handle_sigchld;
    chld_sig.sa_flags = 0;
    sigemptyset(&chld_sig.sa_mask);

    if(sigaction(SIGCHLD, &chld_sig, nullptr) != 0){        
        fprintf(stderr, "sigaction for SIGCHLD failed: %s", strerror(errno));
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
        int ch_p_state = RUNNING;
        pid_t wait_status = 0;

        sigset_t mask, old_mask;
        sigemptyset(&mask);
        sigaddset(&mask, SIGTERM);
        sigaddset(&mask, SIGCHLD);

        printf("Parent: %d \n", getpid());

        if(sigprocmask(SIG_BLOCK, &mask, &old_mask) == -1)
        {
            fprintf(stderr, "sigprocmask failed: %s", strerror(errno));
            return 2;
        }

        while(1)
        {
            if(ch_p_state == RUNNING && shutdown_requested)
            {
                if(kill(pid, SIGTERM) == -1)
                {
                    fprintf(stderr, "Kill of child process %d failed: %s \n", pid, strerror(errno));
                }
                ch_p_state = S_DOWN_IN_PROGRESS;
            }

            wait_status = waitpid(pid, &status, WNOHANG);

            if(wait_status == -1){
                int l_errno = errno;

                // Retry if waitpid() was interrupted by a signal
                if(l_errno == EINTR)
                {
                    fprintf(stderr, "waitpid interrupted (EINTR)\n");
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

                ch_p_state = FINISHED;
                break;
            }
            else if(wait_status == 0) // child still running
            {
                sigsuspend(&old_mask);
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