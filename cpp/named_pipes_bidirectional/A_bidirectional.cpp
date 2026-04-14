#include<iostream>
#include<unistd.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<cstring> 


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

    int fd_write = open(fifoAtoB, O_WRONLY) ;

    if(fd_write < 0){
        perror("Failed to open");
        exit(1) ;
    }

    int fd_read = open(fifoBtoA, O_RDONLY) ;

    if(fd_read < 0){
        perror("Failed to open");
        exit(1) ;
    }

    const char* msg = "This msg is from A to B" ;
    char buffer[100] ;

    ssize_t n1 =  write(fd_write, msg, strlen(msg)) ;

    if(n1 < 0){
        perror("Write from A failed");
        exit(1) ;
    }

    ssize_t n2 =  read(fd_read, buffer, sizeof(buffer)) ;

    if(n2 < 0){
        perror("Read at A failed");
        exit(1) ;
    }

    buffer[n2] = '\0' ;
    

    cout << "[A] Received : " << buffer << endl;

    close(fd_read);
    close(fd_write);

    unlink(fifoAtoB);
    unlink(fifoBtoA);


    exit(0) ;


}



