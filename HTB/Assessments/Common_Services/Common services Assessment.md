___
Type: Skill Assessment
Tags: #assessment #htb 
Links: [[Initial Nmap]], [[Engagement simulation]], [[Footprinting RDP]], [[Footprinting FTP]], [[Footprinting IMAP & POP3]], [[Footprinting MSSQL]], [[Footprinting SMB]], [[Attacking SMB]], 
___
`Inlanefreight` hired us to conduct a pentest against 3 different hosts.
3 Different flags have been placed one in each host `HTB{}`.
TARGET: 
``` 
inlanefreight.htb
```
`T1:` 
```
10.129.53.219
```
NMAP SCAN IMPORTANT DETAILS:
```
21/tcp   open  ftp                                                                                                                  
|_ssl-date: 2026-04-14T17:32:22+00:00; 0s from scanner time.                                                                        
| fingerprint-strings:                                                                                                              
|   GenericLines:                                                                                                                   
|     220 Core FTP Server Version 2.0, build 725, 64-bit Unregistered                                                               
|     Command unknown, not supported or not allowed...
|     Command unknown, not supported or not allowed...
|   Help:                        
|     220 Core FTP Server Version 2.0, build 725, 64-bit Unregistered                                                               
|     214-The following commands are implemented
|     USER PASS ACCT QUIT PORT RETR
|     STOR DELE RNFR PWD CWD CDUP
|     NOOP TYPE MODE STRU
|     LIST NLST HELP FEAT UTF8 PASV
|     MDTM REST PBSZ PROT OPTS CCC                                
|     XCRC SIZE MFMT CLNT ABORT
|     HELP command successful
|   NULL:                        
|_    220 Core FTP Server Version 2.0, build 725, 64-bit Unregistered                                                               
| ssl-cert: Subject: commonName=Test/organizationName=Testing/stateOrProvinceName=FL/countryName=US                                 
| Issuer: commonName=Test/organizationName=Testing/stateOrProvinceName=FL/countryName=US                                            
| Public Key type: rsa
| Public Key bits: 2048
| Signature Algorithm: shaWithRSAEncryption
25/tcp   open  smtp          hMailServer smtpd
| smtp-commands: WIN-EASY, SIZE 20480000, AUTH LOGIN PLAIN, HELP
|_ 211 DATA HELO EHLO MAIL NOOP QUIT RCPT RSET SAML TURN VRFY
80/tcp   open  http          Apache httpd 2.4.53 ((Win64) OpenSSL/1.1.1n PHP/7.4.29)                                                
| http-title: Welcome to XAMPP
|_Requested resource was http://10.129.53.219/dashboard/
|_http-server-header: Apache/2.4.53 (Win64) OpenSSL/1.1.1n PHP/7.4.29                                                               
|_http-favicon: Unknown favicon MD5: 56F7C04657931F2D0B79371B2D6E9820                                                               
| http-methods:                  
|_  Supported Methods: GET HEAD POST OPTIONS
443/tcp  open  https?
| ssl-cert: Subject: commonName=Test/organizationName=Testing/stateOrProvinceName=FL/countryName=US                                 
| Issuer: commonName=Test/organizationName=Testing/stateOrProvinceName=FL/countryName=US                                            
| Public Key type: rsa
| Public Key bits: 2048
| Signature Algorithm: shaWithRSAEncryption
| Not valid before: 2022-04-21T19:27:17
| Not valid after:  2032-04-18T19:27:17
| MD5:     27ed 2da8 8b25 57e3 d2fc c0c8 9f0b 55b0
| SHA-1:   5018 d8d5 ba6b 5a1c 8df6 5969 45d7 fe06 3d32 7fad
|_SHA-256: 9412 24b0 f661 ef53 da56 d22c bc3a 15d7 7477 5121 53aa 4360 8390 1f4c a663 e23e
587/tcp  open  smtp          hMailServer smtpd                                                                                      
| smtp-commands: WIN-EASY, SIZE 20480000, AUTH LOGIN PLAIN, HELP                                                                    
|_ 211 DATA HELO EHLO MAIL NOOP QUIT RCPT RSET SAML TURN VRFY
3306/tcp open  mysql         MariaDB 5.5.5-10.4.24
| mysql-info:                    
|   Protocol: 10                 
|   Version: 5.5.5-10.4.24-MariaDB                                
|   Thread ID: 11
|   Capabilities flags: 63486
|   Some Capabilities: InteractiveClient, Speaks41ProtocolOld, Support41Auth, SupportsTransactions, IgnoreSigpipes, Speaks41Protocol
New, ConnectWithDatabase, DontAllowDatabaseTableColumn, LongColumnFlag, FoundRows, IgnoreSpaceBeforeParenthesis, ODBCClient, Support
sLoadDataLocal, SupportsCompression, SupportsMultipleResults, SupportsAuthPlugins, SupportsMultipleStatments
|   Status: Autocommit
|   Salt: ~#,Q8bdQFN3R&dFnz<W#
|_  Auth Plugin Name: mysql_native_password
3389/tcp open  ms-wbt-server Microsoft Terminal Services
| ssl-cert: Subject: commonName=WIN-EASY
| Issuer: commonName=WIN-EASY
| Public Key type: rsa
| Public Key bits: 2048
| Signature Algorithm: sha256WithRSAEncryption
| Not valid before: 2026-04-13T17:28:38
| Not valid after:  2026-10-13T17:28:38
| MD5:     8acf 4493 92d8 1f73 2f76 ef2a f615 642f
rdp-ntlm-info: 
|   Target_Name: WIN-EASY
```
Clearly a windows server target.
postmaster@localhost, Apache/2.4.53 (Win64) OpenSSL/1.1.1n PHP/7.4.29
fiona@inlanefreight.htb 

