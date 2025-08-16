#ifndef RUNNER_H
#define RUNNER_H

#include <vector>
#include <atomic>
#include <thread>
#include "puzzles.h"
#include "matcher.h"

class Runner {
public:
    Runner(const Puzzle& p, int threads);
    void run(unsigned __int128 start_key, std::atomic<bool>& solution_found, std::atomic<unsigned __int128>& total_checked);
    void wait_all();
    int get_num_threads() const { return num_threads; }

private:
    const Puzzle& puzzle;
    int num_threads;
    std::vector<uint8_t> target_bytes; // <-- নতুন সদস্য যোগ করা হয়েছে
    std::vector<std::thread> worker_threads;
};

#endif // RUNNER_H
