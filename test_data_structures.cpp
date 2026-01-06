/*
================================================================================
                    PROPERTY-BASED TESTS FOR DATA STRUCTURES
================================================================================

Property 1: Data Structure Integrity
For any sequence of operations on the system's data structures (graphs, queues, 
hash maps, trees, arrays), the data structure invariants should be maintained 
and operations should behave according to their specifications.

Validates: Requirements 2.1, 2.2, 2.3, 2.4, 2.5, 2.6, 2.7, 2.8, 2.9, 2.10, 2.11, 2.12

Feature: mumbai-train-management, Property 1: Data Structure Integrity
================================================================================
*/

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <climits>
#include <ctime>
#include <cstdlib>
#include <cassert>
#include <random>
#include <chrono>
#include <functional>
#include <iomanip>

// Include the main system (assuming it's compiled as a library or included)
// For testing purposes, we'll include the core classes directly

using namespace std;

// Copy the core classes from main.cpp for testing
namespace MumbaiTrainSystem {

template<typename T>
class CircularQueue {
private:
    vector<T> buffer;
    int front;
    int rear;
    int size;
    int capacity;

public:
    explicit CircularQueue(int cap) : capacity(cap), front(0), rear(-1), size(0) {
        buffer.resize(capacity);
    }

    bool enqueue(const T& item) {
        if (isFull()) {
            front = (front + 1) % capacity;
            size--;
        }
        rear = (rear + 1) % capacity;
        buffer[rear] = item;
        size++;
        return true;
    }

    T dequeue() {
        if (isEmpty()) {
            throw runtime_error("Queue is empty");
        }
        T item = buffer[front];
        front = (front + 1) % capacity;
        size--;
        return item;
    }

    bool isEmpty() const { return size == 0; }
    bool isFull() const { return size == capacity; }
    int getSize() const { return size; }
    int getCapacity() const { return capacity; }

    double getAverage() const {
        if (isEmpty()) return 0.0;
        
        T sum = T();
        int currentIndex = front;
        for (int i = 0; i < size; i++) {
            sum += buffer[currentIndex];
            currentIndex = (currentIndex + 1) % capacity;
        }
        return static_cast<double>(sum) / size;
    }
};

class Passenger {
private:
    int passengerId;
    string origin;
    string destination;
    time_t entryTime;
    string passengerType;
    bool isBoarded;

public:
    Passenger(int id, const string& orig, const string& dest, const string& type = "regular") 
        : passengerId(id), origin(orig), destination(dest), passengerType(type), isBoarded(false) {
        entryTime = time(nullptr);
    }

    Passenger() : passengerId(0), origin(""), destination(""), passengerType("regular"), isBoarded(false) {
        entryTime = time(nullptr);
    }

    int getId() const { return passengerId; }
    string getOrigin() const { return origin; }
    string getDestination() const { return destination; }
    string getType() const { return passengerType; }
    time_t getEntryTime() const { return entryTime; }
    bool getIsBoarded() const { return isBoarded; }

    void setBoarded(bool boarded) { isBoarded = boarded; }
    void setId(int id) { passengerId = id; }
    void setOrigin(const string& orig) { origin = orig; }
    void setDestination(const string& dest) { destination = dest; }

    int getWaitingTime() const {
        return static_cast<int>(time(nullptr) - entryTime);
    }
};

class Train {
private:
    int trainId;
    string trainType;
    int totalCapacity;
    int currentLoad;
    vector<string> route;
    map<string, time_t> schedule;
    bool isActive;
    double averageSpeed;

public:
    Train(int id, const string& type, int capacity) 
        : trainId(id), trainType(type), totalCapacity(capacity), currentLoad(0), isActive(true) {
        if (type == "fast") {
            averageSpeed = 45.0;
        } else if (type == "AC") {
            averageSpeed = 40.0;
        } else {
            averageSpeed = 35.0;
        }
    }

    Train() : trainId(0), trainType("slow"), totalCapacity(1000), currentLoad(0), isActive(true), averageSpeed(35.0) {}

    int getId() const { return trainId; }
    string getType() const { return trainType; }
    int getCapacity() const { return totalCapacity; }
    int getCurrentLoad() const { return currentLoad; }
    int getAvailableCapacity() const { return totalCapacity - currentLoad; }
    bool getIsActive() const { return isActive; }
    double getAverageSpeed() const { return averageSpeed; }
    vector<string> getRoute() const { return route; }

    void setActive(bool active) { isActive = active; }
    void setRoute(const vector<string>& newRoute) { route = newRoute; }