Brute forced passwords ftp:
User: fiona Password: 987654321
After getting sql file read access I read logs:
`SELECT LOAD_FILE('C:/xampp/apache/logs/access.log');`
and catted the flag:
```
SELECT LOAD_FILE('C:/users/administrator/desktop/flag.txt');
+------------------------------------------------------+
| LOAD_FILE('C:/users/administrator/desktop/flag.txt') |
+------------------------------------------------------+
| HTB{t#3r3_4r3_tw0_w4y$_t0_93t_t#3_fl49}              |
+------------------------------------------------------+
```

Second target, 
```
10.129.84.147
```
manages and stores emails and files and serves as a backup of some of the company's processes. From internal conversations, we heard that this is used relatively rarely and, in most cases, has only been used for testing purposes so far.

```
sudo nmap -sV -sC -A -Pn --top-ports 5000 10.129.55.98                                                          
[sudo] password for bibi:                                                                                           
Starting Nmap 7.98 ( https://nmap.org ) at 2026-04-15 19:14 -0400                                                   
Stats: 0:00:02 elapsed; 0 hosts completed (1 up), 1 undergoing SYN Stealth Scan                                     
SYN Stealth Scan Timing: About 10.70% done; ETC: 19:14 (0:00:08 remaining)                                          
Nmap scan report for 10.129.55.98                                                                                   
Host is up (0.070s latency).                                                                                        
Not shown: 4995 closed tcp ports (reset)                                                                            
PORT     STATE SERVICE  VERSION                                                                                     
22/tcp   open  ssh      OpenSSH 8.2p1 Ubuntu 4ubuntu0.4 (Ubuntu Linux; protocol 2.0)                                
| ssh-hostkey:                                                                                                      
|   3072 71:08:b0:c4:f3:ca:97:57:64:97:70:f9:fe:c5:0c:7b (RSA)
|   256 45:c3:b5:14:63:99:3d:9e:b3:22:51:e5:97:76:e1:50 (ECDSA)
|_  256 2e:c2:41:66:46:ef:b6:81:95:d5:aa:35:23:94:55:38 (ED25519)
53/tcp   open  domain   ISC BIND 9.16.1 (Ubuntu Linux)
| dns-nsid: 
|_  bind.version: 9.16.1-Ubuntu
110/tcp  open  pop3     Dovecot pop3d
|_ssl-date: TLS randomness does not represent time
| ssl-cert: Subject: commonName=ubuntu
| Subject Alternative Name: DNS:ubuntu
| Not valid before: 2022-04-11T16:38:55
|_Not valid after:  2032-04-08T16:38:55
|_pop3-capabilities: SASL(PLAIN) USER PIPELINING STLS RESP-CODES TOP CAPA AUTH-RESP-CODE UIDL
995/tcp  open  ssl/pop3 Dovecot pop3d
|_ssl-date: TLS randomness does not represent time
|_pop3-capabilities: SASL(PLAIN) PIPELINING AUTH-RESP-CODE USER TOP CAPA UIDL RESP-CODES
| ssl-cert: Subject: commonName=ubuntu
| Subject Alternative Name: DNS:ubuntu
| Not valid before: 2022-04-11T16:38:55
|_Not valid after:  2032-04-08T16:38:55
2121/tcp open  ftp
| fingerprint-strings: 
|   GenericLines: 
|     220 ProFTPD Server (InlaneFTP) [10.129.55.98]
|     Invalid command: try being more creative
|_    Invalid command: try being more creative
1 service unrecognized despite returning data. If you know the service/version, please submit the following fingerpr
int at https://nmap.org/cgi-bin/submit.cgi?new-service :
SF-Port2121-TCP:V=7.98%I=7%D=4/15%Time=69E01BD9%P=x86_64-pc-linux-gnu%r(Ge
SF:nericLines,8B,"220\x20ProFTPD\x20Server\x20\(InlaneFTP\)\x20\[10\.129\.
SF:55\.98\]\r\n500\x20Invalid\x20command:\x20try\x20being\x20more\x20creat
SF:ive\r\n500\x20Invalid\x20command:\x20try\x20being\x20more\x20creative\r
SF:\n");
Device type: general purpose
Running: Linux 4.X|5.X
OS CPE: cpe:/o:linux:linux_kernel:4 cpe:/o:linux:linux_kernel:5
OS details: Linux 4.15 - 5.19
Network Distance: 2 hops
Service Info: OS: Linux; CPE: cpe:/o:linux:linux_kernel

TRACEROUTE (using port 23/tcp)
HOP RTT      ADDRESS
1   69.52 ms 10.10.14.1
2   70.01 ms 10.129.55.98

OS and Service detection performed. Please report any incorrect results at https://nmap.org/submit/ .
Nmap done: 1 IP address (1 host up) scanned in 87.66 seconds
```

