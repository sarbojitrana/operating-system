package main

import(
	"fmt"
	"os"
	"syscall"
)

func main(){

	binary, args := "/bin/ls", []string{"ls", "-la", "/"}


	attr := &syscall.ProcAttr{
		Env : os.Environ(),
		Files : []uintptr{
			os.Stdin.Fd(),
			os.Stdout.Fd(),
			os.Stderr.Fd(),
		},
	}


	pid, err := syscall.ForkExec(binary, args, attr)

	if err != nil {
		fmt.Fprintf( os.Stderr, "ForkExec failed : %v \n", err)
		os.Exit(1)
	}

	fmt.Printf("Child Process spawned with PID : %d \n", pid )

	var ws syscall.WaitStatus

	_, err = syscall.Wait4(pid, &ws, 0, nil)

	if(err != nil){
		fmt.Fprintf( os.Stderr, "Wait4 failed : %v\n",err )
		os.Exit(1)
	}

	fmt.Printf("Child exited with code : %d\n", ws.ExitStatus())

}