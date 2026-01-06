/*
================================================================================
                    PROPERTY-BASED TESTS FOR GRAPH OPERATIONS
================================================================================

Property 2: Graph Algorithm Correctness
**Validates: Requirements 3.1, 3.2, 3.3, 3.14, 4.6**

This file contains property-based tests to validate the correctness of graph
operations in the Mumbai Train Management System. The tests verify that graph
algorithms maintain their mathematical properties across all valid inputs.

Feature: mumbai-train-management, Property 2: Graph Algorithm Correctness

Compilation: g++ test_graph_properties.cpp -o test_graph -std=c++17
Execution: ./test_graph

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
#include <iomanip>
#include <sstream>
#include <list>
#include <random>
#include <cassert>
#include <functional>

using namespace std;

// Include the main system (we'll copy the necessary parts)
namespace MumbaiTrainSystem {

// Copy the CircularQueue template class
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

// Copy necessary classes (simplified versions for testing)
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
        updateCrowdData(currentCrowd);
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

    void updateCrowdData(int count) {
        crowdMonitor.enqueue(count);
        lastUpdateTime = time(nullptr);
    }

    double getAverageCrowd() const {
        return crowdMonitor.getAverage();
    }

    string getMostPopularDestination() const {
        if (destinationCount.empty()) {
            return "None";
        }
        
        string mostPopular = "";
        int maxCount = 0;
        for (const auto& pair : destinationCount) {
            if (pair.second > maxCount) {
                maxCount = pair.second;
                mostPopular = pair.first;
            }
        }
        return mostPopular;
    }

    map<string, int> getDestinationFrequency() const {
        return destinationCount;
    }

    void clearAllPassengers() {
        while (!passengerQueue.empty()) {
            passengerQueue.pop();
        }
        currentCrowd = 0;
        destinationCount.clear();
    }
};

// Simplified RailwayNetwork class for testing
class RailwayNetwork {
private:
    vector<vector<pair<int, int>>> adjList;
    unordered_map<string, vector<pair<string, int>>> adjMap;
    unordered_map<string, int> stationNameToId;
    vector<string> stationIdToName;
    vector<vector<int>> connectivityMatrix;
    vector<vector<int>> distanceMatrix;
    vector<Station> stations;
    unordered_map<string, int> stationCapacityMap;
    unordered_map<string, string> stationTypeMap;
    unordered_map<int, vector<int>> stationPlatformMap;
    int totalStations;
    int totalRoutes;
    bool isNetworkModified;
    bool isMatrixUpdated;

    void resizeMatrices(int newSize) {
        connectivityMatrix.resize(newSize);
        for (int i = 0; i < newSize; i++) {
            connectivityMatrix[i].resize(newSize, -1);
        }
        
        distanceMatrix.resize(newSize);
        for (int i = 0; i < newSize; i++) {
            distanceMatrix[i].resize(newSize, INT_MAX);
            distanceMatrix[i][i] = 0;
        }
    }

    void updateDistanceMatrix() {
        if (totalStations == 0) return;
        
        for (int i = 0; i < totalStations; i++) {
            for (int j = 0; j < totalStations; j++) {
                if (i == j) {
                    distanceMatrix[i][j] = 0;
                } else if (connectivityMatrix[i][j] != -1) {
                    distanceMatrix[i][j] = connectivityMatrix[i][j];
                } else {
                    distanceMatrix[i][j] = INT_MAX;
                }
            }
        }
        
        for (int k = 0; k < totalStations; k++) {
            for (int i = 0; i < totalStations; i++) {
                for (int j = 0; j < totalStations; j++) {
                    if (distanceMatrix[i][k] != INT_MAX && 
                        distanceMatrix[k][j] != INT_MAX &&
                        distanceMatrix[i][k] + distanceMatrix[k][j] < distanceMatrix[i][j]) {
                        distanceMatrix[i][j] = distanceMatrix[i][k] + distanceMatrix[k][j];
                    }
                }
            }
        }
        
        isMatrixUpdated = true;
    }

public:
    RailwayNetwork() : totalStations(0), totalRoutes(0), isNetworkModified(false), isMatrixUpdated(false) {}

    bool addStation(const string& name, int capacity, int numPlatforms = 4, const string& stationType = "minor") {
        if (stationNameToId.find(name) != stationNameToId.end()) {
            return false;
        }
        
        if (name.empty() || capacity <= 0 || numPlatforms <= 0) {
            return false;
        }
        
        int stationId = totalStations;
        
        stationNameToId[name] = stationId;
        stationIdToName.push_back(name);
        stationCapacityMap[name] = capacity;
        stationTypeMap[name] = stationType;
        
        vector<int> platforms;
        int capacityPerPlatform = capacity / numPlatforms;
        for (int i = 0; i < numPlatforms; i++) {
            platforms.push_back(capacityPerPlatform);
        }
        stationPlatformMap[stationId] = platforms;
        
        Station newStation(name, capacity, numPlatforms);
        stations.push_back(newStation);
        
        adjList.push_back(vector<pair<int, int>>());
        adjMap[name] = vector<pair<string, int>>();
        
        resizeMatrices(totalStations + 1);
        
        totalStations++;
        isNetworkModified = true;
        isMatrixUpdated = false;
        
        return true;
    }

    bool addRoute(const string& fromStation, const string& toStation, int travelTime) {
        if (fromStation.empty() || toStation.empty() || travelTime <= 0) {
            return false;
        }
        
        auto fromIt = stationNameToId.find(fromStation);
        auto toIt = stationNameToId.find(toStation);
        
        if (fromIt == stationNameToId.end() || toIt == stationNameToId.end()) {
            return false;
        }
        
        int fromId = fromIt->second;
        int toId = toIt->second;
        
        // Check for existing route
        for (const auto& route : adjList[fromId]) {
            if (route.first == toId) {
                return false; // Route already exists
            }
        }
        
        adjList[fromId].push_back({toId, travelTime});
        adjMap[fromStation].push_back({toStation, travelTime});
        
        adjList[toId].push_back({fromId, travelTime});
        adjMap[toStation].push_back({fromStation, travelTime});
        
        connectivityMatrix[fromId][toId] = travelTime;
        connectivityMatrix[toId][fromId] = travelTime;
        
        totalRoutes += 2;
        isNetworkModified = true;
        isMatrixUpdated = false;
        
        return true;
    }

    int getStationId(const string& stationName) const {
        auto it = stationNameToId.find(stationName);
        return (it != stationNameToId.end()) ? it->second : -1;
    }

    string getStationName(int stationId) const {
        if (stationId >= 0 && stationId < static_cast<int>(stationIdToName.size())) {
            return stationIdToName[stationId];
        }
        return "";
    }

    vector<pair<string, int>> getAdjacentStations(const string& stationName) const {
        auto it = adjMap.find(stationName);
        if (it != adjMap.end()) {
            return it->second;
        }
        return vector<pair<string, int>>();
    }

    bool areDirectlyConnected(const string& fromStation, const string& toStation) const {
        int fromId = getStationId(fromStation);
        int toId = getStationId(toStation);
        
        if (fromId == -1 || toId == -1) return false;
        
        return connectivityMatrix[fromId][toId] != -1;
    }

    int getShortestTime(const string& fromStation, const string& toStation) {
        int fromId = getStationId(fromStation);
        int toId = getStationId(toStation);
        
        if (fromId == -1 || toId == -1) return -1;
        
        if (!isMatrixUpdated) {
            updateDistanceMatrix();
        }
        
        int time = distanceMatrix[fromId][toId];
        return (time == INT_MAX) ? -1 : time;
    }

    int getTotalStations() const { return totalStations; }
    int getTotalRoutes() const { return totalRoutes; }
    vector<string> getAllStationNames() const { return stationIdToName; }

    // BFS implementation for testing
    bool isConnected() const {
        if (totalStations <= 1) return true;
        
        vector<bool> visited(totalStations, false);
        queue<int> q;
        q.push(0);
        visited[0] = true;
        int visitedCount = 1;
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            
            for (const auto& neighbor : adjList[current]) {
                if (!visited[neighbor.first]) {
                    visited[neighbor.first] = true;
                    q.push(neighbor.first);
                    visitedCount++;
                }
            }
        }
        
        return visitedCount == totalStations;
    }

    // DFS implementation for testing
    void dfsUtil(int vertex, vector<bool>& visited) const {
        visited[vertex] = true;
        
        for (const auto& neighbor : adjList[vertex]) {
            if (!visited[neighbor.first]) {
                dfsUtil(neighbor.first, visited);
            }
        }
    }

    bool isConnectedDFS() const {
        if (totalStations <= 1) return true;
        
        vector<bool> visited(totalStations, false);
        dfsUtil(0, visited);
        
        for (bool v : visited) {
            if (!v) return false;
        }
        return true;
    }
};

} // namespace MumbaiTrainSystem

/*
================================================================================
                            PROPERTY-BASED TEST FRAMEWORK
================================================================================
*/