DNS Unregulated zone transfers:

```
dig AXFR inlanefreight.htb @10.129.55.98

; <<>> DiG 9.20.20-1-Debian <<>> AXFR inlanefreight.htb @10.129.55.98
;; global options: +cmd
inlanefreight.htb.      604800  IN      SOA     inlanefreight.htb. root.inlanefreight.htb. 2 604800 86400 2419200 604800
inlanefreight.htb.      604800  IN      NS      ns.inlanefreight.htb.
app.inlanefreight.htb.  604800  IN      A       10.129.200.5
dc1.inlanefreight.htb.  604800  IN      A       10.129.100.10
dc2.inlanefreight.htb.  604800  IN      A       10.129.200.10
int-ftp.inlanefreight.htb. 604800 IN    A       127.0.0.1
int-nfs.inlanefreight.htb. 604800 IN    A       10.129.200.70
ns.inlanefreight.htb.   604800  IN      A       127.0.0.1
un.inlanefreight.htb.   604800  IN      A       10.129.200.142
ws1.inlanefreight.htb.  604800  IN      A       10.129.200.101
ws2.inlanefreight.htb.  604800  IN      A       10.129.200.102
wsus.inlanefreight.htb. 604800  IN      A       10.129.200.80
inlanefreight.htb.      604800  IN      SOA     inlanefreight.htb. root.inlanefreight.htb. 2 604800 86400 2419200 604800
;; Query time: 72 msec
;; SERVER: 10.129.55.98#53(10.129.55.98) (TCP)
;; WHEN: Wed Apr 15 19:20:29 EDT 2026
;; XFR size: 13 records (messages 1, bytes 372)
```
seems like ubuntu target.
keep an eye: `int-nfs.inlanefreight.htb. 604800 IN    A       10.129.200.70`
We will keep enumerating individually every subdomain found in the zone transfer.

PREVIOUS CREDENTIALS:
`fiona:987654321`
Plan:
Attack each service individually, enumerate as deep as possible.
1. SSH
2. DNS
3. POP3
4. POP3S
5. FTP
**ALWAYS NMAP SCAN WITH `-P-` BRUH**
SSH CHECKLIST:
default credentials/previous credentials
first with previous credentials/default short, medium, long brute force attempts
ssh audit

DNS CHECKLIST:
Enumerate every domain and subdomain for zone transfers and ANY records
Automated subdomain bruteforcing, short, medium, long lists.

POP3 CHECKLIST:
Previous credentials/default credentials
Query for MX mail records
Engage in a direct connection using telnet and interact with the service and attempt enumeration
login bruteforcing first with short, medium, and long lists.

