
#pragma once
#include <vector>
#include <complex>

class FrameStartDetector {
public:
    FrameStartDetector(int fft_size, int cp_length);
    bool detectFrameStart(const std::vector<std::complex<float>>& samples);

    float getCoarseCFO() const;  // Output CFO estimate for CFOCompensator
private:
    void autoCorrelate(const std::vector<std::complex<float>>& samples);
    void plateauDetect();

    bool frame_start_detected;
    float coarse_cfo;

// Are these needed here ??
    //int fft_size;
    //int cp_length;

};

