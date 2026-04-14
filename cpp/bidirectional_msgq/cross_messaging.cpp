#include <iostream>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>

using namespace std;

const int NUM_CHILDREN = 3;

struct message {
    long mtype;  // Message type: used to determine recipient
    struct {
        pid_t sender;
        pid_t recipient;
        char text[100];
    } body;
};

int main() {
    key_t key = ftok("progfile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);

    if (msgid == -1) {
        perror("msgget failed");
        exit(1);
    }

    pid_t children[NUM_CHILDREN];
    pid_t pids[NUM_CHILDREN];  // To store actual PIDs of each child

    for (int i = 0; i < NUM_CHILDREN; ++i) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            // Child process
            sleep(1);  // Ensure all children are ready before messaging

            message msg;
            msg.body.sender = getpid();

            // Hardcoded recipient per child
            // Child 0 → Child 1, Child 1 → Child 2, Child 2 → Child 0
            msg.body.recipient = getppid();  // Send to parent first
            switch (i) {
                case 0:
                    msg.mtype = 1;  // Parent type
                    msg.body.recipient = 9991;  // Dummy PID to identify child 1
                    strcpy(msg.body.text, "Hello from Child 0 to Child 1");
                    break;
                case 1:
                    msg.mtype = 1;
                    msg.body.recipient = 9992;
                    strcpy(msg.body.text, "Hey Child 2, greetings from Child 1");
                    break;
                case 2:
                    msg.mtype = 1;
                    msg.body.recipient = 9990;
                    strcpy(msg.body.text, "Child 0, message from Child 2");
                    break;
            }

            // Send message to parent
            msgsnd(msgid, &msg, sizeof(msg.body), 0);

            // Wait to receive message (from parent)
            msgrcv(msgid, &msg, sizeof(msg.body), getpid(), 0);
            cout << "Child [" << getpid() << "] received: " << msg.body.text << endl;

            exit(0);
        } else {
            children[i] = pid;
            pids[i] = pid;
        }
    }

    // Parent logic
    for (int i = 0; i < NUM_CHILDREN; ++i) {
        message msg;
        msgrcv(msgid, &msg, sizeof(msg.body), 1, 0);  // Receive from any child

        // Route based on hardcoded recipient
        int target_index = msg.body.recipient - 9990;
        msg.mtype = children[target_index];  // Use child PID for targeted delivery
        msgsnd(msgid, &msg, sizeof(msg.body), 0);
    }

    for (int i = 0; i < NUM_CHILDREN; ++i) wait(nullptr);  // Wait for all children
    msgctl(msgid, IPC_RMID, nullptr);  // Clean up queue

    return 0;
}