POP3S CHECKLIST:
Previous credentials/default credentials
MX mail records
Attempt enumeration
Login bruteforcing

FTP CHECKLIST:
Anonymous logon, bad read write perms.
Utilize main commands and enumerate FTP server
Brute force, long short medium lists, default credentials, previous.
FTP BOUNCE ATTACK, FTP CVE-2022-22836

Logs: 
anonymous login allowed on port 30021
username simon found
inside FTP file:
```
234987123948729384293
+23358093845098
ThatsMyBigDog
Rock!ng#May
Puuuuuh7823328
8Ns8j1b!23hs4921smHzwn
237oHs71ohls18H127!!9skaP
238u1xjn1923nZGSb261Bs81
```
`simon:8Ns8j1b!23hs4921smHzwn`
Successfully logged into FTP and retrieved the flag.txt

Third target:
```
10.129.203.10
```
```
Not shown: 996 filtered tcp ports (no-response)                                            
PORT     STATE SERVICE       VERSION                                                       
135/tcp  open  msrpc         Microsoft Windows RPC                                         
445/tcp  open  microsoft-ds?                                                               
1433/tcp open  ms-sql-s      Microsoft SQL Server 2019 15.00.2000.00; RTM                  
|_ssl-date: 2026-04-26T10:19:35+00:00; -43s from scanner time.                             
| ms-sql-info:                                                                             
|   10.129.203.10:1433:                                                                    
|     Version:                                                                             
|       name: Microsoft SQL Server 2019 RTM                                                
|       number: 15.00.2000.00                                                              
|       Product: Microsoft SQL Server 2019                                                 
|       Service pack level: RTM                                                            
|       Post-SP patches applied: false                                                     
|_    TCP port: 1433                                                                       
| ms-sql-ntlm-info:                                                                        
|   10.129.203.10:1433:                                                                    
|     Target_Name: WIN-HARD                                                                
|     NetBIOS_Domain_Name: WIN-HARD                                                        
|     NetBIOS_Computer_Name: WIN-HARD                                                      
|     DNS_Domain_Name: WIN-HARD                                                            
|     DNS_Computer_Name: WIN-HARD                                                          
|_    Product_Version: 10.0.17763                                                          
| ssl-cert: Subject: commonName=SSL_Self_Signed_Fallback                                   
| Not valid before: 2026-04-26T09:41:18                                                    
|_Not valid after:  2056-04-26T09:41:18                                                    
3389/tcp open  ms-wbt-server Microsoft Terminal Services                                   
|_ssl-date: 2026-04-26T10:19:35+00:00; -43s from scanner time.
| rdp-ntlm-info: 
|   Target_Name: WIN-HARD
|   NetBIOS_Domain_Name: WIN-HARD
|   NetBIOS_Computer_Name: WIN-HARD
|   DNS_Domain_Name: WIN-HARD
|   DNS_Computer_Name: WIN-HARD
|   Product_Version: 10.0.17763
|_  System_Time: 2026-04-26T10:18:56+00:00
| ssl-cert: Subject: commonName=WIN-HARD
| Not valid before: 2026-04-25T09:41:08
|_Not valid after:  2026-10-25T09:41:08
Warning: OSScan results may be unreliable because we could not find at least 1 open and 1 c
losed port
```

135,445,1433, 3389
```
To do:
- Keep testing with the database.
- Create a local linked server.
- Simulate Impersonation.
```
SMB ALLOWS NULL SESSIONS.
ENUMERATED 3 USERS
Fiona, John, Simon.
`Fiona:48Ns72!bns74@S84NNNSl`
`John:John`
`Simon:SecurePassword!`
INLANEFREIGHT.LOCAL
Users inside RDP:
Administrator, Fiona, lab_adm, mssqlsvc, Public, technicalsupport.
~~ADM: HTB_@cad3my_lab_W1n19_r00t!@0~~
```
User   Administrator                         500
    User   Guest                                 501
    User   DefaultAccount                        503
    User   WDAGUtilityAccount                    504
    Group  None                                  513
    Alias  SQLServer2005SQLBrowserUser$WINSRV02  1004
    User   mssqlsvc                              1005
    User   Fiona                                 1009
    Alias  Database Readers                      1010
```
LOCAL.TEST.LINKED.SRV
Impersonated user John.
`HTB{46u$!n9_l!nk3d_$3rv3r$}`
