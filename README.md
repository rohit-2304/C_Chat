# C Chat: Shared Memory and Semaphore Example

This project demonstrates a simple chat system implemented in C using **shared memory** and **semaphores** for inter-process communication. It consists of two programs, `person1.c` and `person2.c`, where two users can send messages back and forth, synchronizing their actions using semaphores.

## Files

- **person1.c**: Code for the first user (User1) in the chat.
- **person2.c**: Code for the second user (User2) in the chat.
- **README.md**: This file, which provides instructions and details about the project.

## Description

This project uses two key IPC (Inter-process Communication) mechanisms:
1. **Shared Memory**: A common memory space where both users can read and write messages.
2. **Semaphores**: Used for synchronization between the two users, ensuring that only one user can read or write at a time.

The communication flow works as follows:
1. **User1** sends a message, which is stored in shared memory.
2. **User2** reads the message from shared memory, prints it, and sends a response.
3. This back-and-forth continues until one of the users types "end", signaling the termination of the session.

The chat session is synchronized using a **semaphore** that controls the flow of messages, ensuring that each user waits for their turn.

## Compilation Instructions

1. **Clone the repository** (if you haven't already):
    ```bash
    git clone https://github.com/your-repo/C_chat.git
    cd C_chat
    ```

2. **Compile both `person1.c` and `person2.c`**:
    ```bash
    gcc person1.c -o person1 -lrt -lpthread
    gcc person2.c -o person2 -lrt -lpthread
    ```

   Here, `-lrt` and `-lpthread` flags are used to link the real-time library and the pthread library, which are necessary for working with semaphores and shared memory.

## Running the Program

1. Open two terminal windows to simulate two users.

2. In **Terminal 1**, run `person1`:
    ```bash
    ./person1
    ```

3. In **Terminal 2**, run `person2`:
    ```bash
    ./person2
    ```

4. The users can now send messages to each other. User1 types a message and User2 responds. The session will continue until either user types the word "end".

## How It Works

### 1. Shared Memory (`shmget`, `shmat`, `shmdt`, `shmctl`):
- The shared memory is created using `shmget`, and then it is attached to the process using `shmat`. Both `person1` and `person2` share the same memory, so they can read and write to the same location in memory.
- When the chat session is done, `shmdt` is called to detach the shared memory, and `shmctl` is used to remove the shared memory segment from the system.

### 2. Semaphores (`sem_open`, `sem_wait`, `sem_post`, `sem_close`, `sem_unlink`):
- A **semaphore** is used to synchronize access to the shared memory. When one user is writing a message, the other user is blocked from accessing the shared memory.
- The semaphore is initialized with `sem_open` and is used throughout the communication to control when a user can access the shared memory. After sending a message, the semaphore is posted (`sem_post`) to signal the other user that it is their turn to interact.
- When the session is finished, `sem_close` is called to close the semaphore, and `sem_unlink` is used to remove it from the system.

### 3. Message Format:
- Messages are stored in a `struct shared_use_st` that contains:
  - `int user`: To indicate which user sent the message (0 for `person1` and 1 for `person2`).
  - `char message[TEXT_SZ]`: The actual message content (up to 2048 characters).
  
### 4. Synchronization:
- The `last_user` variable helps manage the flow of messages between the two users.
- When `person1` sends a message, it updates the `message_space->user` to `0` and waits for `person2` to read the message. The same is true for `person2`—when they send a message, they set `message_space->user` to `1`.

## Notes
- The code is designed to be simple and focuses on demonstrating shared memory and semaphore synchronization. For a more robust application, consider adding error handling and improving the interface.
- Both programs will continue running until one of the users types the word `"end"`. When `"end"` is typed, both programs will terminate.

## Dependencies

- **GCC** (GNU Compiler Collection)
- **POSIX Semaphores** (part of `libpthread`)
- **Shared Memory** and **Semaphores** are part of the POSIX standard, so they are available on most Linux systems.

## Troubleshooting

- If you encounter any issues with semaphore creation or shared memory, ensure that the `IPC_RMID` operation is performed correctly and that semaphores are cleaned up properly using `sem_unlink`.
- If the program fails to run due to semaphore issues, check if any old semaphores or shared memory segments are still present in the system.


