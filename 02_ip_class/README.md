# 02. IP address class and type

Concept: Class depends on the first octet. Private ranges: 10/8, 172.16/12, 192.168/16.

Logic: Read four integers -> validate -> class boundaries 128,192,224,240 -> type. && means AND; || means OR.

IPv4 = 32 bits. 127/8 loopback. APIPA = 169.254/16. Modern networks use CIDR.

Notes: Historical class bit patterns include special addresses; public candidate is not a guarantee of global routability. Classroom parser expects Enter after address.

## Compile and execute

```text
gcc ipclass.c -o ipclass
./ipclass
```

## Practice example

```text
192.168.1.10
Class C
Private
```

Sample output: ipclass.c

```text
Enter IPv4: Class C
Private
```
