#include "runner.h"
#include <mutex>
#include <iostream>
#include <vector>

std::mutex runner_mutex;

void worker_func(unsigned __int128 start, unsigned __int128 end, const std::vector<uint8_t>& target, std::atomic<bool>& found, std::atomic<unsigned __int128>& counter) {
    Matcher m;
    const size_t batch_size = 1024; // ব্যাচের আকার, এটি পরিবর্তন করে পারফর্মেন্স টিউন করা যায়
    std::vector<unsigned __int128> key_batch;
    key_batch.reserve(batch_size);
    unsigned __int128 found_key = 0;

    for(unsigned __int128 k = start; k < end && !found; ++k) {
        key_batch.push_back(k);
        if (key_batch.size() == batch_size) {
            if(m.check_batch(key_batch, target, found_key)) {
                if(!found.exchange(true)) {
                    std::lock_guard<std::mutex> lock(runner_mutex);
                    std::cout << "\n\n!!! SOLUTION FOUND: " << u128_to_hex(found_key) << " !!!\n\n";
                }
            }
            counter += key_batch.size();
            key_batch.clear();
        }
    }

    // শেষ ব্যাচটি পরীক্ষা করা
    if (!key_batch.empty() && !found) {
        if(m.check_batch(key_batch, target, found_key)) {
            if(!found.exchange(true)) {
                std::lock_guard<std::mutex> lock(runner_mutex);
                std::cout << "\n\n!!! SOLUTION FOUND: " << u128_to_hex(found_key) << " !!!\n\n";
            }
        }
        counter += key_batch.size();
    }
}

// Runner ক্লাসের বাকি অংশ অপরিবর্তিত থাকবে
Runner::Runner(const Puzzle& p, int threads) : puzzle(p), num_threads(threads) {
    this->target_bytes = hex_to_bytes(p.hash160);
}

void Runner::run(unsigned __int128 start_key, std::atomic<bool>& solution_found, std::atomic<unsigned __int128>& total_checked) {
    unsigned __int128 range_size = puzzle.end_key - start_key;
    unsigned __int128 chunk_size = range_size / num_threads;

    for(int i = 0; i < num_threads; ++i) {
        unsigned __int128 s = start_key + (i * chunk_size);
        unsigned __int128 e = (i == num_threads - 1) ? puzzle.end_key : s + chunk_size;
        worker_threads.emplace_back(worker_func, s, e, std::cref(this->target_bytes), std::ref(solution_found), std::ref(total_checked));
    }
}

void Runner::wait_all() {
    for(auto& t : worker_threads) {
        t.join();
    }
}
