IPv4 Subnet & CIDR Calculator CLI (C++)

A lightweight C++ command-line tool that breaks any IPv4 CIDR address (like 192.168.1.130/26) into its exact subnet mask, network ID, broadcast address, usable host range, and host counts using pure 32-bit bitwise math and plain C arrays.

Highlights

Packs 4 IPv4 octets (int[4]) into a single uint32_t using bit-shifting and computes masks cleanly with &, |, and ~

Prints the subnet mask in dotted-decimal and 32-bit binary for instant exam/lab verification

Safely handles edge cases: /0 (avoids undefined 32-bit shift), /31 (RFC 3021 point-to-point links), and /32 (single host route)

Flags Private (RFC 1918) vs. Public / Special address ranges

Compile & Run

g++ -std=c++17 main.cpp -o subnet_calc
./subnet_calc


Example Input

192.168.1.130/26


Example Output

--- Subnet Report (192.168.1.130/26) ---
IP Address   : 192.168.1.130
Subnet Mask  : 255.255.255.192 (/26)
Mask (Binary): 11111111.11111111.11111111.11000000
Network ID   : 192.168.1.128
Broadcast IP : 192.168.1.191
Usable Range : 192.168.1.129 - 192.168.1.190
Total IPs    : 64
Usable Hosts : 62
Scope        : Private (RFC 1918 LAN)
