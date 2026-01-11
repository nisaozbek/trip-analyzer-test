#ifndef ANALYZER_H
#define ANALYZER_H

#include <string>
#include <vector>
#include <unordered_map>

struct ZoneCount {
    std::string zone;
    long long count;
};

struct SlotCount {
    std::string zone;
    int hour;  // 0-23
    long long count;
};

class TripAnalyzer {
private:
    std::unordered_map<std::string, long long> zoneTripCount;
    std::unordered_map<std::string, long long> slotTripCount;
    
public:
    // Constructor
    TripAnalyzer() {}
    
    // Parse Trips.csv, skip dirty rows, never crash
    void ingestFile(const std::string& filename);
    
    // Top K zones: count desc, zone asc
    std::vector<ZoneCount> topZones(int limit = 10) const;
    
    // Top K slots: count desc, zone asc, hour asc
    std::vector<SlotCount> topBusySlots(int limit = 10) const;
};

#endif