#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <semaphore.h>
#include <sys/fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define FIFO_NAME1 "myfifo1"
#define FIFO_NAME2 "myfifo2"
#define BUFF_SIZE 1024

int main()
{
    int pipe1_fd, pipe2_fd;
    char wr_buffer[BUFF_SIZE];
    char rd_buffer[BUFF_SIZE];

    memset(wr_buffer, '\0', sizeof(wr_buffer));
    memset(rd_buffer, '\0', sizeof(rd_buffer));

    int pipe1_mode, pipe2_mode;
    int res;
    int session = 1;
    int last_user = -1;
    char *username1 = "user1@2004";
    char *username2 = "user2_88888";

    while (session)
    {
        if (last_user != 0)
        {
            pipe1_mode = O_WRONLY;
            if (access(FIFO_NAME1, F_OK) == -1)
            {
                res = mkfifo(FIFO_NAME1, 0777);
                if (res != 0)
                {
                    fprintf(stderr, "Could not create FIFO \n");
                    exit(EXIT_FAILURE);
                }
            }
            printf("%s : ", username1);
            fgets(wr_buffer, sizeof(wr_buffer), stdin);
            pipe1_fd = open(FIFO_NAME1, pipe1_mode);
            if (pipe1_fd != -1)
            {
                printf("hello");
                write(pipe1_fd, wr_buffer, sizeof(wr_buffer));
                last_user = 0;
                close(pipe1_fd);
                sleep(1);
            }
        }
        else if (last_user == 0)
        {
            pipe2_mode = O_RDONLY;
            if (access(FIFO_NAME2, F_OK) == -1)
            {
                res = mkfifo(FIFO_NAME2, 0777);
                if (res != 0)
                {
                    fprintf(stderr, "Could not create FIFO \n");
                    exit(EXIT_FAILURE);
                }
            }

            pipe2_fd = open(FIFO_NAME2, pipe2_mode);
            if (pipe2_fd != -1)
            {
                read(pipe2_fd, rd_buffer, sizeof(rd_buffer));
                last_user = 1;
                printf("%s : %s", username2, rd_buffer);
                close(pipe2_fd);
                sleep(1);
            }
        }
    }
}