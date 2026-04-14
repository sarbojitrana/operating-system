#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>
#include <fcntl.h>

using namespace std;


int main(){

    int pipefd[2];


    if(pipe(pipefd) == -1){
        perror("Pipe Failed");
        return 1;
    }


    pid_t pid = fork();

    if(pid < 0){
        perror("Fork Failed");
        return 1;
    }

    if(pid == 0){

        close(pipefd[1]);

        char buffer[100];

        ssize_t n = read(pipefd[0], buffer, sizeof(buffer));

        if(n <  0){
            perror("Read Failed");
            return 1;
        }

        buffer[n]  = '\0' ;
        cout << "Child received : " << buffer << endl;

        for(int i = 0; i< 6 ; i++){
            int fd = fcntl(i, F_GETFD);
            
            cout << "FD " << i << " -> " << (fd != -1 ? "OPEN" : "CLOSED") << endl;
            
        }


        close(pipefd[0]);

    }
    else{

        close(pipefd[0]);

        const char* msg = "Hello son it's me yo Daddy" ;
        ssize_t n = write(pipefd[1], msg, strlen(msg));

        if( n < 0){
            perror("Write Failed");
            return 1;
        }

        for(int i = 0; i< 6 ; i++){
            int fd = fcntl(i, F_GETFD);

            cout << "FD " << i << " -> " << (fd != -1 ? "OPEN" : "CLOSED") << endl;

        }

        
        close(pipefd[1]);


        wait(NULL);

    }

    

    return 0;


}