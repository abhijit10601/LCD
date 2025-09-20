// https://leetcode.com/problems/implement-router/description/?envType=daily-question&envId=2025-09-20

/*
3508. Implement Router
Attempted
Medium
Topics
premium lock icon
Companies
Hint
Design a data structure that can efficiently manage data packets in a network router. Each data packet consists of the following attributes:

source: A unique identifier for the machine that generated the packet.
destination: A unique identifier for the target machine.
timestamp: The time at which the packet arrived at the router.
Implement the Router class:

Router(int memoryLimit): Initializes the Router object with a fixed memory limit.

memoryLimit is the maximum number of packets the router can store at any given time.
If adding a new packet would exceed this limit, the oldest packet must be removed to free up space.
bool addPacket(int source, int destination, int timestamp): Adds a packet with the given attributes to the router.

A packet is considered a duplicate if another packet with the same source, destination, and timestamp already exists in the router.
Return true if the packet is successfully added (i.e., it is not a duplicate); otherwise return false.
int[] forwardPacket(): Forwards the next packet in FIFO (First In First Out) order.

Remove the packet from storage.
Return the packet as an array [source, destination, timestamp].
If there are no packets to forward, return an empty array.
int getCount(int destination, int startTime, int endTime):

Returns the number of packets currently stored in the router (i.e., not yet forwarded) that have the specified destination and have timestamps in the inclusive range [startTime, endTime].
Note that queries for addPacket will be made in increasing order of timestamp.

 

Example 1:

Input:
["Router", "addPacket", "addPacket", "addPacket", "addPacket", "addPacket", "forwardPacket", "addPacket", "getCount"]
[[3], [1, 4, 90], [2, 5, 90], [1, 4, 90], [3, 5, 95], [4, 5, 105], [], [5, 2, 110], [5, 100, 110]]

Output:
[null, true, true, false, true, true, [2, 5, 90], true, 1]

Explanation

Router router = new Router(3); // Initialize Router with memoryLimit of 3.
router.addPacket(1, 4, 90); // Packet is added. Return True.
router.addPacket(2, 5, 90); // Packet is added. Return True.
router.addPacket(1, 4, 90); // This is a duplicate packet. Return False.
router.addPacket(3, 5, 95); // Packet is added. Return True
router.addPacket(4, 5, 105); // Packet is added, [1, 4, 90] is removed as number of packets exceeds memoryLimit. Return True.
router.forwardPacket(); // Return [2, 5, 90] and remove it from router.
router.addPacket(5, 2, 110); // Packet is added. Return True.
router.getCount(5, 100, 110); // The only packet with destination 5 and timestamp in the inclusive range [100, 110] is [4, 5, 105]. Return 1.
Example 2:

Input:
["Router", "addPacket", "forwardPacket", "forwardPacket"]
[[2], [7, 4, 90], [], []]

Output:
[null, true, [7, 4, 90], []]

Explanation

Router router = new Router(2); // Initialize Router with memoryLimit of 2.
router.addPacket(7, 4, 90); // Return True.
router.forwardPacket(); // Return [7, 4, 90].
router.forwardPacket(); // There are no packets left, return [].
*/





// TLE
class Router {
public:
    private:
    int memoryLimit; // Maximum number of packets the router can store
    queue<vector<int>> packetQueue; // FIFO queue to manage packets
    unordered_set<string> packetSet; // Set to track unique packets
    string generateKey(int source, int destination, int timestamp) {
        // Generate a unique key for the packet using source, destination, and timestamp
        return to_string(source) + "-" + to_string(destination) + "-" + to_string(timestamp);
    }
public:
    Router(int memoryLimit) {
        this->memoryLimit = memoryLimit;
    }
    bool addPacket(int source, int destination, int timestamp) {
        string key = generateKey(source, destination, timestamp);
        // Check for duplicates
        if (packetSet.find(key) != packetSet.end()) {
            return false;
        }
        // Remove the oldest packet if memory limit is exceeded
        if (packetQueue.size() >= memoryLimit) {
            vector<int> oldestPacket = packetQueue.front();
            packetQueue.pop();
            packetSet.erase(generateKey(oldestPacket[0], oldestPacket[1], oldestPacket[2]));
        }
        // Add the new packet
        packetQueue.push({source, destination, timestamp});
        packetSet.insert(key);
        return true;
    }
    vector<int> forwardPacket() {
        if (packetQueue.empty()) {
            return {}; // Return empty vector if no packets are left
        }
        // Forward the next packet in FIFO order
        vector<int> nextPacket = packetQueue.front();
        packetQueue.pop();
        packetSet.erase(generateKey(nextPacket[0], nextPacket[1], nextPacket[2]));
        return nextPacket; // Return [source, destination, timestamp]
    }
    int getCount(int destination, int startTime, int endTime) {
        int count = 0;
        queue<vector<int>> tempQueue = packetQueue; // Temporary queue to iterate without modifying the original
        // Iterate through the packets and count the ones matching the criteria
        while (!tempQueue.empty()) {
            vector<int> packet = tempQueue.front();
            tempQueue.pop();
            if (packet[1] == destination && packet[2] >= startTime && packet[2] <= endTime) {
                count++;
            }
        }
        return count;
    }
};

/**
 * Your Router object will be instantiated and called as such:
 * Router* obj = new Router(memoryLimit);
 * bool param_1 = obj->addPacket(source,destination,timestamp);
 * vector<int> param_2 = obj->forwardPacket();
 * int param_3 = obj->getCount(destination,startTime,endTime);
 */




// OPTIMIZED SOLUTION
struct packet{
    int source, destination, timestamp;
    packet(int source,int destination,int timestamp){
        this->source=source;
        this->destination=destination;
        this->timestamp=timestamp;
    }
    string getUniqueId(){
        return to_string(source)+"_"+to_string(destination)+"_"+to_string(timestamp);
    }
};
class Router {
    unordered_set<string>packetEntried;
    queue<packet>q;
    unordered_map<int,deque<int>>umap;
    int memoryLimit;
public:
    Router(int memoryLimit) {
        this->memoryLimit=memoryLimit;
    }
    
    bool addPacket(int source, int destination, int timestamp) {
        packet new_pkt(source,destination,timestamp);
        string id=new_pkt.getUniqueId();
        if(packetEntried.count(id)){
            return false;
        }
        packetEntried.insert(id);
        umap[destination].push_back(timestamp);
        q.push(new_pkt);
        if(q.size()>memoryLimit){
            packet pckt=q.front();
            int destination=pckt.destination;
            packetEntried.erase(pckt.getUniqueId());
            q.pop();
            umap[destination].pop_front();
        }
        return true;
    }
    
    vector<int> forwardPacket() {
        if(q.size()==0){
            return {};
        }
        packet pckt=q.front();
        q.pop();

        packetEntried.erase(pckt.getUniqueId());
        umap[pckt.destination].pop_front();
        return {pckt.source,pckt.destination,pckt.timestamp};
    }
    
    int getCount(int destination, int startTime, int endTime) {
        int startInd=lower_bound(umap[destination].begin(),umap[destination].end(),startTime)-umap[destination].begin();
        int lastInd=upper_bound(umap[destination].begin(),umap[destination].end(),endTime)-umap[destination].begin();
        return lastInd-startInd;
    }
};

/**
 * Your Router object will be instantiated and called as such:
 * Router* obj = new Router(memoryLimit);
 * bool param_1 = obj->addPacket(source,destination,timestamp);
 * vector<int> param_2 = obj->forwardPacket();
 * int param_3 = obj->getCount(destination,startTime,endTime);
 */
