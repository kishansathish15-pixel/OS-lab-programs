#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#endif

#define MAX_BUF 1024

int main()
{
#ifdef _WIN32
    const char pipe_name[] = "\\\\.\\pipe\\myfifo";
    char buf[MAX_BUF];
    DWORD bytes_read;

    HANDLE pipe = INVALID_HANDLE_VALUE;

    for (int attempt = 0; attempt < 50; ++attempt) {
        pipe = CreateFileA(
            pipe_name,
            GENERIC_READ,
            0,
            NULL,
            OPEN_EXISTING,
            0,
            NULL
        );

        if (pipe != INVALID_HANDLE_VALUE) {
            break;
        }

        Sleep(100);
    }

    if (pipe == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Unable to find named pipe (error %lu)\n",
                (unsigned long)GetLastError());
        return 1;
    }

    if (!ReadFile(pipe, buf, MAX_BUF - 1, &bytes_read, NULL)) {
        fprintf(stderr, "Unable to read from named pipe (error %lu)\n",
                (unsigned long)GetLastError());
        CloseHandle(pipe);
        return 1;
    }

    buf[bytes_read] = '\0';
    printf("Writer: %s\n", buf);
    CloseHandle(pipe);
#else
    int fd;
    const char *myfifo = "/tmp/myfifo";
    char buf[MAX_BUF];
    ssize_t bytes_read;

    fd = open(myfifo, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    bytes_read = read(fd, buf, MAX_BUF - 1);
    if (bytes_read == -1) {
        perror("read");
        close(fd);
        return 1;
    }

    buf[bytes_read] = '\0';
    printf("Writer: %s\n", buf);
    close(fd);
#endif
    return 0;
}
