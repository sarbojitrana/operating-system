#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <cstring>


using namespace std;

int main(){

    const char* fifopath = "/tmp/myfifo" ;

    if (mkfifo(fifopath, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        exit(1);
    }


    int fd = open(fifopath, O_WRONLY) ;

    if(fd < 0){
        perror("Open Failed");
        exit(1) ;
    }

    const char* msg = "Hello from the writer side brev";
    write(fd, msg, strlen(msg) ) ;

    close(fd);

    exit(1) ;

}