#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>
#include <fcntl.h>

#define TEXT_SZ 2048 // 2MB

struct shared_use_st
{
    int user;
    char message[TEXT_SZ];
};

int main()
{
    int session = 1;
    void *shared_memory = (void *)0;
    struct shared_use_st *message_space;
    int shmid;
    char buffer[BUFSIZ];

    char *username1 = "user1@2004";
    char *username2 = "user2_88888";

    // Semaphore variable
    sem_t *sem = NULL; // Semaphore pointer

    // Semaphore name (used for inter-process synchronization)
    const char *sem_name = "/msg_sem";

    shmid = shmget((key_t)1234, sizeof(struct shared_use_st), 0666 | IPC_CREAT);

    if (shmid == -1)
    {
        fprintf(stderr, "shmget failed\n");
        exit(EXIT_FAILURE);
    }

    shared_memory = shmat(shmid, (void *)0, 0);

    if (shared_memory == (void *)-1)
    {
        fprintf(stderr, "shmat failed\n");
        exit(EXIT_FAILURE);
    }
    // printf("Memory attached at % X\n", (int)shared_memory);

    message_space = (struct shared_use_st *)shared_memory;

    sem = sem_open(sem_name, 0); // Open the existing semaphore (do not create)
    if (sem == SEM_FAILED)
    {
        perror("sem_open failed");
        exit(EXIT_FAILURE);
    }

    int last_user = 1;

    while (session)
    {
        if (last_user == 0)
        {
            sem_wait(sem);
            if (message_space->user == 0)
            {
                printf("%s: ", username2);
                fgets(buffer, BUFSIZ, stdin);
                strncpy(message_space->message, buffer, TEXT_SZ);
                message_space->user = 1;
                last_user = 1;

                if (strncmp(buffer, "end", 3) == 0)
                    session = 0;
            }
            sem_post(sem);
            sleep(5);
        }
        else if (last_user == 1)
        {
            sem_wait(sem);
            printf("%s: %s", username1, message_space->message);
            last_user = 0;
            if (strncmp(message_space->message, "end", 3) == 0)
                session = 0;
            sem_post(sem);
            sleep(0.5);
        }
    }

    if (sem_close(sem) == -1)
    {
        perror("sem_close failed");
        exit(EXIT_FAILURE);
    }

    // Remove semaphore from the system
    if (sem_name && sem_unlink(sem_name) == -1)
    {
        perror("sem_unlink failed");
        exit(EXIT_FAILURE);
    }

    if (shmdt(shared_memory) == -1)
    {
        fprintf(stderr, "shmdt failed\n");
        exit(EXIT_FAILURE);
    }
    if (shmctl(shmid, IPC_RMID, 0) == -1)
    {
        fprintf(stderr, "shmctl(IPC_RMID) failed\n");
        exit(EXIT_FAILURE);
    }
    exit(EXIT_SUCCESS);
}