class PropertyTestFramework {
public:
    int totalTests;
    int passedTests;
    int failedTests;
    mt19937 rng;

public:
    PropertyTestFramework() : totalTests(0), passedTests(0), failedTests(0) {
        rng.seed(time(nullptr));
    }

    void runTest(const string& testName, function<bool()> testFunction, int iterations = 100) {
        cout << "\n=== Running Property Test: " << testName << " ===" << endl;
        cout << "Iterations: " << iterations << endl;
        
        int localPassed = 0;
        int localFailed = 0;
        
        for (int i = 0; i < iterations; i++) {
            try {
                if (testFunction()) {
                    localPassed++;
                } else {
                    localFailed++;
                    cout << "FAILED at iteration " << (i + 1) << endl;
                }
            } catch (const exception& e) {
                localFailed++;
                cout << "EXCEPTION at iteration " << (i + 1) << ": " << e.what() << endl;
            }
        }
        
        totalTests += iterations;
        passedTests += localPassed;
        failedTests += localFailed;
        
        cout << "Results: " << localPassed << "/" << iterations << " passed";
        if (localFailed > 0) {
            cout << " (" << localFailed << " failed)";
        }
        cout << endl;
        
        if (localFailed == 0) {
            cout << "✓ PROPERTY HOLDS" << endl;
        } else {
            cout << "✗ PROPERTY VIOLATED" << endl;
        }
    }

