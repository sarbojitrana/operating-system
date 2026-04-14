import os
import sys


def main():

    pid = os.fork()

    if pid < 0:
        print("Fork Failed" , file=sys.stderr)
        sys.exit(1) 
    elif pid == 0:


        try:
            os.execvp("ls", ["ls", "-la" , "/"])
        except Exception as e:
            print(f"Exec failed : {e}", file=sys.stderr)
            sys.exit(1) 

    else:
        print(f"Parent's PID : {os.getpid()}, child's PID : {pid}, waiting for child....\n")
        _, status = os.waitpid(pid, 0)

        exit_code = os.WEXITSTATUS(status)
        print( f"Child exited with code : {exit_code}")

if __name__ == "__main__":
    main()
