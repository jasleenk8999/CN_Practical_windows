#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

int main()
{

    string filename;

    cout << "Enter PCAP file name: ";
    cin >> filename;

    cout << "\n========== PACKET ANALYSIS ==========\n";

    // 1. Ethernet packets
    cout << "\n===== ETHERNET PACKETS =====\n";

    string ethernet =
        "tshark -r \"" + filename +
        "\" -Y eth "
        "-T fields -e frame.number -e eth.src -e eth.dst";

    system(ethernet.c_str());

    // 2. IP packets
    cout << "\n===== IP PACKETS =====\n";

    string ip =
        "tshark -r \"" + filename +
        "\" -Y ip "
        "-T fields -e frame.number -e ip.src -e ip.dst "
        "-e ip.ttl -e ip.proto";

    system(ip.c_str());

    // 3. TCP packets
    cout << "\n===== TCP PACKETS =====\n";

    string tcp =
        "tshark -r \"" + filename +
        "\" -Y tcp "
        "-T fields -e frame.number -e ip.src -e ip.dst "
        "-e tcp.srcport -e tcp.dstport -e tcp.flags";

    system(tcp.c_str());

    // 4. UDP packets
    cout << "\n===== UDP PACKETS =====\n";

    string udp =
        "tshark -r \"" + filename +
        "\" -Y udp "
        "-T fields -e frame.number -e ip.src -e ip.dst "
        "-e udp.srcport -e udp.dstport -e udp.length";

    system(udp.c_str());

    // 5. Packet counts
    cout << "\n===== PACKET COUNTS =====\n";

    string count =
        "tshark -r \"" + filename +
        "\" -q -z io,phs";

    system(count.c_str());

    cout << "\n========== ANALYSIS COMPLETED ==========\n";

    return 0;
}