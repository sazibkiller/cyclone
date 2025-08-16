#ifndef PUZZLES_H
#define PUZZLES_H
#include <string>
#include <vector>
#include <map>
#include "util.h"

struct Puzzle {
    int id;
    std::string hash160;
    unsigned __int128 start_key;
    unsigned __int128 end_key;
};

class Puzzles {
public:
    Puzzles(const std::string& filename);
    bool get_puzzle(int id, Puzzle& out_puzzle) const;
private:
    std::map<int, Puzzle> puzzle_map;
};
#endif
