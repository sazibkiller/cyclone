#include <iostream>
#include <string>
#include "cyclone.h"
#include "puzzles.h" // <-- নতুন হেডার যোগ করা হয়েছে

void print_usage(const char* prog_name) {
    std::cerr << "Usage: " << prog_name << " -p <puzzle_id> [-t <threads>]" << std::endl;
}

int main(int argc, char* argv[]) {
    int puzzle_id = 0;
    int threads = std::thread::hardware_concurrency();

    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-p" && i + 1 < argc) {
            puzzle_id = std::stoi(argv[++i]);
        } else if (arg == "-t" && i + 1 < argc) {
            threads = std::stoi(argv[++i]);
        }
    }

    if (puzzle_id == 0) {
        std::cerr << "Error: Puzzle ID is required." << std::endl;
        print_usage(argv[0]);
        return 1;
    }

    try {
        // ১. আগে পাজল লোড করা হচ্ছে
        Puzzles puzzles("puzzles.csv");
        Puzzle selected_puzzle;
        if (!puzzles.get_puzzle(puzzle_id, selected_puzzle)) {
            throw std::runtime_error("Puzzle ID not found in puzzles.csv!");
        }

        // ২. এখন সম্পূর্ণ ডেটা সহ Cyclone অবজেক্ট তৈরি করা হচ্ছে
        Cyclone cyclone(selected_puzzle, threads);
        cyclone.run();
        
    } catch(const std::exception& e) {
        std::cerr << "Critical Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