    bool addPassengers(int count) {
        if (currentLoad + count <= totalCapacity) {
            currentLoad += count;
            return true;
        }
        return false;
    }

    bool removePassengers(int count) {
        if (currentLoad >= count) {
            currentLoad -= count;
            return true;
        }
        return false;
    }

    double getLoadPercentage() const {
        return (static_cast<double>(currentLoad) / totalCapacity) * 100.0;
    }

    bool isOvercrowded() const {
        return getLoadPercentage() > 90.0;
    }
};

class Station {
private:
    string stationName;
    int totalCapacity;
    int currentCrowd;
    queue<Passenger> passengerQueue;
    CircularQueue<int> crowdMonitor;
    vector<int> platformCapacity;
    map<string, int> destinationCount;
    bool isPeakHour;
    time_t lastUpdateTime;

public:
    Station(const string& name, int capacity, int numPlatforms = 4) 
        : stationName(name), totalCapacity(capacity), currentCrowd(0), 
          crowdMonitor(10), isPeakHour(false) {
        
        int capacityPerPlatform = capacity / numPlatforms;
        for (int i = 0; i < numPlatforms; i++) {
            platformCapacity.push_back(capacityPerPlatform);
        }
        lastUpdateTime = time(nullptr);
    }

    Station() : stationName("Unknown"), totalCapacity(5000), currentCrowd(0), 
                crowdMonitor(10), isPeakHour(false) {
        platformCapacity = {1250, 1250, 1250, 1250};
        lastUpdateTime = time(nullptr);
    }

    string getName() const { return stationName; }
    int getCapacity() const { return totalCapacity; }
    int getCurrentCrowd() const { return currentCrowd; }
    int getQueueSize() const { return passengerQueue.size(); }
    bool getIsPeakHour() const { return isPeakHour; }
    vector<int> getPlatformCapacities() const { return platformCapacity; }

    void setName(const string& name) { stationName = name; }
    void setPeakHour(bool peak) { isPeakHour = peak; }

    bool addPassenger(const Passenger& passenger) {
        if (currentCrowd >= totalCapacity) {
            return false;
        }
        
        passengerQueue.push(passenger);
        currentCrowd++;
        destinationCount[passenger.getDestination()]++;
        
        return true;
    }

    Passenger getNextPassenger() {
        if (passengerQueue.empty()) {
            throw runtime_error("No passengers in queue");
        }
        
        Passenger passenger = passengerQueue.front();
        passengerQueue.pop();
        currentCrowd--;
        
        return passenger;
    }

    bool isOvercrowded() const {
        return (static_cast<double>(currentCrowd) / totalCapacity) > 0.8;
    }

    double getCrowdPercentage() const {
        return (static_cast<double>(currentCrowd) / totalCapacity) * 100.0;
    }
};

} // namespace MumbaiTrainSystem

/*
================================================================================
                            PROPERTY-BASED TEST FRAMEWORK
================================================================================
*/

class PropertyTestFramework {
private:
    static int testCount;
    static int passCount;
    static int failCount;
    static mt19937 rng;

public:
    static void initialize() {
        rng.seed(chrono::steady_clock::now().time_since_epoch().count());
        testCount = 0;
        passCount = 0;
        failCount = 0;
    }

    static void runTest(const string& testName, std::function<bool()> testFunction, int iterations = 100) {
        cout << "\n=== Running Property Test: " << testName << " ===" << endl;
        cout << "Iterations: " << iterations << endl;
        
        bool allPassed = true;
        string firstFailure = "";
        
        for (int i = 0; i < iterations; i++) {
            try {
                if (!testFunction()) {
                    allPassed = false;
                    if (firstFailure.empty()) {
                        firstFailure = "Failed on iteration " + to_string(i + 1);
                    }
                    break;
                }
            } catch (const exception& e) {
                allPassed = false;
                if (firstFailure.empty()) {
                    firstFailure = "Exception on iteration " + to_string(i + 1) + ": " + e.what();
                }
                break;
            }
        }
        
        testCount++;
        if (allPassed) {
            passCount++;
            cout << "✓ PASSED: " << testName << endl;
        } else {
            failCount++;
            cout << "✗ FAILED: " << testName << endl;
            cout << "  Failure: " << firstFailure << endl;
        }
    }

