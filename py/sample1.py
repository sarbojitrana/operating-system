import os
import sys


pid = os.getpid() 

print("PID NO : ", pid) 

msg = b"HELLO THIS IS A system CAll py\n"

os.write(1, msg)