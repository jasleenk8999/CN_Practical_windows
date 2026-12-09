Experiment 15: Implement Subnetting and Test IP Addressing Schemes

1. Aim

To divide an IPv4 network into subnets, configure IP addresses in Cisco Packet Tracer, and verify connectivity using ping.

2. Requirements

Cisco Packet Tracer, 1 Router (2911), 2 Switches (2960), 4 PCs, and Copper Straight-Through cables.

3. Create the Topology

Place one 2911 router, two 2960 switches, and four PCs.
Connect PC0 and PC1 to Switch0; connect Switch0 to Router0 GigabitEthernet 0/0.
Connect Router0 GigabitEthernet 0/1 to Switch1; connect PC2 and PC3 to Switch1.
Use Copper Straight-Through cables for all connections.
4. Subnetting Calculation

Given network: 192.168.1.0/24. Borrow 1 host bit to create 2 equal subnets.

New prefix: /25
Subnet mask: 255.255.255.128
Each subnet has 126 usable host addresses.
Subnet	Network ID	Usable Host Range	Broadcast	Mask
1	192.168.1.0/25	192.168.1.1–126	192.168.1.127	255.255.255.128
2	192.168.1.128/25	192.168.1.129–254	192.168.1.255	255.255.255.128
5. Assign IP Addresses

Device	IP Address	Subnet Mask	Default Gateway
Router G0/0	192.168.1.1	255.255.255.128	—
PC0	192.168.1.2	255.255.255.128	192.168.1.1
PC1	192.168.1.3	255.255.255.128	192.168.1.1
Router G0/1	192.168.1.129	255.255.255.128	—
PC2	192.168.1.130	255.255.255.128	192.168.1.129
PC3	192.168.1.131	255.255.255.128	192.168.1.129
For each PC: open PC -> Desktop -> IP Configuration, then enter its IP address, subnet mask, and default gateway from the table.

6. Configure the Router

enable
configure terminal
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.128
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.1.129 255.255.255.128
no shutdown
exit
end
show ip interface brief
show ip route
show running-config
7. Test Connectivity

On a PC, open Desktop -> Command Prompt. Run these commands:

ping 192.168.1.3
ping 192.168.1.130
ping 192.168.1.131
The first ping checks communication within subnet 1. The other pings test communication through the router to subnet 2. Successful replies confirm connectivity. The first ping may time out while ARP resolves; run it again.

8. Result

The 192.168.1.0/24 network was divided into two /25 subnets. IP addresses and default gateways were configured, and connectivity was verified using ping.

Note: Ensure both router interfaces show up/up in show ip interface brief. If not, check the cable connections and no shutdown configuration.