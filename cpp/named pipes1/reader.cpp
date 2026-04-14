#include<iostream>
#include<fcntl.h>
#include<sys/stat.h>
#include<unistd.h>


using namespace std;

int main(){

    const char* fifopath = "/tmp/myfifo" ;

    mkfifo(fifopath, 0666) ;

    int fd = open(fifopath, O_RDONLY);

    if(fd < 0){
        perror("Open Failed");
        exit(0) ;
    }

    char buffer[100] ;

    ssize_t n = read(fd, buffer, sizeof(buffer)) ;

    if(n < 0){
        perror("Read Failed");
        exit(0) ;
    }

    if(n > 0){
        buffer[n] = '\0' ;
        cout << "Received : " << buffer << endl;
    }

    close(fd);

    exit(1) ;



}
