
#pragma once


#include <vector>
#include <complex>

class OfdmReceiver {
public:
    OfdmReceiver(int fft_size, int cp_len);
    ~OfdmReceiver();

    void process_block(std::vector<std::complex<float>>& rx_block);

private:
    int fft_size;
    int cp_len;
    void* dsp_context; // Pointer to DSP context in C
};


