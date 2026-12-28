import os
import sys

#Determine which prompt to use based on command-line arguments
if len(sys.argv) == 1:
    prompt = "bsh: "
elif sys.argv[1] == "-":
    prompt = ""
else:
    prompt = sys.argv[1]

# Continuously prompt the user for input until they type "exit" or EOS is reached 
while True:
    # Prompt the user for input 
    print(prompt, end="", flush=True)

    # Read a line of input from the user
    line = sys.stdin.readline()

    # Check for EOF
    if line == "":
        break

    # Remove the trailing newline character from the input
    line = line.rstrip()

    # Check if the user has typed exit
    if line == "exit":
        os._exit(0)

    # Split the input into words using whitespace as the delimiter
    words = line.split()

    # Check if there are no words
    if not words:
        continue

    # Check if the command should run in the background
    background = words[-1] == "&"

    # Remove & from the command
    if background:
        words.pop()

    # Check if there are no words
    if not words:
        continue

    # Create a child process 
    pid = os.fork()

    # Check whether the code is running in the child process
    if pid == 0:
        # Replace the child process with the requested program
        try:
            os.execvp(words[0], words)
        # If execvp() fails, display the error associated with the request
        except OSError as e:
            print(f"{words[0]}: {e.strerror}")

        # Terminate the child process if execvp() failed
        os._exit(1)

    # The parent process waits for the child process to finish
    else:
        # If the command is running in the background, do not wait for it to finish
        if not background:
            # Keep waiting until wait() returns the PID of the child
            while True:
                child_pid, _ = os.wait()

                # Stop waiting once the requested command has finished
                if child_pid == pid:
                    break
