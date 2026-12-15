# 5. CTPT01 Host Inventory Manager v1.0:
- The user can add, list, remove, and search for hosts through an interactive menu.
- The program uses a structure named Host to store the hostname, IP address, operating system, gateway, and online/offline status.
- Hosts are stored in an array with a maximum capacity of 30 elements.
- The program uses references to update the number of hosts in the inventory.
- Host removal is performed by selecting the corresponding ID and shifting subsequent elements one position to the left.
- The code validates the entered ID before removing the host.
- Searching by hostname or IP address is performed using the Linear Search algorithm.
- The program uses a Boolean variable to determine whether a matching host was found.
- Data is stored temporarily in memory and is lost when the program terminates.