#pragma once

#include <memory>
#include <complex>
#include <vector>


#define DEBUG_DSP_CONTEXT 1  // Set to 0 to disable debug output

// Forward declarations for C++ DSP modules
class SchmidlCoxSynchronizer;
class Equalizer;
class ConstellationDecoder;

// Forward declarations for C DSP modules
extern "C" {
    void c_schmidl_cox_sync(const float* in_real, const float* in_imag,
                             int n, float* out_real, float* out_imag);
    void c_equalize(const float* in_real, const float* in_imag,
                     int n, const float* h_real, const float* h_imag,
                     float* out_real, float* out_imag);
    void c_decode(const int* symbols, int n, char* output_text);
}

// Structure holding DSP module states
struct dsp_context_t {
    std::unique_ptr<SchmidlCoxSynchronizer> synchronizer;
    std::unique_ptr<Equalizer>              equalizer;
    std::unique_ptr<ConstellationDecoder>   decoder;

    // Function pointers to C implementations
    void (*c_sync_func)(const float*, const float*, int, float*, float*);
    void (*c_equalizer_func)(const float*, const float*, int,
                              const float*, const float*, float*, float*);
    void (*c_decoder_func)(const int*, int, char*);


    // Config-driven runtime flags
    bool sync_hw_backend;
    bool sync_cpp_module;
    
    bool equalizer_hw_backend;
    bool equalizer_cpp_module;
    
    bool decoder_hw_backend;
    bool decoder_cpp_module;

    
};

class OfdmDsp {
public:
    OfdmDsp(int fft_size, int cp_length);
    ~OfdmDsp();

    std::vector<std::complex<float>> process(const std::vector<std::complex<float>>& rx_block);

    dsp_context_t* context() { dsp_context_t* ctx_ptr = &ctx_; return ctx_ptr; }

private:
    dsp_context_t ctx_;
    int fft_size_;
    int cp_length_;

    void setup_dsp_context();
};

// C API exports
extern "C" {
    dsp_context_t* ofdm_dsp_init(int fft_size, int cp_len);
    void ofdm_dsp_process(dsp_context_t* ctx, std::complex<float>* data, size_t n);
    void ofdm_dsp_cleanup(dsp_context_t* ctx);
}


