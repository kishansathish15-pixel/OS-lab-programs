#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>

static void print_child(void)
{
    printf("It is the child process and pid is %lu\n",
           (unsigned long)GetCurrentProcessId());

    for (int i = 0; i < 8; i++)
        printf("%d\n", i);
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--child") == 0)
    {
        print_child();
        return 0;
    }

    char executable[MAX_PATH];
    if (GetModuleFileNameA(NULL, executable, MAX_PATH) == 0)
    {
        printf("Unable to get the executable path\n");
        return EXIT_FAILURE;
    }

    char command_line[MAX_PATH + 16];
    snprintf(command_line, sizeof(command_line), "\"%s\" --child", executable);

    STARTUPINFOA startup_info;
    PROCESS_INFORMATION process_info;
    ZeroMemory(&startup_info, sizeof(startup_info));
    startup_info.cb = sizeof(startup_info);
    ZeroMemory(&process_info, sizeof(process_info));

    printf("It is the parent process and pid is %lu\n",
           (unsigned long)GetCurrentProcessId());

    if (!CreateProcessA(NULL, command_line, NULL, NULL, FALSE, 0, NULL, NULL,
                        &startup_info, &process_info))
    {
        printf("Error in creating the child process\n");
        return EXIT_FAILURE;
    }

    WaitForSingleObject(process_info.hProcess, INFINITE);
    CloseHandle(process_info.hThread);
    CloseHandle(process_info.hProcess);
    printf("Child is reaped\n");
    return 0;
}
#else
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    pid_t pid = fork();

    if (pid == 0)
    {
        printf("It is the child process and pid is %ld\n",
               (long)getpid());

        for (int i = 0; i < 8; i++)
            printf("%d\n", i);

        return 0;
    }
    else if (pid > 0)
    {
        int status;

        printf("It is the parent process and pid is %ld\n",
               (long)getpid());
        wait(&status);
        printf("Child is reaped\n");
    }
    else
    {
        perror("fork");
        return EXIT_FAILURE;
    }

    return 0;
}
#endif