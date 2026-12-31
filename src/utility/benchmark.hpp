#pragma once
#include <chrono>
#include "utils.hpp"

// Domain struct

struct Benchmark {

    public:

        static void  start(std::string benchmarkName);
        static void  stop();

    private:

        static std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
};