    void printSummary() {
        cout << "\n================================================================================\n";
        cout << "                           PROPERTY TEST SUMMARY\n";
        cout << "================================================================================\n";
        cout << "Total Tests: " << totalTests << endl;
        cout << "Passed: " << passedTests << endl;
        cout << "Failed: " << failedTests << endl;
        cout << "Success Rate: " << fixed << setprecision(2) 
             << (totalTests > 0 ? (static_cast<double>(passedTests) / totalTests * 100.0) : 0.0) << "%" << endl;
        
        if (failedTests == 0) {
            cout << "\n🎉 ALL PROPERTIES HOLD! Graph operations are correct." << endl;
        } else {
            cout << "\n⚠️  Some properties failed. Review implementation." << endl;
        }
        cout << "================================================================================\n";
    }

    // Random generators for testing
    string generateRandomStationName() {
        vector<string> prefixes = {"Station", "Stop", "Terminal", "Junction", "Central"};
        vector<string> suffixes = {"A", "B", "C", "D", "E", "1", "2", "3", "North", "South"};
        
        uniform_int_distribution<int> prefixDist(0, prefixes.size() - 1);
        uniform_int_distribution<int> suffixDist(0, suffixes.size() - 1);
        
        return prefixes[prefixDist(rng)] + "_" + suffixes[suffixDist(rng)] + "_" + to_string(rng() % 1000);
    }

    int generateRandomCapacity() {
        uniform_int_distribution<int> dist(1000, 20000);
        return dist(rng);
    }

    int generateRandomTravelTime() {
        uniform_int_distribution<int> dist(5, 60);
        return dist(rng);
    }

    int generateRandomPlatforms() {
        uniform_int_distribution<int> dist(2, 8);
        return dist(rng);
    }
};

/*
================================================================================
                            GRAPH PROPERTY TESTS
================================================================================
*/

PropertyTestFramework framework;

/**
 * Property 2.1: Graph Consistency
 * For any railway network, adjacency list and adjacency map should be consistent
 */
