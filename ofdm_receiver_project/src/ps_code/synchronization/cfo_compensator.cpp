#include "cfo_compensator.hpp"
#include <iostream>
#include <cmath>

CFOCompensator::CFOCompensator(int fft_size, int cp_length) {
    std::cout << "CFOCompensator created with FFT size: "
              << fft_size << " and CP length: " << cp_length << std::endl;

    // You can store fft_size, cp_length if needed later
}

std::vector<std::complex<float>> CFOCompensator::compensate(
    const std::vector<std::complex<float>>& samples,
    float cfo) 
{
    std::cout << "CFOCompensator::compensate called with "
              << samples.size() << " samples and CFO = " << cfo << std::endl;

    // Step 1 — Estimate CFO (placeholder logic)
    float estimatedCFO = estimateCFO(samples);

    // Step 2 — Apply compensation
    return applyCFOCompensation(samples, estimatedCFO + cfo);
}

float CFOCompensator::estimateCFO(const std::vector<std::complex<float>>& samples) {
    std::cout << "CFOCompensator::estimateCFO called" << std::endl;

    // TODO: Implement CFO estimation algorithm
    return 0.0f; // Placeholder: zero CFO
}

std::vector<std::complex<float>> CFOCompensator::applyCFOCompensation(
    const std::vector<std::complex<float>>& samples,
    float cfo) 
{
    std::cout << "CFOCompensator::applyCFOCompensation called with CFO = " << cfo << std::endl;

    std::vector<std::complex<float>> compensated_samples(samples.size());

    // Simple placeholder compensation — multiply each sample by a phase rotation
    for (size_t i = 0; i < samples.size(); i++) {
        float phase = -2.0f * M_PI * cfo * i / samples.size(); // Simple rotation
        std::complex<float> rotation = std::polar(1.0f, phase);
        compensated_samples[i] = samples[i] * rotation;
    }

    return compensated_samples;
}
