---
"Type:": Pwn_lecture
tags:
  - assembly
  - computer_architecture
  - pwncollege
Links:
  - "[[Introduction to Computer Architecture]]"
  - "[[Introduction to Assembly]]"
---
___
We can recall that all roads lead to the CPU and that the CPU only reads binary which is of base 2, digits `0, 1`.

A binary digit is called a Bit.
Computers speak binary because logic gates are how CPUs work, and they take `0 , 1`.

Binary code that needs to be executed by the computers is very hard to read as humans, so it gets converted from Assembly to binary, or we also use hexadecimal (base 16).

Binary can also represent text, the text encoding we mostly use is UTF-8 and it specified how to encode using 7 bits. Here is an example of the ascii table:
![[Assembly Data-1786107624191.webp]]

Also numbers have their own values in the chart, the computer automatically does the interpretation between binary and the ASCII characters to print to STDOUT. The difference with ASCII and UTF-8 is UTF-8 uses now 8 bits and contains things like emojis, different languages, etc.

8 bits is a Byte, and this came mainly from ASCII.
# Grouping Bytes into Words
Bytes are 8 bits, but most modern architectures are mostly 64 bit, meaning it deals with 64 bits at a time, here are the types of width in bits:
* Nibble - 4 bits
* Byte - 8 bits
* word - 16 bits / 2 bytes
* Double word (dword) - 32 bits / 4 bytes
* Quad word (qword) - 64 bits
So technically a 64 bit processor's "word" size is 64 bits.
# Expressing Numbers
Since 64 bit processors can read 64 bits at a time, we have an extraordinary large number we can fit in 64 bits:
`0xffffffffffffffff` which is `18446744073709551615` the highest number possible.

Fun fact what happens if you add 1 to `0xffffffffffffffff`, this would overflow, and it would overwrite to `0x1000000000000000` essentially deleting all of the data that was before it . If you subtract 1 from 0: `0 - 1` it will underflow.

# Expressing Negative Numbers
There are two ways depending on the data type that the computer can know whether a data type if a number is positive or negative, In the case of signed integers, the total highest number per byte is 256 / 2, because it includes the negative range and the positive range.
Meaning the max numbers on each side are `128, -128` so what it does essentially, is if the first bit of the 8 bits, is switched on for example, negative one would be `0b10000001`.
Now in the case of an unsigned integer all 8 bits are used directly for magnitude, meaning we utilize the entire `256` range, only that it can only go positive. So much so, if we take unsigned 0 = `0b00000000` and subtract 1, it would underflow and return `0b11111111`, highest possible number.
# Anatomy of a "Word"
![[Assembly Data-1786114157904.webp]]
What it means to be the most significant is if we changed the value of the left most bits, the more significance it would make to the whole value of the Word.

