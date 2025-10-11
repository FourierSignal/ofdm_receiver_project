// TODO: Declare Equalization class
#pragma once

#include <vector>
#include <complex>

class Equalizer {
public:
    Equalizer(int fft_size);
    ~Equalizer();

    std::vector<std::complex<float>> process(const std::vector<std::complex<float>>& input_block);

private:
    int fft_size;
    std::vector<std::complex<float>> channel_estimate; // Placeholder for equalizer coefficients

    void estimate_channel(const std::vector<std::complex<float>>& input_block);
};
