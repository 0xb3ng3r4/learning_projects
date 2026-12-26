---
"Type:": HTB_Section
tags:
  - assessment
  - htb
  - section
  - web
  - command-injection
Links:
  - "[[Web Command Injection vulnerability prevention]]"
  - "[[Detection of Vulnerable Command Injections]]"
  - "[[Basic command injection vulnerable web app]]"
  - "[[Bypassing command injection space filters]]"
  - "[[Bypassing Blacklisted Commands]]"
---
___

> [!NOTE] Scenario
>You are contracted to perform a penetration test for a company, and through your pentest, you stumble upon an interesting file manager web application. As file managers tend to execute system commands, you are interested in testing for command injection vulnerabilities.

```
154.57.164.73:44976
```

> [!Question] Question 1
> ### What is the content of '/flag.txt'?
> 

From reading the source code I found that the root is at: `/var/www/html/files` and it is somehow dynamically parsing the files and printing it out.
I found a function, the file move function that returned output directly from the terminal, regarding the new location of the files, I targeted this function until I managed to bypass the securities and Inject commands.

`</i> Sign Out</a>`
the word cat is banned lets insert it with env variables:
```
||${IFS}c'a't${IFS}${PATH:0:1}flag.txt
```
`HTB{c0mm4nd3r_1nj3c70r}`