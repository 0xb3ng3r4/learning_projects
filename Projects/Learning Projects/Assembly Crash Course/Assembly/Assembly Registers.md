---
"Type:": Pwn_lecture
tags:
  - assembly
  - pwncollege
  - lecture
Links:
  - "[[Introduction to Assembly]]"
  - "[[Assembly crash course]]"
  - "[[Introduction to Computer Architecture]]"
  - "[[Assembly Data]]"
---
___
CPU's need memory to store the memory it is handling with, while processing.
The CPU has something called Registers, which is essentially the fastest access memory the CPU has to use, and it is placed directly inside the CPU.
![[Assembly Registers-1787064086313.webp]]
As we can visualize in this image.

# Registers
Registers are the fastest, temporary storage of data, typically used to be able to compute and process data. 
Since it is very expensive to make, and very small, CPUs have a limited amount of registers depending on the architecture:
* **X86-64 Architecture**:
	* `rax, rbx, rcx, rdx, rsi, rdi, rbp, rsp, r8, r9, r10, r11, r12, r13, r14, r15, rip, rflags`
* **ARM64**:
	* `X0, X1, X2, X3, X4, X5, X6, X7, X8, X9, X10, X11, X12, X13, X14, X15, X16, X17, X18, X19, X20, X21, X22, X23, X24, X25, X26, X27, X28, X29, X30, SP, XZR, PC`
* ARM32
	* `R0, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, R13, R14, R15, CPSR`
* RISK-V
	* `x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, x10, x11, x12, x13, x14, x15, x16, x17, x18, x19, x20, x21, x22, x23, x24, x25, x26, x27, x28, x29, x30, x31, pc`
* MIPS
	* `zero, at, v0, v1, a0, a1, a2, a3, t0, t1, t2, t3, t4, t5, t6, t7, s0, s1, s2, s3, s4, s5, s6, s7, t8, t9, k0, k1, gp, sp, fp, ra, pc`

The address of the next instruction, is in a register stored.

# Registers Size
Typically registers are sized as the word width of the architecture, for example 64 bit architecture's registers will be 64 bits long. There are however smaller and bigger registers like 512 bit registers for parallel processing and smaller ones.

# Accessing Registers
Registers can be accessed by their name directly, or by accessing parts of them, by using partial identifiers. 
![[Assembly Registers-1787065975730.webp]]
For example instead of calling a 64 bit register `rax` we can call the smaller 16 bit name it had, inside of it, meaning we are still modifying `rax` just that it places the bits to the bottom, and typically zeroes all of the other empty spaces, for performance purposes.
Here is the chart of the alternative names:
**X86-64** Partial register access:
* 32-bits: `eax, ebx, ecx, edx, esi, edi, ebp, esp, r8d, r9d, r10d, r11d, r12d, r13d, r14d, r15d`
* 16-bits: `ax, bx, cx, dx, si, di, bp, sp, r8w, r9w, r10w, r11w, r12w, r13w, r14w, r15w`
* 8-bit Low: `al, bl, cl, dl, sil, dil, bpl, spl, r8b, r9b, r10b, r11b, r12b, r13b, r14b, r15b`
* 8-bit high: `ah, bh, ch, dh`

# How to put data into a register
we load data into a register, with the function `mov` meaning "move".
Like in the example:
```assembly
mov rax, 0x539
mov rbx, 1337
```
When we specify the exact data to place into registers in this manner it is called Immediate Value assignment.
Like we said for efficiency purposes if we know that our value fits into a smaller chunk of the register, `32bit`, `16bit`or `8bit` we can use it for performance benefits, keeping in mind that when we write to any `32-bit` partial register it will automatically zero every single value that comes after our data.
Example:
```assembly
mov ax, 0x539
```
This will place the value `0x539` which is the number 1339 into the partial register `ax` which is the lower 32 bit part of `rax` and zero everything above it.

# Shunting data around
To move or `mov` data between registers, we use `mov` which COPIES the data into the specified register, from the specified register.
As long as they are the same size registers.
```assembly
mov rax, 0x539
mov rbx, rax
```
Same works with partial registers.

# Extending data
Lets say we have data on the partial 32-bit register `eax`:
```assembly
mov eax, -1
```
Keeping in mind in binary or hex for that matter `-1` and `4294967295`.
This means that inside the 64 bit register `rax` lies the 32 bit piece of data:
`0x00000000FFFFFFFF`. Meaning that just as `rax` it cannot be `-1` or the large number, because it doesn't carry the Most Significant Bit (MSB) with it. For any number to be negative it's MSB must be set to 1.
There is a function however, meant to treat a register, as a Signed value.
It is called `movsx` or `move with sign extension` which does a regular copying that mov does, but treats the number as a signed number, meaning if the MSB is a 1 it translates and the other way around.
Where `movsx` is for copying FROM 16 bit registers or lower
and `movsxd` for 32bit onwards.
This way:
```assembly
mov eax, -1
movsxd rax, eax
```

# Register Arithmetic (math)
![[Assembly Registers-1787070396520.webp]]
`exch`is also an important one to point out, it can exchange data between one register and another.

# Special Registers
`rip` register stores the memory address of the next instruction to be executed, and we can NOT directly read or write to `rip`.
We also have the `rsp` which contains the memory address (pointer) of a region of data to store temporary data, `Stack`.

# Special registers
there are registers used for the OS.
There are registers larger than 64, bits for floating point computation, and crunching large data quickly, like 512 bit registers.
