#include "checkpoint.h"
#include <fstream>

Checkpoint::Checkpoint(int puzzle_id) {
    filename = "checkpoint_p" + std::to_string(puzzle_id) + ".dat";
}
void Checkpoint::save(unsigned __int128 key) {
    std::ofstream file(filename, std::ios::binary);
    file.write(reinterpret_cast<const char*>(&key), sizeof(key));
}
unsigned __int128 Checkpoint::load() {
    std::ifstream file(filename, std::ios::binary);
    if(file.good()) {
        unsigned __int128 key = 0;
        file.read(reinterpret_cast<char*>(&key), sizeof(key));
        return key;
    }
    return 0;
}
