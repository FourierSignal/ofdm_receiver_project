#include "frame_start_detector.hpp"
#include <iostream>


FrameStartDetector::FrameStartDetector(int fft_size, int cp_length)
    : frame_start_detected(false), coarse_cfo(0.0f) {
    std::cout << "FrameStartDetector created with FFT size: " 
              << fft_size << " and CP length: " << cp_length << std::endl;

    // You can store fft_size, cp_length if needed later
}

bool FrameStartDetector::detectFrameStart(const std::vector<std::complex<float>>& samples) {
    std::cout << "FrameStartDetector::detectFrameStart called with "
              << samples.size() << " samples" << std::endl;

    // Step 1 — Perform auto-correlation
    autoCorrelate(samples);

    // Step 2 — Detect plateau
    plateauDetect();

    // For now: placeholder — just return false
    return frame_start_detected;
}

float FrameStartDetector::getCoarseCFO() const {
    return coarse_cfo;
}

void FrameStartDetector::autoCorrelate(const std::vector<std::complex<float>>& samples) {
    std::cout << "FrameStartDetector::autoCorrelate called with "
              << samples.size() << " samples" << std::endl;

    // TODO: Implement auto-correlation logic for Schmidl–Cox algorithm
    coarse_cfo = 0.0f; // Placeholder
}

void FrameStartDetector::plateauDetect() {
    std::cout << "FrameStartDetector::plateauDetect called" << std::endl;

    // TODO: Implement plateau detection
    frame_start_detected = false; // Placeholder
}
