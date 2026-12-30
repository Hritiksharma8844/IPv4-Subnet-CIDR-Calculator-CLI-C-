# IPv4-Subnet-CIDR-Calculator-CLI-C-
#include <cstdint>
#include <cstdio>
#include <iostream>

using namespace std;

void unpackIp(uint32_t addr, int octets[4]) {
    octets[0] = (addr >> 24) & 0xFF;
    octets[1] = (addr >> 16) & 0xFF;
    octets[2] = (addr >> 8) & 0xFF;
    octets[3] = addr & 0xFF;
}

void printIp(uint32_t addr) {
    int octets[4];
    unpackIp(addr, octets);
    cout << octets[0] << '.' << octets[1] << '.' << octets[2] << '.' << octets[3];
}

void printBinary(uint32_t addr) {
    for (int bit = 31; bit >= 0; --bit) {
        cout << ((addr >> bit) & 1U);
        if (bit % 8 == 0 && bit != 0) cout << '.';
    }
}

bool isPrivateIp(const int o[4]) {
    if (o[0] == 10) return true;
    if (o[0] == 172 && o[1] >= 16 && o[1] <= 31) return true;
    if (o[0] == 192 && o[1] == 168) return true;
    return false;
}

int main() {
    char input[32];
    cout << "Enter IPv4 CIDR (e.g. 192.168.1.130/26): ";
    cin >> input;

    int o[4] = {0};
    int prefix = -1;
    if (sscanf(input, "%d.%d.%d.%d/%d", &o[0], &o[1], &o[2], &o[3], &prefix) != 5) {
        cout << "Invalid format. Use A.B.C.D/prefix (e.g. 192.168.1.10/24).\n";
        return 1;
    }

    for (int i = 0; i < 4; ++i) {
        if (o[i] < 0 || o[i] > 255) {
            cout << "Invalid octet: " << o[i] << " (must be 0-255).\n";
            return 1;
        }
    }
    if (prefix < 0 || prefix > 32) {
        cout << "Invalid prefix: /" << prefix << " (must be 0-32).\n";
        return 1;
    }

    // Pack 4 octets into one 32-bit unsigned integer
    uint32_t ip = (static_cast<uint32_t>(o[0]) << 24) |
                  (static_cast<uint32_t>(o[1]) << 16) |
                  (static_cast<uint32_t>(o[2]) << 8) |
                  static_cast<uint32_t>(o[3]);

    // Build subnet mask safely (avoid shifting by 32 on /0)
    uint32_t mask = (prefix == 0) ? 0U : (~0U << (32 - prefix));
    uint32_t network = ip & mask;
    uint32_t broadcast = network | ~mask;

    uint64_t totalAddresses = (prefix == 0) ? (1ULL << 32) : (1ULL << (32 - prefix));
    uint64_t usableHosts = (prefix <= 30) ? (totalAddresses - 2) : (prefix == 31 ? 2 : 1);

    cout << "\n--- Subnet Report (" << input << ") ---\n";
    cout << "IP Address   : "; printIp(ip); cout << '\n';
    cout << "Subnet Mask  : "; printIp(mask); cout << " (/" << prefix << ")\n";
    cout << "Mask (Binary): "; printBinary(mask); cout << '\n';
    cout << "Network ID   : "; printIp(network); cout << '\n';
    cout << "Broadcast IP : "; printIp(broadcast); cout << '\n';

    if (prefix == 32) {
        cout << "Usable Range : "; printIp(network); cout << " (single host route)\n";
    } else if (prefix == 31) {
        cout << "Usable Range : "; printIp(network); cout << " - "; printIp(broadcast);
        cout << " (point-to-point RFC 3021)\n";
    } else {
        cout << "Usable Range : "; printIp(network + 1); cout << " - "; printIp(broadcast - 1); cout << '\n';
    }

    cout << "Total IPs    : " << totalAddresses << '\n';
    cout << "Usable Hosts : " << usableHosts << '\n';
    cout << "Scope        : " << (isPrivateIp(o) ? "Private (RFC 1918 LAN)" : "Public / Special") << '\n';

    return 0;
}
