#ifndef SINK_H
#define SINK_H
#include <string>
#include <atomic>
#include "puzzles.h"

class Sink {
public:
    void report(const Puzzle& p, int threads, double mkeys_sec, unsigned __int128 total_checked, double elapsed_sec);
};
#endif
