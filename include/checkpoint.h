#ifndef CHECKPOINT_H
#define CHECKPOINT_H
#include <string>
#include "util.h"

class Checkpoint {
public:
    Checkpoint(int puzzle_id);
    void save(unsigned __int128 key);
    unsigned __int128 load();
private:
    std::string filename;
};
#endif
