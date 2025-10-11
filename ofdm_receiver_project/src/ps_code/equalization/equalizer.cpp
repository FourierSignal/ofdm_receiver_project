#include "equalizer.hpp"
#include <iostream>

Equalizer::Equalizer(int fft_size)
    : fft_size(fft_size) {
    std::cout << "Equalizer created with FFT size: " << fft_size << std::endl;

    // Initialize channel estimate with dummy values
    channel_estimate.resize(fft_size, std::complex<float>(1.0f, 0.0f));
}

Equalizer::~Equalizer() {
    std::cout << "Equalizer destroyed" << std::endl;
}

std::vector<std::complex<float>> Equalizer::process(const std::vector<std::complex<float>>& input_block) {
    // Step 1: Estimate channel
    estimate_channel(input_block);

    // Step 2: Apply equalization (simple placeholder implementation)
    std::vector<std::complex<float>> output_block(input_block.size());

    for (size_t i = 0; i < input_block.size(); ++i) {
        if (i < channel_estimate.size()) {
            output_block[i] = input_block[i] / channel_estimate[i]; // Simple equalization
        } else {
            output_block[i] = input_block[i];
        }
    }

    return output_block;
}

void Equalizer::estimate_channel(const std::vector<std::complex<float>>& input_block) {
    // Placeholder: For now, simply assign 1+0j to each channel estimate
    channel_estimate.assign(fft_size, std::complex<float>(1.0f, 0.0f));

    // In a real implementation:
    // - Use pilot symbols
    // - Compute frequency response estimate
    // - Update channel_estimate accordingly

    std::cout << "Channel estimation done (placeholder)" << std::endl;
}
