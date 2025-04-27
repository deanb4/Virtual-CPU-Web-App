# Virtual CPU Project

## Overview

The Virtual CPU Project is a basic simulation of a CPU, designed to emulate the core functionality of a CPU. This project includes essential components such as registers, memory management, system calls, and file handling.

Here is the link to the webpage (When we do so):


## Authors and Roles

- **Carter Atnip**: Responsible for developing the assembler and ensuring proper conversion of
assembly language into machine code.
- **Dean Bar-Ner**: Responsible for the virtual CPU, designing and implementing the CPU
architecture and execution engine.
- **Muhammad Hashir**: Responsible for documentation/README, ensuring that the
documentation is clear, detailed, and overall well-maintained. 
- **Umer Seliya**: Responsible for UI/UX, designing and developing the graphical user interface for
user interaction.



# Building Requisites
After cloning the GIT repository there are two options for running the program:

## Option 1: Use Docker 

## Docker Setup

If you want to run the project using Docker, follow these steps to set up and run the project inside a container without needing to manually install all dependencies.

## Install Docker 
Install from main website: https://www.docker.com/

## Run command:
```
docker-compose up
```

## Option 2: Manually set up environment

## Download

- #### emscripten.h: 
    This is part of Emscripten a toolchain for compiling to WebAssembly which is what we used. Used for C++.
    
    To download open the terminal and paste this:
```
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```


###
## JSON change
Next step is adding into the includePath in c_cpp_properties.json.

```
"includePath": [
                "${workspaceFolder}/**",
                "/FilePath/emsdk",
                "/FilePath/build/"
            ],
```

###
# Building the Program
## Setting up the environment
To set up the environment run this code in your terminal

```
source /FilePath/emsdk/emsdk_env.sh

```

To test if the environment is working test it with this ```emcc -v```
if it shows the version info, it's working.

Afterwards change the directory to the project files with this line. 
```
cd "FilePath/Virtual CPU Project/virtualcpu_site/"

```

## Activate the Virtual Environment
Before running the program you need to activate a virtual environment using the following code
```
source venv/bin/activate
```

After this, your terminal prompt should change to something like:
```
(venv) User virtualcpu_site %
```
## Running the Server
You need to install Django within the virtual environment.

**Django**: A python web framework typically used to build web apps. 
    To download the library paste this into the terminal
    ```   
    pip install Django
    ```
Then call on the python file ```manage.py``` as so:
```
python manage.py runserver
``` 
Which should run the webserver locally.


# Website Features
Here is an overall view of the website.


![Website Layout](/Pics/Layout.jpg)
## Input and Output
To fully view the functionality of the program, one way to do so is by inspecting the page where you can see the assembly being processed at once or even step by step. 

![Website Layout](/Pics/instructionEx.jpg)

The assembler currently does not support li and la currently. So to load use addi and for la use lui & ori.

Several bugs being worked on currently if not already done are:
- **Leaving Empty Lines**: Make sure when writing assembly code that there are no empty line spaces. 
- **Data Hazards**: There are still some bugs within the CPU, mostly associated with forwarding, i.e. data hazards.
- **SYSCALL (not a bug)**: The program exits after inputting addi $v0, $v0, 10\nsyscall. Program will crash if this is not included (the program will never stop). 



## Pipelining
When inspecting the web page and going step by step for your code there is also detailed pipeline that explains what's going on. For example this case:

![Pipeline Layout](/Pics/Pipeline_preview.jpg)

**What's Basically Happening:** 
You're stepping through it one instruction at a time and watching how each stage of the pipeline updates (IF, ID, EX, MEM, WB).

When you step through:

- Instruction Fetch (IF): fetches instruction from memory

- Instruction Decode (ID): decodes instruction

- Execute (EX): does the ALU work

- Memory (MEM): memory load/store if needed

- Writeback (WB): writes result back to a register.

- At first, the pipeline is "empty" so you see many NOPs (no operation) filling stages.


## Example Programs

### Hello World: Print's Hello World
```
addi $v0, $v0, 4
lui $a0, 31
syscall
addi $v0, $v0, 10
syscall
```

### Control Hazard Demo: prints "registers are equal" if $t0 & $t1 have the same value, else print's that they are not equal.
```
addi $t0, $t0, 4
addi $t1, $t1, 4
beq $t0, $t1, 6
addi $v0, $v0, 4
lui $a0, 40
ori $a0, $a0, 40
syscall
addi $v0, $v0, 10
syscall
addi $v0, $v0, 4
lui $a0, 50
ori $a0, $a0, 50
syscall
addi $v0, $v0, 10
syscall
```

### Stack Test: Stores 5 on the top of stack
```
addi $t0, $t0, 5
addi $t1, $t1, 1
sub $sp, $sp, $t1
sw $t0, 0($sp)
addi $v0, $v0, 10
syscall
```

### Store Word Demo: Stores 10 in memory (address 10)
```
addi $t0, $t0, 10
addi $t1, $t1, 10
sw $t0, 0($t1)
addi $v0, $v0, 10
syscall
```