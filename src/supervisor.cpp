#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>

int main(void)
{
    printf("Before fork\n");
    pid_t pid = fork();
    if(pid == 0)
    {
        execl("./build/app", "app", nullptr);
        fprintf(stderr, "Exec failed: %s \n", strerror(errno));
        _exit(7);
    }
    else if(pid > 0)
    {
        int status = 0;
        pid_t wait_status = 0;
        printf("Parent: %d \n", getpid());
        wait_status = waitpid(pid, &status, 0);
        if(wait_status == -1){
            fprintf(stderr, "waitpid() failed %s", strerror(errno));
        }
        else if(wait_status > 0)
        {
            printf("pid: %d vs waitpid: %d \n", pid, wait_status);
            if(WIFEXITED(status)){
                printf("Exit code: %d\n", WEXITSTATUS(status));
            }
            else if(WIFSIGNALED(status)){
                printf("Terminated by signal: %d\n", WTERMSIG(status));
            }
        }
    }
    else
    {
        fprintf(stderr, "Fork failed: %s", strerror(errno));
    }
}