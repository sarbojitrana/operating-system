// #include <unistd.h>      // for getpid() and write()
// #include <sys/types.h>   // for pid_t
// #include <iostream>

// int main() {
//     pid_t pid = getpid();  // 📌 OS: Returns the current process ID (PID) from the kernel

//     std::cout << "My PID is: " << pid << std::endl;

//     const char* msg = "Hello from a syscall\n";
//     write(STDOUT_FILENO, msg, 22);  // 📌 OS: Performs a direct system call to write 22 bytes to stdout (file descriptor 1)
//                                     //      STDOUT_FILENO is the macro for standard output (value: 1)
//                                     //      Unbuffered output — goes straight to the terminal via kernel
//     return 0;
// }

#include <unistd.h>
#include <sys/types.h>
#include <iostream>

using namespace std;

int main(){
    pid_t pid = getpid() ;
    cout << "PID NO : " << pid << endl;

    const char* msg = "Hello from a syscall cpp\n";

    write(STDOUT_FILENO , msg, 22) ;

    return 0;
}




