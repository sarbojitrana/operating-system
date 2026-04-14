package main


import(
	"fmt"
	"os"
	"os/exec"
)


func main() {

	cmd := exec.Command("ls", "-la", "/")

	cmd.Stdout = os.Stdout
	cmd.Stderr = os.Stderr

	err := cmd.Start()

	if err != nil {
		fmt.Fprintf(os.Stderr, "Failed to start command: %v\n", err)
		os.Exit(1)
	}

	fmt.Printf("Spawned child process with PID: %d\n", cmd.Process.Pid)

	err = cmd.Wait()

	if err != nil{
		fmt.Fprintf(os.Stderr, "Command failed: %v\n", err)
		os.Exit(1)
	}

	fmt.Println("Child proces exited successfully")



}