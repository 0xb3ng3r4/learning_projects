---
"Type:": Pwn_lecture
tags:
  - assembly
  - pwncollege
  - computer_architecture
Links:
  - "[[Introduction to Computer Architecture]]"
---
___
When we talk about Any program, or any function performed on a computer we must remember the concept that all roads will eventually lead to the CPU, that is every program, will eventually be converted to binary, and processed by the CPU.

Since humans are not able to read binary, the readable version of the instructions given to the CPU, is called Assembly.
Assembly code is binary, they are equivalent.

# Assembly
It was developed in the early 50s, for the APE(X)C (All-purpose Electronic Computer).

Assembly tells the CPU directly what to do. 
In assembly we have `instructions` which are made up of `operation`, and `operands`.
That is it.

Assembly is the a simple programming language language.

# Operands
Computers handle data, there are three main types of data the CPU is concerned about, 
* Data the CPU is directly working with (in the registers)
* Data that is close and accessible (cache)
* Data stored and needs to be looked for (memory - RAM)

# Operations
What can we do with data?
* add data together
* subtract data
* multiply data
* divide data
* move some data
* compare some data
* test some properties of data

# Types of assembly:
Since assembly is a direct representation of the actual code digested by the CPU, every architecture has its own variant:
* **X86 assembly**
* arm assembly
* ppc assembly
* mips assembly
* and more...

# Instructions
Assembly instructions look like this:
`OPERATION`
`OPERATION OPERAND`
`OPERATION OPERAND OPERAND`
`OPERATION OPERAND OPERAND OPERAND`
Etc.

# Assembly Dialects
For x86 we have the following dialects:
* intel 8085 CPU
* intel 8086 CPU
* and more..
And AT&T created their own x86 assembly, but the most commonly used is **Intel x86 assembly**.

