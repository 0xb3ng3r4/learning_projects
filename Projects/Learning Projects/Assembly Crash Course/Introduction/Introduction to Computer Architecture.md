---
"Type:": Pwn_lecture
tags:
  - computer_architecture
  - assembly
Links:
---
___
To be able to understand assembly, which is the human readable version of binary computer code, we should understand basically how does the computer architecture actually work.

# Computer Architecture
Basic concept:
`All roads lead to the CPU`
![[Introduction to Computer Architecture-1786099343545.webp]]
It is the essential concept that it doesn't matter what process needs to happen, it will ultimately turn into CPU Binary instructions.

The only exception is when we talk about GPU which works with CUDA.

But what is inside the CPU? Logic Gates
![[Introduction to Computer Architecture-1786099465479.webp]]

4 main type of logic gates,:
`AND`, `OR`, `XOR`, `NOT`, from these we can combine them and we can start creating parts of a computer:
![[Introduction to Computer Architecture-1786099656764.webp]]

Logic gates can also be used to store and read memory.
If we combine all of these logic gates, then we can create a computer:
![[Introduction to Computer Architecture-1786099766802.webp]]

To be more specific, inside the CPU we have:
![[Introduction to Computer Architecture-1786099838216.webp]]
where CU (Control unit) ALU (arithmetic logic unit).

If we drill down a little more we can see the GPU has cache and cache:
![[Introduction to Computer Architecture-1786099937183.webp]]

Here we can see how modern CPUs have multiple cores with their own cache, and a shared cache.
