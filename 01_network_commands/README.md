# 01. Linux networking commands

Concept: Identify network interfaces, connectivity, paths, sockets, bandwidth and packets.

Logic: Use localhost or an authorized lab network. No Internet is necessary for loopback tests.

Ping uses ICMP. Traceroute uses increasing TTL. MTR = ping + traceroute. Iftop shows bandwidth. Netstat shows sockets/routes. SSH uses TCP 22. Nmap checks ports. Iptables/nftables manage firewall rules.

Notes: Installations and administrator access are not assumed. Use read-only firewall commands only; SSH requires a running SSH service and valid credentials. Scan only authorized hosts. Ctrl+C stops capture, q exits iftop.

## Compile and execute

```text
hostname
ip addr
ping -c 4 127.0.0.1
traceroute 127.0.0.1
tracepath 127.0.0.1
mtr -r -c 3 127.0.0.1
sudo iftop -i lo -n
netstat -tuln
ss -tuln
ssh localhost
nmap -sT -p 22,80,8080 127.0.0.1
sudo iptables -L -n
sudo nft list ruleset
arp -a
ip route
nslookup localhost
# Terminal 1:
sudo tcpdump -i lo -nn -c 4 icmp
# Terminal 2:
ping -c 2 127.0.0.1
```

## Practice example

```text
Ping: 2 requests + 2 replies; tcpdump captures four packets. Other outputs depend on PC.
```
