#include<iostream>
#include<unistd.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<sys/wait.h>
#include<cstring>

#define MSG_SIZE 128

using namespace std;

struct msgbuff{
    long mtype ;
    char mtext[MSG_SIZE] ;
};

int main(){

    key_t key = ftok("programfile", 65) ;

    if(key < 0){
        perror("ftok failed");
        exit(1) ;
    }
    
    int msgid = msgget(key, 0666 | IPC_CREAT) ;

    if(msgid < 0){
        perror("msgget failed");
        exit(1) ;
    }

    int children  = 3;
    // cout << "Enter the number of children : " ;
    // cin >> children;

    for(int ID = 1; ID <= children ; ID++) {

        pid_t pid = fork() ;


        if(pid < 0){
            perror("fork failed");
            exit(1);
        }

        if(pid == 0){

            msgbuff message;
            message.mtype = 100 + ID;

            char id[3] ;
             
            sprintf( id, "%d", ID) ;

            strcpy(message.mtext, "Hello from Child ") ;

            strcat(message.mtext, id) ;

            msgsnd(msgid, &message, strlen(message.mtext) + 1, 0);

            msgrcv(msgid, &message, sizeof(message.mtext), 1000 + ID, 0) ;

            cout << "[CHILD " << ID << " ] Received : " << message.mtext << endl << flush; 

            exit(0) ;

        }
        else{

            sleep(1) ;

            msgbuff message;
            
            msgrcv(msgid, &message, sizeof(message.mtext), 100 + ID, 0) ;

            cout << "[PARENT] Received from Child " <<  message.mtype - 100 << " : " << message.mtext << endl << flush;
            
            message.mtype = 1000 + ID ;

            char id[3] ;
            sprintf(id, "%d", ID) ;

            strcpy(message.mtext, "Hello Child ");

            strcat(message.mtext, id) ;

            msgsnd(msgid, &message, strlen(message.mtext) + 1, 0) ;
            


        }




    }

    while(wait(NULL)>0) ;

    msgctl(msgid, IPC_RMID, NULL);
    exit(0) ;
}