Practical: Dynamic Routing Deployment using OSPFv2

Aim: Configure OSPFv2 in Cisco Packet Tracer using five routers, multiple available paths, and verify that the routing protocol selects a route automatically.

1. Network Topology

Create this topology using five Cisco 2911 routers and two PCs:

          R2 ------ R4
         /            \
PC0 ---- R1            R5 ---- PC5
         \            /
          R3 --------
There are two paths from R1 to R5:

Path A (shorter): R1 -> R3 -> R5 (2 router-to-router hops)
Path B (longer): R1 -> R2 -> R4 -> R5 (3 router-to-router hops)
Connections & Cabling

PC0 (FastEthernet0) <-> R1 (G0/0)
R1 (G0/1) <-> R2 (G0/0)
R1 (G0/2) <-> R3 (G0/0)
R2 (G0/1) <-> R4 (G0/0)
R4 (G0/1) <-> R5 (G0/0)
R3 (G0/1) <-> R5 (G0/1)
R5 (G0/2) <-> PC5 (FastEthernet0)
Use straight-through cables for PC-to-router links and crossover cables (or automatic connection) for router-to-router links.

Note: Each router needs enough Gigabit Ethernet interfaces. A Cisco 2911 normally provides G0/0, G0/1, and G0/2.
2. IP Addressing

Device	Interface	IP Address	Subnet Mask	Default Gateway
PC0	FastEthernet0	192.168.1.10	255.255.255.0	192.168.1.1
R1	G0/0	192.168.1.1	255.255.255.0	—
R1	G0/1	10.0.12.1	255.255.255.252	—
R2	G0/0	10.0.12.2	255.255.255.252	—
R1	G0/2	10.0.13.1	255.255.255.252	—
R3	G0/0	10.0.13.2	255.255.255.252	—
R2	G0/1	10.0.24.1	255.255.255.252	—
R4	G0/0	10.0.24.2	255.255.255.252	—
R4	G0/1	10.0.45.1	255.255.255.252	—
R5	G0/0	10.0.45.2	255.255.255.252	—
R3	G0/1	10.0.35.1	255.255.255.252	—
R5	G0/1	10.0.35.2	255.255.255.252	—
R5	G0/2	192.168.5.1	255.255.255.0	—
PC5	FastEthernet0	192.168.5.10	255.255.255.0	192.168.5.1
3. Configure PCs

PC0: Desktop -> IP Configuration -> IP 192.168.1.10, Subnet Mask 255.255.255.0, Default Gateway 192.168.1.1
PC5: Desktop -> IP Configuration -> IP 192.168.5.10, Subnet Mask 255.255.255.0, Default Gateway 192.168.5.1
4. Configure Router Interfaces & OSPFv2

R1

enable
configure terminal
hostname R1
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.12.1 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/2
ip address 10.0.13.1 255.255.255.252
no shutdown
exit
router ospf 1
router-id 1.1.1.1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
network 10.0.13.0 0.0.0.3 area 0
end
write memory
R2

enable
configure terminal
hostname R2
interface gigabitEthernet 0/0
ip address 10.0.12.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.24.1 255.255.255.252
no shutdown
exit
router ospf 1
router-id 2.2.2.2
network 10.0.12.0 0.0.0.3 area 0
network 10.0.24.0 0.0.0.3 area 0
end
write memory
R3

enable
configure terminal
hostname R3
interface gigabitEthernet 0/0
ip address 10.0.13.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.35.1 255.255.255.252
no shutdown
exit
router ospf 1
router-id 3.3.3.3
network 10.0.13.0 0.0.0.3 area 0
network 10.0.35.0 0.0.0.3 area 0
end
write memory
R4

enable
configure terminal
hostname R4
interface gigabitEthernet 0/0
ip address 10.0.24.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.45.1 255.255.255.252
no shutdown
exit
router ospf 1
router-id 4.4.4.4
network 10.0.24.0 0.0.0.3 area 0
network 10.0.45.0 0.0.0.3 area 0
end
write memory
R5

enable
configure terminal
hostname R5
interface gigabitEthernet 0/0
ip address 10.0.45.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.35.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/2
ip address 192.168.5.1 255.255.255.0
no shutdown
exit
router ospf 1
router-id 5.5.5.5
network 10.0.45.0 0.0.0.3 area 0
network 10.0.35.0 0.0.0.3 area 0
network 192.168.5.0 0.0.0.255 area 0
end
write memory
5. Verify Routing

Wait for OSPF neighbors and route calculation. With the default equal Gigabit interface costs, Path A has a lower cumulative cost (2) than Path B (3), so R1 should select the route via R3.

Run on R1:

show ip interface brief
show ip ospf neighbor
show ip protocols
show ip route
On R1, look for an O route to 192.168.5.0/24 with next hop 10.0.13.2. OSPF uses cumulative interface cost, not simply the number of routers.

6. Test Connectivity

On PC0 -> Desktop -> Command Prompt, run:

ping 192.168.5.10
Successful replies confirm end-to-end connectivity. If the first ping times out, run it again after ARP and routing have converged.

7. Prove That the Protocol Detects an Alternate Path

First confirm the selected route on R1 using show ip route.
Shut down the R1-to-R3 link:
R1# configure terminal
R1(config)# interface gigabitEthernet 0/2
R1(config-if)# shutdown
R1(config-if)# end
Wait for the routing protocol to reconverge, then run on R1:
show ip route
The route should now use Path B: R1 -> R2 -> R4 -> R5, with next hop 10.0.12.2.
Test again from PC0 using:
ping 192.168.5.10
This demonstrates automatic route selection and failover.
Restore the link after the test:
R1# configure terminal
R1(config)# interface gigabitEthernet 0/2
R1(config-if)# no shutdown
R1(config-if)# end
8. Result

Single-Area OSPFv2 was configured on five routers. Multiple routes were available, OSPF selected the route with the lowest cumulative cost, and an alternate route was used after the preferred link was disabled.

Important: The expected route assumes all router-to-router links are active and Gigabit interfaces retain their default bandwidth/cost settings. If you change interface bandwidth or OSPF cost, the selected path may change.