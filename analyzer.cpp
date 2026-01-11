#include "analyzer.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <cstring>

using namespace std;

// Fast hour extraction from datetime string
inline int extractHour(const char* datetime, size_t len) {
    const char* ptr = datetime;
    const char* end = datetime + len;
    
    while (ptr < end && *ptr != ' ') ptr++;
    if (ptr >= end - 2) return -1;
    
    ptr++;
    
    if (ptr + 1 >= end) return -1;
    
    char h1 = *ptr;
    char h2 = *(ptr + 1);
    
    if (h1 < '0' || h1 > '9' || h2 < '0' || h2 > '9') return -1;
    
    int hour = (h1 - '0') * 10 + (h2 - '0');
    
    return (hour >= 0 && hour <= 23) ? hour : -1;
}

// Fast CSV parsing
inline bool parseLine(const string& line, string& pickupZone, int& hour) {
    size_t len = line.length();
    if (len < 20) return false;
    
    const char* ptr = line.c_str();
    const char* end = ptr + len;
    int fieldCount = 0;
    const char* fieldStart = ptr;
    
    pickupZone.clear();
    
    while (ptr < end) {
        if (*ptr == ',') {
            size_t fieldLen = ptr - fieldStart;
            
            if (fieldCount == 1) {
                if (fieldLen == 0) return false;
                pickupZone.assign(fieldStart, fieldLen);
                size_t start = pickupZone.find_first_not_of(" \t");
                if (start == string::npos) return false;
                size_t end_pos = pickupZone.find_last_not_of(" \t");
                pickupZone = pickupZone.substr(start, end_pos - start + 1);
            } else if (fieldCount == 2) {
                hour = extractHour(fieldStart, fieldLen);
                if (hour == -1) return false;
                return true;
            }
            
            fieldCount++;
            fieldStart = ptr + 1;
        }
        ptr++;
    }
    
    return false;
}

void TripAnalyzer::ingestFile(const string& csvPath) {
    ifstream inputFile(csvPath);
    if (!inputFile.is_open()) {
        return;
    }
    
    zoneTripCount.clear();
    slotTripCount.clear();
    
    zoneTripCount.reserve(1000);
    slotTripCount.reserve(10000);
    
    string line;
    line.reserve(100);
    
    string pickupZone;
    pickupZone.reserve(20);
    
    bool firstLine = true;
    
    while (getline(inputFile, line)) {
        if (firstLine) {
            firstLine = false;
            continue;
        }
        
        if (line.empty()) continue;
        
        int hour;
        if (parseLine(line, pickupZone, hour)) {
            zoneTripCount[pickupZone]++;
            
            string slotKey;
            slotKey.reserve(25);
            slotKey = pickupZone;
            slotKey += '|';
            slotKey += to_string(hour);
            
            slotTripCount[slotKey]++;
        }
    }
    
    inputFile.close();
}

vector<ZoneCount> TripAnalyzer::topZones(int k) const {
    vector<ZoneCount> result;
    result.reserve(zoneTripCount.size());
    
    for (const auto& entry : zoneTripCount) {
        ZoneCount zc;
        zc.zone = entry.first;
        zc.count = entry.second;
        result.push_back(zc);
    }
    
    sort(result.begin(), result.end(), [](const ZoneCount& a, const ZoneCount& b) {
        if (a.count != b.count) return a.count > b.count;
        return a.zone < b.zone;
    });
    
    if (result.size() > (size_t)k) {
        result.resize(k);
    }
    
    return result;
}

vector<SlotCount> TripAnalyzer::topBusySlots(int k) const {
    vector<SlotCount> result;
    result.reserve(slotTripCount.size());
    
    for (const auto& entry : slotTripCount) {
        size_t pipePos = entry.first.find('|');
        string zoneID = entry.first.substr(0, pipePos);
        int hour = stoi(entry.first.substr(pipePos + 1));
        
        SlotCount sc;
        sc.zone = zoneID;
        sc.hour = hour;
        sc.count = entry.second;
        result.push_back(sc);
    }
    
    sort(result.begin(), result.end(), [](const SlotCount& a, const SlotCount& b) {
        if (a.count != b.count) return a.count > b.count;
        if (a.zone != b.zone) return a.zone < b.zone;
        return a.hour < b.hour;
    });
    
    if (result.size() > (size_t)k) {
        result.resize(k);
    }
    
    return result;
}