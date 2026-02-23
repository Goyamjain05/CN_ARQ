#include <iostream>
#include <sstream>
#include <cstdint>
using namespace std;

uint32_t ipToInt(string ip) {
    stringstream ss(ip);
    string part;
    uint32_t result = 0;

    for (int i = 0; i < 4; i++) {
        getline(ss, part, '.');
        result = (result << 8) | stoi(part);
    }
    return result;
}

string intToIp(uint32_t ip) {
    return to_string((ip >> 24) & 255) + "." +
           to_string((ip >> 16) & 255) + "." +
           to_string((ip >> 8) & 255) + "." +
           to_string(ip & 255);
}

int main() {
    cout << "===== CIDR Block Calculator =====\n\n";

    string input;
    cout << "Enter IP block (format x.y.z.t/n): ";
    cin >> input;

    int slashPos = input.find('/');
    string ipStr = input.substr(0, slashPos);
    int prefix = stoi(input.substr(slashPos + 1));

    uint32_t ip = ipToInt(ipStr);

    uint64_t mask = (prefix == 0) ? 0 :
        (0xFFFFFFFFULL << (32 - prefix)) & 0xFFFFFFFFULL;

    uint32_t network = ip & mask;
    uint32_t broadcast = network | (~mask & 0xFFFFFFFFULL);
    uint64_t total = 1ULL << (32 - prefix);

    cout << "\nResults:\n";
    cout << "---------------------------\n";
    cout << "Total addresses : " << total << endl;
    cout << "First address   : " << intToIp(network) << endl;
    cout << "Last address    : " << intToIp(broadcast) << endl;

    cout << "\nThanks for using the calculator!\n";
    return 0;
}