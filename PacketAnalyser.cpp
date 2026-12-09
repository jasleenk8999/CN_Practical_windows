
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdio>
using namespace std;

// Read unsigned 8-bit number
int u8(unsigned char b[], int i)
{
    return b[i];
}

// Read 16-bit big-endian number
int u16(unsigned char b[], int i)
{
    return (u8(b, i) << 8) | u8(b, i + 1);
}

// Read 32-bit big-endian number
unsigned long long u32(unsigned char b[], int i)
{
    return ((unsigned long long)u16(b, i) << 16) |
           u16(b, i + 2);
}

// Read 32-bit little-endian number
unsigned int readLE(unsigned char b[], int i)
{
    return (unsigned int)b[i] |
           ((unsigned int)b[i + 1] << 8) |
           ((unsigned int)b[i + 2] << 16) |
           ((unsigned int)b[i + 3] << 24);
}

// Read 32-bit big-endian number
unsigned int readBE(unsigned char b[], int i)
{
    return ((unsigned int)b[i] << 24) |
           ((unsigned int)b[i + 1] << 16) |
           ((unsigned int)b[i + 2] << 8) |
           b[i + 3];
}

// Convert bytes into MAC address
string mac(unsigned char b[], int i)
{
    string s = "";
    char temp[4];

    for (int k = 0; k < 6; k++)
    {
        sprintf(temp, "%02x", u8(b, i + k));

        s += temp;

        if (k < 5)
            s += ":";
    }

    return s;
}

// Convert bytes into IP address
string ip(unsigned char b[], int i)
{
    return to_string(u8(b, i)) + "." +
           to_string(u8(b, i + 1)) + "." +
           to_string(u8(b, i + 2)) + "." +
           to_string(u8(b, i + 3));
}

// Analyze packet
void analyze(unsigned char b[], int p, int capLen)
{
    if (capLen < 14)
    {
        cout << "Invalid Ethernet packet.\n";
        return;
    }

    // Ethernet header
    int type = u16(b, p + 12);

    cout << "Ethernet : dst " << mac(b, p)
         << "  src " << mac(b, p + 6)
         << "  type 0x" << hex << setw(4)
         << setfill('0') << type
         << dec << setfill(' ') << "\n";

    if (type != 0x0800)
    {
        cout << "Not IPv4, skipped.\n";
        return;
    }

    // IPv4 header
    int ipStart = p + 14;

    if (capLen < 34)
    {
        cout << "Incomplete IPv4 header.\n";
        return;
    }

    int ihl = (u8(b, ipStart) & 0x0F) * 4;

    if (ihl < 20 || capLen < 14 + ihl)
    {
        cout << "Invalid IPv4 header.\n";
        return;
    }

    int proto = u8(b, ipStart + 9);

    cout << "IPv4     : version " << (u8(b, ipStart) >> 4)
         << "  header " << ihl << " bytes"
         << "  total length " << u16(b, ipStart + 2)
         << "  TTL " << u8(b, ipStart + 8)
         << "  protocol " << proto << "\n";

    cout << "           " << ip(b, ipStart + 12)
         << " -> " << ip(b, ipStart + 16) << "\n";

    // Transport header
    int t = ipStart + ihl;
    int remaining = capLen - 14 - ihl;

    if (proto == 6)
    {
        if (remaining < 20)
        {
            cout << "Incomplete TCP header.\n";
            return;
        }

        int flags = u8(b, t + 13);
        string f = "";

        if (flags & 0x20) f += "URG ";
        if (flags & 0x10) f += "ACK ";
        if (flags & 0x08) f += "PSH ";
        if (flags & 0x04) f += "RST ";
        if (flags & 0x02) f += "SYN ";
        if (flags & 0x01) f += "FIN ";

        cout << "TCP      : port " << u16(b, t)
             << " -> " << u16(b, t + 2)
             << "  seq " << u32(b, t + 4)
             << "  ack " << u32(b, t + 8) << "\n";

        cout << "           flags [" << f
             << "]  window " << u16(b, t + 14)
             << "  header " << ((u8(b, t + 12) >> 4) * 4)
             << " bytes\n";
    }
    else if (proto == 17)
    {
        if (remaining < 8)
        {
            cout << "Incomplete UDP header.\n";
            return;
        }

        cout << "UDP      : port " << u16(b, t)
             << " -> " << u16(b, t + 2)
             << "  length " << u16(b, t + 4)
             << "  checksum 0x" << hex << setw(4)
             << setfill('0') << u16(b, t + 6)
             << dec << setfill(' ') << "\n";
    }
    else
    {
        cout << "Not TCP/UDP, skipped.\n";
    }
}

int main()
{
    string fileName;

    cout << "Enter pcap file name: ";
    getline(cin, fileName);

    ifstream file(fileName, ios::binary);

    if (!file)
    {
        cout << "Cannot open file.\n";
        return 1;
    }

    file.seekg(0, ios::end);
    int fileSize = (int)file.tellg();
    file.seekg(0, ios::beg);

    if (fileSize < 24)
    {
        cout << "Invalid PCAP file.\n";
        return 1;
    }

    unsigned char *b = new unsigned char[fileSize];

    file.read((char *)b, fileSize);
    file.close();

    // Check PCAP magic number
    bool littleEndian;

    if (b[0] == 0xd4 && b[1] == 0xc3 &&
        b[2] == 0xb2 && b[3] == 0xa1)
    {
        littleEndian = true;
    }
    else if (b[0] == 0xa1 && b[1] == 0xb2 &&
             b[2] == 0xc3 && b[3] == 0xd4)
    {
        littleEndian = false;
    }
    else
    {
        cout << "Not a supported PCAP file. Use classic PCAP, not PCAPNG.\n";
        delete[] b;
        return 1;
    }

    // Check Ethernet link type
    unsigned int linkType = littleEndian ?
        readLE(b, 20) : readBE(b, 20);

    if (linkType != 1)
    {
        cout << "Not Ethernet. Link type: " << linkType << "\n";
        delete[] b;
        return 1;
    }

    // Read packets
    int pos = 24;
    int count = 0;

    while (pos + 16 <= fileSize)
    {
        unsigned int capLen = littleEndian ?
            readLE(b, pos + 8) : readBE(b, pos + 8);

        int p = pos + 16;

        if (capLen > fileSize - p)
        {
            cout << "Incomplete packet data.\n";
            break;
        }

        count++;

        cout << "\n========== Packet " << count
             << " (" << capLen << " bytes) ==========\n";

        analyze(b, p, capLen);

        pos = p + capLen;
    }

    cout << "\nTotal packets: " << count << "\n";

    delete[] b;

    return 0;
}
