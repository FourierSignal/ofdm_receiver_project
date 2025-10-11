#pragma once
#include <vector>
#include <complex>

class CFOCompensator {
public:
    CFOCompensator(int fft_size, int cp_length);
    std::vector<std::complex<float>> compensate(const std::vector<std::complex<float>>& samples, float cfo);

private:
    float estimateCFO(const std::vector<std::complex<float>>& samples);
    std::vector<std::complex<float>> applyCFOCompensation(const std::vector<std::complex<float>>& samples, float cfo);

    // Are these needed here ??
    //int fft_size;
    //int cp_length;
};