bool testGraphConsistency() {
    using namespace MumbaiTrainSystem;
    
    RailwayNetwork network;
    
    // Generate random stations
    int numStations = 3 + (framework.rng() % 8); // 3-10 stations
    vector<string> stationNames;
    
    for (int i = 0; i < numStations; i++) {
        string name = framework.generateRandomStationName();
        int capacity = framework.generateRandomCapacity();
        int platforms = framework.generateRandomPlatforms();
        
        if (network.addStation(name, capacity, platforms)) {
            stationNames.push_back(name);
        }
    }
    
    // Generate random routes
    int numRoutes = 1 + (framework.rng() % (stationNames.size() * 2));
    for (int i = 0; i < numRoutes; i++) {
        if (stationNames.size() >= 2) {
            int from = framework.rng() % stationNames.size();
            int to = framework.rng() % stationNames.size();
            
            if (from != to) {
                int travelTime = framework.generateRandomTravelTime();
                network.addRoute(stationNames[from], stationNames[to], travelTime);
            }
        }
    }
    
    // Test consistency: if A->B exists in adjacency list, it should exist in adjacency map
    for (const string& station : stationNames) {
        vector<pair<string, int>> adjacent = network.getAdjacentStations(station);
        
        // Check that all adjacent stations are valid
        for (const auto& adj : adjacent) {
            if (network.getStationId(adj.first) == -1) {
                return false; // Adjacent station doesn't exist
            }
            
            // Check bidirectional consistency
            vector<pair<string, int>> reverseAdjacent = network.getAdjacentStations(adj.first);
            bool foundReverse = false;
            for (const auto& revAdj : reverseAdjacent) {
                if (revAdj.first == station && revAdj.second == adj.second) {
                    foundReverse = true;
                    break;
                }
            }
            if (!foundReverse) {
                return false; // Bidirectional route not found
            }
        }
    }
    
    return true;
}

/**
 * Property 2.2: Connectivity Preservation
 * For any connected railway network, BFS and DFS should agree on connectivity
 */
bool testConnectivityPreservation() {
    using namespace MumbaiTrainSystem;
    
    RailwayNetwork network;
    
    // Generate a connected network
    int numStations = 3 + (framework.rng() % 6); // 3-8 stations
    vector<string> stationNames;
    
    for (int i = 0; i < numStations; i++) {
        string name = "Station_" + to_string(i);
        int capacity = framework.generateRandomCapacity();
        
        if (network.addStation(name, capacity)) {
            stationNames.push_back(name);
        }
    }
    
    // Create a connected network by connecting each station to the next
    for (int i = 0; i < static_cast<int>(stationNames.size()) - 1; i++) {
        int travelTime = framework.generateRandomTravelTime();
        network.addRoute(stationNames[i], stationNames[i + 1], travelTime);
    }
    
    // Add some random additional connections
    int extraConnections = framework.rng() % 3;
    for (int i = 0; i < extraConnections; i++) {
        if (stationNames.size() >= 2) {
            int from = framework.rng() % stationNames.size();
            int to = framework.rng() % stationNames.size();
            
            if (from != to) {
                int travelTime = framework.generateRandomTravelTime();
                network.addRoute(stationNames[from], stationNames[to], travelTime);
            }
        }
    }
    
    // Test that BFS and DFS agree on connectivity
    bool bfsConnected = network.isConnected();
    bool dfsConnected = network.isConnectedDFS();
    
    return bfsConnected == dfsConnected;
}

/**
 * Property 2.3: Shortest Path Correctness
 * For any railway network, shortest path should satisfy triangle inequality
 */
bool testShortestPathCorrectness() {
    using namespace MumbaiTrainSystem;
    
    RailwayNetwork network;
    
    // Generate stations
    int numStations = 4 + (framework.rng() % 4); // 4-7 stations
    vector<string> stationNames;
    
    for (int i = 0; i < numStations; i++) {
        string name = "Station_" + to_string(i);
        int capacity = framework.generateRandomCapacity();
        
        if (network.addStation(name, capacity)) {
            stationNames.push_back(name);
        }
    }
    
    // Create routes
    for (int i = 0; i < static_cast<int>(stationNames.size()) - 1; i++) {
        int travelTime = framework.generateRandomTravelTime();
        network.addRoute(stationNames[i], stationNames[i + 1], travelTime);
    }
    
    // Add some cross connections
    if (stationNames.size() >= 3) {
        network.addRoute(stationNames[0], stationNames[2], framework.generateRandomTravelTime());
    }
    
    // Test triangle inequality: dist(A,C) <= dist(A,B) + dist(B,C)
    if (stationNames.size() >= 3) {
        string A = stationNames[0];
        string B = stationNames[1];
        string C = stationNames[2];
        
        int distAC = network.getShortestTime(A, C);
        int distAB = network.getShortestTime(A, B);
        int distBC = network.getShortestTime(B, C);
        
        // If all paths exist, triangle inequality should hold
        if (distAC != -1 && distAB != -1 && distBC != -1) {
            return distAC <= distAB + distBC;
        }
    }
    
    return true; // If paths don't exist, property trivially holds
}

/**
 * Property 2.4: Direct Connection Consistency
 * For any two stations, direct connection check should match adjacency information
 */
