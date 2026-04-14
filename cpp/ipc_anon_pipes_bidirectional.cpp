#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<cstring>


using namespace std;

int main(){

    int pipefd1[2], pipefd2[2] ;  // pipefd1 -> child writes parent reads, pipe2 reverse

    if( pipe(pipefd1) == -1 || pipe(pipefd2) == -1){
        perror("Pipe Failed");
        exit(1) ;
    }

    pid_t pid = fork() ;

    if(pid == -1){
        perror("Fork Failed");
        exit(1) ;
    }

    if(pid == 0){

        // Write at child

        close(pipefd1[0]) ;

        const char *msg  = "Hello Dad, it's me your illegal child";

        ssize_t n1 = write(pipefd1[1], msg, strlen(msg));

        if(n1 < 0){
            perror("Write With Child Failed");
            exit(1) ;
        }

        close(pipefd1[1]);

        // Read at child


        close(pipefd2[1]);

        
        char buffer[100];

        ssize_t n2 = read(pipefd2[0], buffer, sizeof(buffer));

        if(n2< 0){
            perror("Read with Child Failed");
            exit(1) ;
        }

        buffer[n2] = '\0' ;
        
        cout << "Child received msg : " << buffer << endl;

        close(pipefd2[0]);

        

    }
    else{

        // read at parent

        close(pipefd1[1]);

        char buffer[100];

        ssize_t n1 = read(pipefd1[0], buffer, sizeof(buffer));

        if(n1 < 0){
            perror("Read at Parent Failed");
            exit(1) ;
        }

        buffer[n1] = '\0' ;


        cout << "Parent received msg : " << buffer << endl;

        close(pipefd1[0]);

        // write at parent


        close(pipefd2[0]);


        const char *msg = "Hello Son, i disown you" ;

        ssize_t n2 = write(pipefd2[1], msg, strlen(msg));

        if(n2 < 0){
            perror("Write at Parent Failed");
            exit(1) ;
        }

        close(pipefd2[1]) ;


        int status ;

        wait(&status);

    }

    

    exit(0) ;



}