    static void printSummary() {
        cout << "\n================================================================================\n";
        cout << "                            TEST SUMMARY\n";
        cout << "================================================================================\n";
        cout << "Total Tests: " << testCount << endl;
        cout << "Passed: " << passCount << endl;
        cout << "Failed: " << failCount << endl;
        cout << "Success Rate: " << fixed << setprecision(1) 
             << (testCount > 0 ? (static_cast<double>(passCount) / testCount * 100.0) : 0.0) << "%" << endl;
        cout << "================================================================================\n";
    }

    // Random generators for property testing
    static int randomInt(int min, int max) {
        uniform_int_distribution<int> dist(min, max);
        return dist(rng);
    }

    static string randomString(int length) {
        const string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
        string result;
        for (int i = 0; i < length; i++) {
            result += chars[randomInt(0, chars.length() - 1)];
        }
        return result;
    }

    static string randomStationName() {
        vector<string> stations = {"CST", "Dadar", "Bandra", "Andheri", "Borivali", "Virar", 
                                  "Thane", "Kalyan", "Dombivli", "Ambernath", "Karjat"};
        return stations[randomInt(0, stations.size() - 1)];
    }

    static string randomTrainType() {
        vector<string> types = {"slow", "fast", "AC"};
        return types[randomInt(0, types.size() - 1)];
    }
};

// Static member definitions
int PropertyTestFramework::testCount = 0;
int PropertyTestFramework::passCount = 0;
int PropertyTestFramework::failCount = 0;
mt19937 PropertyTestFramework::rng;

/*
================================================================================
                            PROPERTY TESTS
================================================================================
*/

using namespace MumbaiTrainSystem;

/**
 * Property Test 1: CircularQueue Integrity
 * Tests that circular queue maintains size invariants and FIFO behavior
 */
bool testCircularQueueIntegrity() {
    int capacity = PropertyTestFramework::randomInt(5, 20);
    CircularQueue<int> queue(capacity);
    
    // Property: Empty queue should have size 0
    if (queue.getSize() != 0 || !queue.isEmpty() || queue.isFull()) {
        return false;
    }
    
    // Property: Adding elements should increase size up to capacity
    vector<int> addedElements;
    int elementsToAdd = PropertyTestFramework::randomInt(1, capacity * 2);
    
    for (int i = 0; i < elementsToAdd; i++) {
        int value = PropertyTestFramework::randomInt(1, 1000);
        addedElements.push_back(value);
        queue.enqueue(value);
        
        // Size should never exceed capacity
        if (queue.getSize() > capacity) {
            return false;
        }
        
        // Queue should be full when size equals capacity
        if (queue.getSize() == capacity && !queue.isFull()) {
            return false;
        }
    }
    
    // Property: Dequeue should maintain FIFO order (for elements that fit)
    int expectedSize = min(elementsToAdd, capacity);
    if (queue.getSize() != expectedSize) {
        return false;
    }
    
    // For circular queue, we expect the last 'capacity' elements
    int startIndex = max(0, elementsToAdd - capacity);
    for (int i = 0; i < expectedSize; i++) {
        if (queue.isEmpty()) {
            return false;
        }
        
        int dequeued = queue.dequeue();
        int expected = addedElements[startIndex + i];
        
        if (dequeued != expected) {
            return false;
        }
    }
    
    // Property: Queue should be empty after dequeuing all elements
    return queue.isEmpty() && queue.getSize() == 0;
}

/**
 * Property Test 2: Passenger Data Integrity
 * Tests that passenger objects maintain data consistency
 */
bool testPassengerIntegrity() {
    int id = PropertyTestFramework::randomInt(1, 10000);
    string origin = PropertyTestFramework::randomStationName();
    string destination = PropertyTestFramework::randomStationName();
    string type = (PropertyTestFramework::randomInt(0, 1) == 0) ? "regular" : "senior";
    
    Passenger passenger(id, origin, destination, type);
    
    // Property: Passenger should maintain all assigned values
    if (passenger.getId() != id || 
        passenger.getOrigin() != origin || 
        passenger.getDestination() != destination || 
        passenger.getType() != type) {
        return false;
    }
    
    // Property: New passenger should not be boarded initially
    if (passenger.getIsBoarded()) {
        return false;
    }
    
    // Property: Entry time should be reasonable (within last few seconds)
    time_t now = time(nullptr);
    time_t entryTime = passenger.getEntryTime();
    if (entryTime > now || (now - entryTime) > 10) {
        return false;
    }
    
    // Property: Waiting time should be non-negative and reasonable
    int waitingTime = passenger.getWaitingTime();
    if (waitingTime < 0 || waitingTime > 10) {
        return false;
    }
    
    // Property: Setting boarded status should work correctly
    passenger.setBoarded(true);
    if (!passenger.getIsBoarded()) {
        return false;
    }
    
    return true;
}