bool testDirectConnectionConsistency() {
    using namespace MumbaiTrainSystem;
    
    RailwayNetwork network;
    
    // Generate stations
    int numStations = 3 + (framework.rng() % 5); // 3-7 stations
    vector<string> stationNames;
    
    for (int i = 0; i < numStations; i++) {
        string name = "Station_" + to_string(i);
        int capacity = framework.generateRandomCapacity();
        
        if (network.addStation(name, capacity)) {
            stationNames.push_back(name);
        }
    }
    
    // Add some routes
    int numRoutes = 1 + (framework.rng() % stationNames.size());
    for (int i = 0; i < numRoutes && stationNames.size() >= 2; i++) {
        int from = framework.rng() % stationNames.size();
        int to = framework.rng() % stationNames.size();
        
        if (from != to) {
            int travelTime = framework.generateRandomTravelTime();
            network.addRoute(stationNames[from], stationNames[to], travelTime);
        }
    }
    
    // Test consistency between direct connection check and adjacency list
    for (const string& station1 : stationNames) {
        for (const string& station2 : stationNames) {
            if (station1 != station2) {
                bool directlyConnected = network.areDirectlyConnected(station1, station2);
                
                // Check if this matches adjacency information
                vector<pair<string, int>> adjacent = network.getAdjacentStations(station1);
                bool foundInAdjacency = false;
                for (const auto& adj : adjacent) {
                    if (adj.first == station2) {
                        foundInAdjacency = true;
                        break;
                    }
                }
                
                if (directlyConnected != foundInAdjacency) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

/**
 * Property 2.5: Station ID Mapping Consistency
 * For any station, ID->Name->ID should be identity, and Name->ID->Name should be identity
 */
bool testStationMappingConsistency() {
    using namespace MumbaiTrainSystem;
    
    RailwayNetwork network;
    
    // Generate stations
    int numStations = 2 + (framework.rng() % 8); // 2-9 stations
    vector<string> stationNames;
    
    for (int i = 0; i < numStations; i++) {
        string name = framework.generateRandomStationName();
        int capacity = framework.generateRandomCapacity();
        
        if (network.addStation(name, capacity)) {
            stationNames.push_back(name);
        }
    }
    
    // Test ID->Name->ID consistency
    for (int id = 0; id < network.getTotalStations(); id++) {
        string name = network.getStationName(id);
        if (name.empty()) return false;
        
        int backToId = network.getStationId(name);
        if (backToId != id) return false;
    }
    
    // Test Name->ID->Name consistency
    for (const string& name : stationNames) {
        int id = network.getStationId(name);
        if (id == -1) return false;
        
        string backToName = network.getStationName(id);
        if (backToName != name) return false;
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
    cout << "                    PROPERTY-BASED TESTS FOR GRAPH OPERATIONS\n";
    cout << "================================================================================\n";
    cout << "Feature: mumbai-train-management\n";
    cout << "Property 2: Graph Algorithm Correctness\n";
    cout << "Validates: Requirements 3.1, 3.2, 3.3, 3.14, 4.6\n";
    cout << "================================================================================\n";
    
    // Run all property tests with 100 iterations each
    framework.runTest("Graph Consistency", testGraphConsistency, 100);
    framework.runTest("Connectivity Preservation", testConnectivityPreservation, 100);
    framework.runTest("Shortest Path Correctness", testShortestPathCorrectness, 100);
    framework.runTest("Direct Connection Consistency", testDirectConnectionConsistency, 100);
    framework.runTest("Station Mapping Consistency", testStationMappingConsistency, 100);
    
    // Print final summary
    framework.printSummary();
    
    return (framework.failedTests == 0) ? 0 : 1;
}

/*
================================================================================
                            EXPECTED PROPERTIES
================================================================================

The following properties should hold for all valid railway networks:

1. Graph Consistency: Adjacency list and adjacency map representations should 
   always be consistent with each other.

2. Connectivity Preservation: BFS and DFS algorithms should always agree on 
   whether the network is connected.

3. Shortest Path Correctness: Shortest paths should satisfy the triangle 
   inequality property.

4. Direct Connection Consistency: Direct connection checks should match 
   adjacency information.

5. Station Mapping Consistency: Station ID to name mappings should be 
   bidirectional and consistent.

These properties validate the correctness of graph algorithms and data structure
implementations across all possible valid inputs.

================================================================================
*/