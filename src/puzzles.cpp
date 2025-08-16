#include "puzzles.h"
#include "util.h" // <-- নিশ্চিত করুন এই লাইনটি আছে
#include <fstream>
#include <sstream>
#include <iostream>

Puzzles::Puzzles(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open puzzles file: " + filename);
    }
    std::string line;
    getline(file, line); // হেডার লাইন বাদ দেওয়া
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::stringstream ss(line);
        std::string field;
        Puzzle p;
        getline(ss, field, ','); p.id = std::stoi(field);
        getline(ss, field, ','); p.hash160 = field;
        
        // এখানে সঠিক নামে ফাংশন কল করা হয়েছে
        getline(ss, field, ','); p.start_key = hex_to_128(field);
        getline(ss, field, ','); p.end_key = hex_to_128(field);
        
        puzzle_map[p.id] = p;
    }
}

bool Puzzles::get_puzzle(int id, Puzzle& out_puzzle) const {
    auto it = puzzle_map.find(id);
    if (it != puzzle_map.end()) {
        out_puzzle = it->second;
        return true;
    }
    return false;
}
