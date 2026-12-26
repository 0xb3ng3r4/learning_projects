---
Category:
  - Reverse Engineering
Difficulty: Very Easy
Platform: ELF Binary
tags:
  - ctf
  - reverse_engineering
---

>[!Challenge Scenario]
>On our regular checkups of our secret flag storage server we found out that we were hit by ransomware! The original flag data is nowhere to be found, but luckily we not only have the encrypted file but also the encryption program itself.

# Setup
Unzipped the archive and was left with two files:
`encrypt` and `flag.enc`
```bash
file encrypt

encrypt: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=0bddc0a794eca6f6e2e9dac0b6190b62f07c4c75, for GNU/Linux 3.2.0, not stripped
```
# Information Gathering
```bash
xxd flag.enc

00000000: 5a35 b162 00f5 3e12 c0bd 8d16 f0fd 7599  Z5.b..>.......u.
00000010: faef 399a 4b96 21a1 4316 2371 65fb 274b  ..9.K.!.C.#qe.'K
```
`00000010` is 16 in Hex offset, meaning at what byte are we, in this case second row 16.
Data: `5a35 b162 00f5` each pair of hex digits are one byte, and the ones on the right are decoding the binary to ASCII, which isnt working well because some bytes go outside of the ascii table.
More information regarding the encoded flag:
```bash
stat flag.enc                    
  
  File: flag.enc
  Size: 32              Blocks: 8          IO Block: 4096   regular file
Device: 8,1     Inode: 3158964     Links: 1
Access: (0644/-rw-r--r--)  Uid: ( 1000/0xb3ng3r4)   Gid: ( 1000/0xb3ng3r4)
Access: 2026-07-26 19:26:39.784364183 +0300
Modify: 2022-07-19 14:14:48.000000000 +0300
Change: 2026-07-26 19:19:01.754429632 +0300
 Birth: 2026-07-26 19:19:01.751447025 +0300
```

# Exploitation
Now that we have the binary that encrypted the flag, we will try to, using static analysis with ghidra, try to understand really what is the binary doing, how is it doing, and we could maybe decrypt the flag.
Here is the output of the code browser:
```c
undefined8 main(void)

{
  int iVar1;
  time_t tVar2;
  long in_FS_OFFSET;
  uint local_40;
  uint local_3c;
  long local_38;
  FILE *local_30;
  size_t local_28;
  void *local_20;
  FILE *local_18;
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  local_30 = fopen("flag","rb");
  fseek(local_30,0,2);
  local_28 = ftell(local_30);
  fseek(local_30,0,0);
  local_20 = malloc(local_28);
  fread(local_20,local_28,1,local_30);
  fclose(local_30);
  tVar2 = time((time_t *)0x0);
  local_40 = (uint)tVar2;
  srand(local_40);
  for (local_38 = 0; local_38 < (long)local_28; local_38 = local_38 + 1) {
    iVar1 = rand();
    *(byte *)((long)local_20 + local_38) = *(byte *)((long)local_20 + local_38) ^ (byte)iVar1;
    local_3c = rand();
    local_3c = local_3c & 7;
    *(byte *)((long)local_20 + local_38) =
         *(byte *)((long)local_20 + local_38) << (sbyte)local_3c |
         *(byte *)((long)local_20 + local_38) >> 8 - (sbyte)local_3c;
  }
  local_18 = fopen("flag.enc","wb");
  fwrite(&local_40,1,4,local_18);
  fwrite(local_20,1,local_28,local_18);
  fclose(local_18);
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}
```

Created a C program, that decodes the flag using the transformation and shifting found when reverse engineering in ghidra the original encoding script.
```C
// Program created to decrypt a reverse engineered encryption chanllenge
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int r = 0;
uint32_t seed = 0;
unsigned int shift = 0;
FILE *file;



int main(void) {
    uint8_t buffer[29];

    file = fopen("flag.enc", "rb");
    fread(&seed, 4, 1, file);
    srand(seed);
    fread(buffer, 1, 28, file);
    fclose(file);

    for (int i = 0; i < 28; i++) {
        r = rand();
        shift = rand() & 7;
        if (shift != 0){
        buffer[i] = (buffer[i] >> shift) | (buffer[i] << (8 - shift));
        }
        buffer[i] = buffer[i] ^ r;
    }
    buffer[28] = '\0';
    printf("%s\n", buffer);
    return 0;
}
```

# Flag

>[!success] Flag
> `HTB{vRy_s1MplE_F1LE3nCryp0r}`