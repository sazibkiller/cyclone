#include "sink.h"
#include <iostream>
#include <iomanip>
#include "util.h" // <-- এখানে সংশোধন করা হয়েছে

void Sink::report(const Puzzle& p, int threads, double mkeys_sec, unsigned __int128 total_checked, double elapsed_sec) {
    printf("\033[2J\033[H"); // Clear screen
    std::cout << "========== CYCLONE WORK IN PROGRESS ==========" << std::endl;
    std::cout << std::left << std::setw(16) << "Puzzle" << ": " << p.id << std::endl;
    std::cout << std::left << std::setw(16) << "Target Hash160" << ": " << p.hash160 << std::endl;
    std::cout << std::left << std::setw(16) << "Range" << ": " << u128_to_hex(p.start_key) << ":" << u128_to_hex(p.end_key) << std::endl;
    std::cout << std::left << std::setw(16) << "CPU Threads" << ": " << threads << std::endl;
    std::cout << std::left << std::setw(16) << "Speed (Mkeys/s)" << ": " << std::fixed << std::setprecision(2) << mkeys_sec << std::endl;
    std::cout << std::left << std::setw(16) << "Total Checked" << ": " << u128_to_hex(total_checked) << std::endl;
    
    int h = (int)elapsed_sec / 3600;
    int m = ((int)elapsed_sec % 3600) / 60;
    int s = (int)elapsed_sec % 60;
    std::cout << std::left << std::setw(16) << "Elapsed Time" << ": " 
              << std::setfill('0') << std::setw(2) << h << ":"
              << std::setfill('0') << std::setw(2) << m << ":"
              << std::setfill('0') << std::setw(2) << s << std::endl;
    std::cout << "============================================" << std::endl;
}

