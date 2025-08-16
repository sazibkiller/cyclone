#ifndef CYCLONE_H
#define CYCLONE_H

#include "puzzles.h"
#include "runner.h"
#include "sink.h"
#include "checkpoint.h"
#include <atomic>

class Cyclone {
public:
    // কনস্ট্রাক্টর পরিবর্তন করা হয়েছে
    Cyclone(const Puzzle& p, int threads);
    void run();

private:
    Puzzle puzzle;
    Runner runner;
    Sink sink;
    Checkpoint checkpoint;
    std::atomic<bool> solution_found;
    std::atomic<unsigned __int128> total_checked;
};

#endif // CYCLONE_H
