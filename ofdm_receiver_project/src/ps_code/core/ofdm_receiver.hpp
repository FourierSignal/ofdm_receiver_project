
#pragma once




#include <vector>
#include <complex>
#include <memory>
#include "schmidl_cox_synchronizer.hpp"
#include "equalizer.hpp"
#include "constellation_decoder.hpp"


#define USE_C_API_BRIDGE 1

class OfdmReceiver {
public:
    OfdmReceiver(int fft_size, int cp_len);
    ~OfdmReceiver();

    void process_block(std::vector<std::complex<float>>& rx_block);


private:
    void receiver_setup();

    int fft_size;
    int cp_len;
    void* dsp_context; // Pointer to DSP context in C

    // Persistent processing modules
    std::unique_ptr<SchmidlCoxSynchronizer> synchronizer;
    //std::unique_ptr<Equalizer> equalizer;
    std::unique_ptr<ConstellationDecoder> decoder;
};

