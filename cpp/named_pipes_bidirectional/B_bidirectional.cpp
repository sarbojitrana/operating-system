#include<iostream>
#include<unistd.h>
#include<fcntl.h>
#include<cstring>
#include<sys/stat.h>


using namespace std;

int main(){

    const char* fifoAtoB = "/tmp/fifo_AtoB" ;
    const char* fifoBtoA = "/tmp/fifo_BtoA" ;

    if (mkfifo(fifoAtoB, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo AtoB failed");
        exit(1);
    }

    if (mkfifo(fifoBtoA, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo BtoA failed");
        exit(1);
    }


    int fd_read = open(fifoAtoB, O_RDONLY);

    if(fd_read < 0){
        perror("Failed to open");
        exit(1) ;
    }

    int fd_write = open(fifoBtoA, O_WRONLY) ;

    if(fd_write < 0){
        perror("Failed to write");
        exit(1) ;
    }

    const char* msg = "This msg is from B side";

    ssize_t n1 = write(fd_write, msg, strlen(msg)) ;

    if(n1 < 0){
        perror("Failed to write from B");
        exit(1);
    }

    char buffer[100] ;

    ssize_t n2 = read(fd_read, buffer, sizeof(buffer)) ;

    if(n2 < 0){
        perror("Failed to read at B");
        exit(1);
    }

    buffer[n2] = '\0' ;

    cout << "[B] Received : " << buffer << endl;

    close(fd_read);
    close(fd_write) ;

    unlink(fifoAtoB);
    unlink(fifoBtoA);
 

    exit(0) ;

}