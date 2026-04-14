#include<iostream>
#include<unistd.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<cstring>

using namespace std;

#define MSG_SIZE 128

struct msgbuff{
    long mtype;
    char mtext[MSG_SIZE];
};

int main(){

    key_t key1 = ftok("progfile1", 65);
    key_t key2 = ftok("progfile2", 75);

    if(key1 < 0 || key2 < 0){
        perror("ftok failed");
        exit(1) ;
    }

    int msgid1 = msgget(key1, 0666 | IPC_CREAT);
    int msgid2 = msgget(key2, 0666 | IPC_CREAT);

    pid_t pid = fork(); 

    if(pid < 0){
        perror("Fork failed");
        exit(1) ;
    }

    if(pid == 0){

        msgbuff message ;

        message.mtype  = 1 ;

        strcpy(message.mtext, "Hello form the client") ;

        msgsnd(msgid1, &message , strlen(message.mtext) + 1, 0) ;

        msgrcv(msgid2, &message, sizeof(message.mtext), 1, 0) ;

        cout << "[CLIENT] Received : " << message.mtext << endl;

    }
    else{

        sleep(1) ;

        msgbuff message ;
        msgrcv(msgid1, &message, sizeof(message.mtext), 1, 0) ;

        cout << "[SERVER] Received : " << message.mtext << endl;

        message.mtype = 1;

        strcpy(message.mtext , "Hello from the server") ;

        msgsnd(msgid2, &message, strlen(message.mtext)+1, 0) ;

        sleep(1) ;

        msgctl(msgid1, IPC_RMID, NULL);
        msgctl(msgid2, IPC_RMID, NULL);

    }

    exit(0) ;


}