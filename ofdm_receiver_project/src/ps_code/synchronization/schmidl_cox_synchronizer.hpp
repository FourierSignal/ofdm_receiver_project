

#include <vector>

#include "frame_start_detector.hpp"

#include "cfo_compensator.hpp"

#pragma once

class SchmidlCoxSynchronizer {
public:
    SchmidlCoxSynchronizer(int fft_size, int cp_length);
    std::vector<std::complex<float>> process(const std::vector<std::complex<float>>& input_block);

private:

    int fft_size;
    int cp_length;

    FrameStartDetector frame_start_detector;
    CFOCompensator cfo_compensator;
};

