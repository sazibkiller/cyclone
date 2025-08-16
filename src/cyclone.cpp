#include "cyclone.h"
#include "util.h" 
#include <iostream>
#include <chrono>

// কনস্ট্রাক্টরটি এখন অনেক সহজ এবং সঠিক
Cyclone::Cyclone(const Puzzle& p, int threads) : 
    puzzle(p), 
    runner(this->puzzle, threads), 
    checkpoint(p.id) 
{
    solution_found = false;
    total_checked = 0;
}

void Cyclone::run() {
    unsigned __int128 start_key = checkpoint.load();
    if(start_key >= puzzle.start_key && start_key < puzzle.end_key) {
        std::cout << "Resuming search for puzzle " << puzzle.id << " from checkpoint: " << u128_to_hex(start_key) << std::endl;
        total_checked = start_key - puzzle.start_key;
    } else {
        start_key = puzzle.start_key;
        std::cout << "Starting new search for puzzle " << puzzle.id << std::endl;
    }
    
    std::this_thread::sleep_for(std::chrono::seconds(2));

    runner.run(start_key, solution_found, total_checked);
    auto report_time = std::chrono::high_resolution_clock::now();
    auto checkpoint_time = report_time;
    double elapsed_total = 0;

    while(!solution_found) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (solution_found) break;

        auto now = std::chrono::high_resolution_clock::now();
        elapsed_total = std::chrono::duration<double>(now - report_time).count();
        
        unsigned __int128 current_total = total_checked.load();
        double mkeys_s = (elapsed_total > 0) ? ((double)current_total / elapsed_total) / 1000000.0 : 0.0;
        
        sink.report(puzzle, runner.get_num_threads(), mkeys_s, current_total, elapsed_total);

        if(std::chrono::duration<double>(now - checkpoint_time).count() > 30.0) {
            unsigned __int128 last_key_checked = start_key + total_checked.load() - (start_key == puzzle.start_key ? 0 : start_key - puzzle.start_key);
            if (last_key_checked > start_key) {
                checkpoint.save(last_key_checked);
                std::cout << "\n[Checkpoint saved at key: " << u128_to_hex(last_key_checked) << "]" << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            checkpoint_time = now;
        }
    }

    runner.wait_all();
    std::cout << "\nCyclone has stopped." << std::endl;
}
