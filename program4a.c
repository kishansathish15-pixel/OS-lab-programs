#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#endif

int main()
{
#ifdef _WIN32
    const char pipe_name[] = "\\\\.\\pipe\\myfifo";
    HANDLE pipe = INVALID_HANDLE_VALUE;

    for (int attempt = 0; attempt < 50; ++attempt) {
        pipe = CreateNamedPipeA(
            pipe_name,
            PIPE_ACCESS_OUTBOUND,
            PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT,
            1,
            1024,
            1024,
            0,
            NULL
        );

        if (pipe != INVALID_HANDLE_VALUE) {
            break;
        }

        Sleep(100);
    }

    if (pipe == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Unable to create named pipe (error %lu)\n",
                (unsigned long)GetLastError());
        return 1;
    }

    printf("Waiting for Reader process to connect to the named pipe\n");
    if (!ConnectNamedPipe(pipe, NULL) &&
        GetLastError() != ERROR_PIPE_CONNECTED) {
        fprintf(stderr, "Unable to connect named pipe (error %lu)\n",
                (unsigned long)GetLastError());
        CloseHandle(pipe);
        return 1;
    }

    DWORD written;
    if (!WriteFile(pipe, "Hi", 2, &written, NULL) || written != 2) {
        fprintf(stderr, "Unable to write to named pipe (error %lu)\n",
                (unsigned long)GetLastError());
        CloseHandle(pipe);
        return 1;
    }

    CloseHandle(pipe);
#else
    int fd;
    const char *myfifo = "/tmp/myfifo";

    if (mkfifo(myfifo, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        return 1;
    }

    printf("Waiting for Reader process to read the FIFO File\n");
    fd = open(myfifo, O_WRONLY);
    if (fd == -1) {
        perror("open");
        unlink(myfifo);
        return 1;
    }

    if (write(fd, "Hi", 2) != 2) {
        perror("write");
        close(fd);
        unlink(myfifo);
        return 1;
    }

    if (close(fd) == -1) {
        perror("close");
        unlink(myfifo);
        return 1;
    }

    unlink(myfifo);
#endif
    return 0;
}