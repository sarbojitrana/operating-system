// package main

// import (
// 	"fmt"
// 	"os"
// 	"syscall"
// )

// func main() {
// 	pid := os.Getpid() // Go syscall wrapper
// 	fmt.Println("My PID is:", pid)

// 	msg := []byte("Hello from syscall\n")
// 	syscall.Write(1, msg) // 1 is STDOUT
// }

package main

import(
	"fmt"
	"os"
	"syscall"
)

func main(){
	pid := os.Getpid() 
	fmt.Println(" PID number : ", pid)

	msg := []byte("Hello, this is from syscall go\n")

	n, err := syscall.Write(1, msg)
	// fmt.Printf(n)
	fmt.Printf("Wrote %d bytes\n", n)

	if err != nil{
		fmt.Println("Write Failed : ", err)
	}
	fmt.Printf("Wrote %d bytes\n", n)
}