/**
 * Property Test 3: Train Capacity Management
 * Tests that train capacity constraints are maintained
 */
bool testTrainCapacityIntegrity() {
    int id = PropertyTestFramework::randomInt(100, 999);
    string type = PropertyTestFramework::randomTrainType();
    int capacity = PropertyTestFramework::randomInt(500, 2000);
    
    Train train(id, type, capacity);
    
    // Property: New train should have correct initial state
    if (train.getId() != id || 
        train.getType() != type || 
        train.getCapacity() != capacity || 
        train.getCurrentLoad() != 0 || 
        train.getAvailableCapacity() != capacity ||
        !train.getIsActive()) {
        return false;
    }
    
    // Property: Load percentage should be 0 initially
    if (train.getLoadPercentage() != 0.0) {
        return false;
    }
    
    // Property: Adding passengers within capacity should succeed
    int passengersToAdd = PropertyTestFramework::randomInt(1, capacity);
    if (!train.addPassengers(passengersToAdd)) {
        return false;
    }
    
    // Property: Current load should match added passengers
    if (train.getCurrentLoad() != passengersToAdd) {
        return false;
    }
    
    // Property: Available capacity should be reduced correctly
    if (train.getAvailableCapacity() != (capacity - passengersToAdd)) {
        return false;
    }
    
    // Property: Adding passengers beyond capacity should fail
    int excessPassengers = capacity - passengersToAdd + 1;
    if (train.addPassengers(excessPassengers)) {
        return false;
    }
    
    // Property: Load should remain unchanged after failed addition
    if (train.getCurrentLoad() != passengersToAdd) {
        return false;
    }
    
    // Property: Removing passengers should work correctly
    int passengersToRemove = PropertyTestFramework::randomInt(1, passengersToAdd);
    if (!train.removePassengers(passengersToRemove)) {
        return false;
    }
    
    // Property: Load should be reduced correctly
    if (train.getCurrentLoad() != (passengersToAdd - passengersToRemove)) {
        return false;
    }
    
    return true;
}

/**
 * Property Test 4: Station Queue Management
 * Tests that station passenger queues maintain FIFO order and capacity constraints
 */
bool testStationQueueIntegrity() {
    string name = PropertyTestFramework::randomStationName();
    int capacity = PropertyTestFramework::randomInt(1000, 10000);
    int platforms = PropertyTestFramework::randomInt(2, 8);
    
    Station station(name, capacity, platforms);
    
    // Property: New station should have correct initial state
    if (station.getName() != name || 
        station.getCapacity() != capacity || 
        station.getCurrentCrowd() != 0 || 
        station.getQueueSize() != 0 ||
        station.getPlatformCapacities().size() != platforms) {
        return false;
    }
    
    // Property: Platform capacities should sum to approximately total capacity
    vector<int> platformCaps = station.getPlatformCapacities();
    int totalPlatformCap = 0;
    for (int cap : platformCaps) {
        totalPlatformCap += cap;
    }
    if (abs(totalPlatformCap - capacity) > platforms) { // Allow small rounding differences
        return false;
    }
    
    // Property: Adding passengers should maintain FIFO order
    vector<Passenger> addedPassengers;
    int passengersToAdd = PropertyTestFramework::randomInt(10, min(100, capacity));
    
    for (int i = 0; i < passengersToAdd; i++) {
        Passenger p(i, name, PropertyTestFramework::randomStationName());
        addedPassengers.push_back(p);
        
        if (!station.addPassenger(p)) {
            return false; // Should succeed within capacity
        }
        
        // Property: Queue size and crowd should increase
        if (station.getQueueSize() != (i + 1) || station.getCurrentCrowd() != (i + 1)) {
            return false;
        }
    }
    
    // Property: Retrieving passengers should maintain FIFO order
    for (int i = 0; i < passengersToAdd; i++) {
        if (station.getQueueSize() == 0) {
            return false;
        }
        
        Passenger retrieved = station.getNextPassenger();
        Passenger expected = addedPassengers[i];
        
        // Property: Retrieved passenger should match expected (FIFO)
        if (retrieved.getId() != expected.getId() || 
            retrieved.getOrigin() != expected.getOrigin() || 
            retrieved.getDestination() != expected.getDestination()) {
            return false;
        }
        
        // Property: Queue size and crowd should decrease
        int expectedSize = passengersToAdd - i - 1;
        if (station.getQueueSize() != expectedSize || station.getCurrentCrowd() != expectedSize) {
            return false;
        }
    }
    
    // Property: Station should be empty after removing all passengers
    if (station.getQueueSize() != 0 || station.getCurrentCrowd() != 0) {
        return false;
    }
    
    return true;
}

