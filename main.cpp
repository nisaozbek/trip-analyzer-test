#include "analyzer.h"
#include <iostream>
#include <iomanip>
#include <chrono>

using namespace std;
using namespace std::chrono;

static void printZones(const vector<ZoneCount>& v) {
    cout << "TOP_ZONES\n";
    for (auto& x : v)
        cout << x.zone << "," << x.count << "\n";
}

static void printSlots(const vector<SlotCount>& v) {
    cout << "TOP_SLOTS\n";
    for (auto& x : v)
        cout << x.zone << "," << x.hour << "," << x.count << "\n";
}

int main() {
    auto t0 = high_resolution_clock::now();
    
    TripAnalyzer analyzer;
    analyzer.ingestFile("SmallTrips.csv");
    
    printZones(analyzer.topZones(10));
    printSlots(analyzer.topBusySlots(10));
    
    auto t1 = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(t1 - t0);
    
    cout << "\nExecution time: " << duration.count() << " ms\n";
    
    return 0;
}
