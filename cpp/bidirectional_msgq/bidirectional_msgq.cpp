#include<iostream>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<unistd.h>
#include<cstring>

using namespace std;

struct msg_buffer{
    long msg_type;
    char msg_text[128];
};



int main(){
    
    key_t key = ftok("progfile", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT) ;  // msgget(key_t key, int msgflg)

    if(msgid == -1){
        perror("msgget failed");
        exit(1);
    }

    pid_t pid = fork() ;

    if(pid < 0){
        perror("fork failed");
        exit(1) ;
    }

    if(pid > 0){
        msg_buffer msg; 

        strcpy(msg.msg_text, "Hello from the parent") ;
        msg.msg_type = 1;
        msgsnd(msgid, &msg, sizeof(msg.msg_text), 0) ; // msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg)

        msgrcv( msgid, &msg, sizeof(msg.msg_text), 2, 0) ;
        cout << "Parent received : " << msg.msg_text << endl;
    }
    else{
        msg_buffer msg ;

        msgrcv(msgid, &msg, sizeof(msg.msg_text), 1, 0); //msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg)

        cout << "Child recieved : " << msg.msg_text << endl;

        strcpy(msg.msg_text, "hello from the child");
        msg.msg_type = 2;

        msgsnd(msgid, &msg, sizeof(msg.msg_text), 0) ;

    }

    if(pid > 0){

        sleep(1) ;
        msgctl(msgid, IPC_RMID, nullptr) ;  // msgctl(int msqid, int cmd, struct msqid_ds *buf)

    }
    exit(0) ;
}