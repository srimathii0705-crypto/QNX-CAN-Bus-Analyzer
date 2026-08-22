#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;

struct CanFrame {
    uint32_t id{};
    uint8_t dlc{};
    std::array<uint8_t, 8> data{};
    uint64_t timestamp_ms{};
};

struct Decoded {
    std::string name;
    double value{};
    std::string unit;
};

static uint16_t u16(const CanFrame& f) {
    return static_cast<uint16_t>((f.data[0] << 8) | f.data[1]);
}

Decoded decode(const CanFrame& f) {
    switch (f.id) {
        case 0x100: return {"Vehicle Speed", u16(f) / 10.0, "km/h"};
        case 0x101: return {"Engine RPM", static_cast<double>(u16(f)), "rpm"};
        case 0x102: return {"Coolant Temperature", u16(f) / 10.0 - 40.0, "C"};
        case 0x103: return {"Brake Status", f.data[0] ? 1.0 : 0.0, f.data[0] ? "ON" : "OFF"};
        case 0x104: return {"Battery Voltage", u16(f) / 100.0, "V"};
        default: return {"Unknown CAN ID", 0.0, ""};
    }
}

class Analyzer {
    std::map<uint32_t, uint64_t> lastSeen;
    std::map<uint32_t, int> count;
    std::ofstream csv;

public:
    Analyzer() {
        csv.open("can_log.csv");
        csv << "timestamp_ms,id,name,value,unit,status\n";
    }

    std::vector<std::string> analyze(const CanFrame& f, const Decoded& d) {
        std::vector<std::string> alerts;

        if (lastSeen.count(f.id)) {
            uint64_t period = f.timestamp_ms - lastSeen[f.id];
            if (period > 250) {
                alerts.push_back("TIMEOUT/PERIOD HIGH");
            }
            if (period < 5) {
                alerts.push_back("HIGH-FREQUENCY FRAME");
            }
        }

        lastSeen[f.id] = f.timestamp_ms;
        count[f.id]++;

        if (f.id == 0x100 && (d.value < 0 || d.value > 240))
            alerts.push_back("SPEED OUT OF RANGE");
        if (f.id == 0x101 && d.value > 7000)
            alerts.push_back("RPM ABNORMAL");
        if (f.id == 0x102 && d.value > 115)
            alerts.push_back("OVERHEAT");
        if (f.id == 0x104 && (d.value < 10.5 || d.value > 15.0))
            alerts.push_back("BATTERY VOLTAGE ABNORMAL");

        if (count[f.id] > 20 && f.id == 0x101)
            alerts.push_back("REPEATED HIGH-RATE RPM TRAFFIC");

        std::string status = alerts.empty() ? "OK" : "ALERT";
        csv << f.timestamp_ms << ",0x" << std::hex << f.id << std::dec << ","
            << d.name << "," << d.value << "," << d.unit << "," << status << "\n";
        return alerts;
    }

    void summary() const {
        std::cout << "\n=== CAN TRAFFIC SUMMARY ===\n";
        for (const auto& [id, n] : count) {
            std::cout << "ID 0x" << std::hex << id << std::dec
                      << " -> " << n << " frames\n";
        }
    }
};

CanFrame makeFrame(uint32_t id, double value, uint64_t ts) {
    CanFrame f;
    f.id = id;
    f.dlc = 2;
    f.timestamp_ms = ts;

    uint16_t raw = 0;
    if (id == 0x100) raw = static_cast<uint16_t>(std::round(value * 10));
    else if (id == 0x101) raw = static_cast<uint16_t>(std::round(value));
    else if (id == 0x102) raw = static_cast<uint16_t>(std::round((value + 40) * 10));
    else if (id == 0x104) raw = static_cast<uint16_t>(std::round(value * 100));
    f.data[0] = static_cast<uint8_t>(raw >> 8);
    f.data[1] = static_cast<uint8_t>(raw & 0xff);

    if (id == 0x103) {
        f.dlc = 1;
        f.data[0] = static_cast<uint8_t>(value);
    }
    return f;
}

std::vector<CanFrame> simulate() {
    std::vector<CanFrame> frames;
    uint64_t t = 0;
    for (int i = 0; i < 35; ++i) {
        frames.push_back(makeFrame(0x100, 55 + (i % 12), t));
        frames.push_back(makeFrame(0x101, 1800 + i * 40, t + 2));
        frames.push_back(makeFrame(0x102, 82 + (i % 5), t + 4));
        frames.push_back(makeFrame(0x103, i % 10 == 0, t + 6));
        frames.push_back(makeFrame(0x104, 13.7, t + 8));
        t += 100;
    }

    // Inject intentionally abnormal traffic for demonstration.
    frames.push_back(makeFrame(0x101, 8200, t + 10));   // RPM anomaly
    frames.push_back(makeFrame(0x102, 122, t + 20));    // overheat
    frames.push_back(makeFrame(0x104, 9.4, t + 30));    // low voltage
    frames.push_back(makeFrame(0x100, 300, t + 40));    // speed anomaly
    return frames;
}

int main() {
    std::cout << "QNX Automotive CAN Bus Analyzer - Software Simulation\n";
    std::cout << "=====================================================\n";

    Analyzer analyzer;
    auto frames = simulate();

    int alertCount = 0;
    for (const auto& f : frames) {
        Decoded d = decode(f);
        auto alerts = analyzer.analyze(f, d);

        std::cout << "t=" << std::setw(5) << f.timestamp_ms
                  << " ms | ID=0x" << std::hex << std::setw(3)
                  << std::setfill('0') << f.id << std::setfill(' ') << std::dec
                  << " | " << std::setw(22) << std::left << d.name
                  << " | " << std::setw(8) << d.value << " " << d.unit;

        if (!alerts.empty()) {
            ++alertCount;
            std::cout << " | ALERT: ";
            for (size_t i = 0; i < alerts.size(); ++i) {
                if (i) std::cout << "; ";
                std::cout << alerts[i];
            }
        }
        std::cout << "\n";
    }

    analyzer.summary();
    std::cout << "\nAlerts detected: " << alertCount << "\n";
    std::cout << "CSV log: can_log.csv\n";
    return 0;
}