/**
 * Property Test 5: Hash Map and Set Operations
 * Tests hash-based data structures maintain uniqueness and fast lookup
 */
bool testHashMapSetIntegrity() {
    unordered_map<string, int> stationMap;
    unordered_set<string> visitedStations;
    map<string, vector<int>> destinationFreq;
    set<int> uniqueIds;
    
    // Generate random station data
    int numOperations = PropertyTestFramework::randomInt(50, 200);
    vector<string> stations;
    vector<int> ids;
    
    for (int i = 0; i < numOperations; i++) {
        stations.push_back(PropertyTestFramework::randomStationName());
        ids.push_back(PropertyTestFramework::randomInt(1, 1000));
    }
    
    // Property: Hash map should store and retrieve values correctly
    for (int i = 0; i < numOperations; i++) {
        stationMap[stations[i]] = ids[i];
        
        // Property: Immediate retrieval should work
        if (stationMap[stations[i]] != ids[i]) {
            return false;
        }
        
        // Property: Map size should not exceed number of unique keys
        if (stationMap.size() > static_cast<size_t>(i + 1)) {
            return false;
        }
    }
    
    // Property: Set should maintain uniqueness
    for (const string& station : stations) {
        visitedStations.insert(station);
    }
    
    // Property: Set size should equal number of unique stations
    unordered_set<string> uniqueStations(stations.begin(), stations.end());
    if (visitedStations.size() != uniqueStations.size()) {
        return false;
    }
    
    // Property: All unique stations should be in the set
    for (const string& station : uniqueStations) {
        if (visitedStations.find(station) == visitedStations.end()) {
            return false;
        }
    }
    
    // Property: Ordered set should maintain uniqueness and ordering
    for (int id : ids) {
        uniqueIds.insert(id);
    }
    
    // Property: Set should be sorted
    vector<int> sortedIds(uniqueIds.begin(), uniqueIds.end());
    if (!is_sorted(sortedIds.begin(), sortedIds.end())) {
        return false;
    }
    
    // Property: Frequency map should count correctly
    for (int i = 0; i < numOperations; i++) {
        destinationFreq[stations[i]].push_back(ids[i]);
    }
    
    // Property: Each station should have correct number of entries
    for (const auto& pair : destinationFreq) {
        int expectedCount = count(stations.begin(), stations.end(), pair.first);
        if (static_cast<int>(pair.second.size()) != expectedCount) {
            return false;
        }
    }
    
    return true;
}

/*
================================================================================
                            MAIN TEST EXECUTION
================================================================================
*/

int main() {
    cout << "================================================================================\n";
    cout << "                    PROPERTY-BASED TESTS FOR DATA STRUCTURES\n";
    cout << "================================================================================\n";
    cout << "Feature: mumbai-train-management\n";
    cout << "Property 1: Data Structure Integrity\n";
    cout << "Validates: Requirements 2.1, 2.2, 2.3, 2.4, 2.5, 2.6, 2.7, 2.8, 2.9, 2.10, 2.11, 2.12\n";
    cout << "================================================================================\n";
    
    PropertyTestFramework::initialize();
    
    // Run all property tests with 100 iterations each
    PropertyTestFramework::runTest("CircularQueue Integrity", testCircularQueueIntegrity, 100);
    PropertyTestFramework::runTest("Passenger Data Integrity", testPassengerIntegrity, 100);
    PropertyTestFramework::runTest("Train Capacity Management", testTrainCapacityIntegrity, 100);
    PropertyTestFramework::runTest("Station Queue Management", testStationQueueIntegrity, 100);
    PropertyTestFramework::runTest("HashMap and Set Operations", testHashMapSetIntegrity, 100);
    
    PropertyTestFramework::printSummary();
    
    return 0;
}

/*
================================================================================
                            COMPILATION AND EXECUTION
================================================================================

Compilation:
g++ test_data_structures.cpp -o test_data_structures -std=c++17

Execution:
./test_data_structures

Expected Output:
- Property test results for each data structure
- Pass/fail status for each test
- Summary of all test results
- Detailed failure information if any tests fail

================================================================================
*/