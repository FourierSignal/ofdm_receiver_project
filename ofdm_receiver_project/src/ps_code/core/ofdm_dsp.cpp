#include <iostream>

#include "ofdm_dsp.hpp"
#include "schmidl_cox_synchronizer.hpp"
#include "equalizer.hpp"
#include "constellation_decoder.hpp"
#include "config_manager.hpp"


/*  

dsp_context_t ctx_ is the crucial object here which holds the persistant state and exported c functions 

C++ modules, c modules ,or hardware modules inside ctx_ are intended to be accessed via 
C API functions (extern "C") like ofdm_dsp_process() in ofdm_dsp.cpp. 
ctx_ is essentially a bridge to C / external layers like firmware or hardware.






a temporary OfdmDsp dsp is created on stack just to use OfdmDsp's orchestration logic : process() 

But if you’re running a C++ application, then it’s better to keep a persistent OfdmDsp instance

Example code: in that case 
extern "C" dsp_context_t* ofdm_dsp_create(int fft_size, int cp_len) {
    return reinterpret_cast<dsp_context_t*>(new OfdmDsp(fft_size, cp_len));
}






*/





/**
 * @brief Constructor — initializes DSP context and modules.
 */
OfdmDsp::OfdmDsp(int fft_size, int cp_length)
    : fft_size_(fft_size), cp_length_(cp_length)
{
    setup_dsp_context();
}

/**
 * @brief Destructor
 */
OfdmDsp::~OfdmDsp() {
    // smart pointers handle cleanup
}






/**
 * @brief Setup DSP context with modules and configuration flags.
 */



void OfdmDsp::setup_dsp_context() {
    

    ConfigManager config("config/config.yml");

/*
    ctx_.synchronizer = std::make_unique<SchmidlCoxSynchronizer>(fft_size_, cp_length_);
    ctx_.equalizer    = std::make_unique<Equalizer>(fft_size_);
    ctx_.decoder      = std::make_unique<ConstellationDecoder>();

    ctx_.c_sync_func      = &c_schmidl_cox_sync;
    ctx_.c_equalizer_func = &c_equalize;
    ctx_.c_decoder_func   = &c_decode;
*/
    
    ctx_.sync_hw_backend = config.isHardwareBackend("synchronizer");
    ctx_.sync_cpp_module = config.isCppModule("synchronizer");

    ctx_.equalizer_hw_backend = config.isHardwareBackend("equalizer");
    ctx_.equalizer_cpp_module = config.isCppModule("equalizer");

    ctx_.decoder_hw_backend = config.isHardwareBackend("decoder");
    ctx_.decoder_cpp_module = config.isCppModule("decoder");

#if DEBUG_DSP_CONTEXT
    std::cout << "[OfdmDsp] DSP context initialized:\n"
              << "  Synchronizer: backend=" << (ctx_.sync_hw_backend ? "hardware" : "software")
              << " module=" << (ctx_.sync_cpp_module ? "cpp" : "c") << "\n"
              << "  Equalizer:    backend=" << (ctx_.equalizer_hw_backend ? "hardware" : "software")
              << " module=" << (ctx_.equalizer_cpp_module ? "cpp" : "c") << "\n"
              << "  Decoder:      backend=" << (ctx_.decoder_hw_backend ? "hardware" : "software")
              << " module=" << (ctx_.decoder_cpp_module ? "cpp" : "c") << "\n";
#endif
}

/**
 * @brief Main DSP pipeline
 */
std::vector<std::complex<float>> OfdmDsp::process(const std::vector<std::complex<float>>& rx_block) {
    std::vector<std::complex<float>> out_block = rx_block;
    
    // -------------------------
    // Synchronization Stage
    // -------------------------
    if (ctx_.sync_hw_backend) {
        // TODO: Implement hardware synchronizer
    }
    else if (!ctx_.sync_cpp_module) {  // C module
        std::vector<float> re(out_block.size()), im(out_block.size());
        for (size_t i = 0; i < out_block.size(); ++i) {
            re[i] = out_block[i].real();
            im[i] = out_block[i].imag();
        }
        ctx_.c_sync_func(re.data(), im.data(), static_cast<int>(out_block.size()), 
                         re.data(), im.data());
        for (size_t i = 0; i < out_block.size(); ++i) {
            out_block[i] = std::complex<float>(re[i], im[i]);
        }
    }
    else {  // C++ module
        out_block = ctx_.synchronizer->process(out_block);
    }
    
    // -------------------------
    // Equalization Stage
    // -------------------------
    if (ctx_.equalizer_hw_backend) {
        // TODO: Implement hardware equalizer
    }
    else if (!ctx_.equalizer_cpp_module) {  // C module
        std::vector<float> re(out_block.size()), im(out_block.size());
        for (size_t i = 0; i < out_block.size(); ++i) {
            re[i] = out_block[i].real();
            im[i] = out_block[i].imag();
        }
        ctx_.c_equalizer_func(re.data(), im.data(), static_cast<int>(out_block.size()),
                              re.data(), im.data(), re.data(), im.data());
        for (size_t i = 0; i < out_block.size(); ++i) {
            out_block[i] = std::complex<float>(re[i], im[i]);
        }
    }
    else {  // C++ module
        out_block = ctx_.equalizer->process(out_block);
    }
    
    // -------------------------
    // Decoding Stage
    // -------------------------

/*
    if (ctx_.decoder_hw_backend) {
        // TODO: Implement hardware decoder
    }
    else if (!ctx_.decoder_cpp_module) {  // C module
        std::vector<int> symbols(out_block.size());
        for (size_t i = 0; i < out_block.size(); ++i) {
            symbols[i] = (out_block[i].real() > 0) ? 1 : 0; // placeholder decision
        }
        std::vector<char> decoded(256);
        ctx_.c_decoder_func(symbols.data(), static_cast<int>(symbols.size()), 
                           decoded.data());
    }
    else {  // C++ module
        out_block = ctx_.decoder->process(out_block);
    }
    
*/
    return out_block;
}


#include <map>
#include <mutex>

static std::map<dsp_context_t*, OfdmDsp*> ctx_map;
static std::mutex map_mutex;

/**
 * @brief C API: init DSP context
 */
extern "C" dsp_context_t* ofdm_dsp_init(int fft_size, int cp_len) {
    auto* dsp = new OfdmDsp(fft_size, cp_len);

    dsp_context_t* ctx = dsp->context();


    // Store mapping for later C API calls
    std::lock_guard<std::mutex> lock(map_mutex);
    ctx_map[ctx] = dsp;

    // but this is c code and exposed as c symbols. 
    // so let us avoid returning entire object . ctx is our main interest.
    return ctx;
}

/**
 * @brief C API: process a block of data using the DSP context
 */
extern "C" void ofdm_dsp_process(dsp_context_t* ctx, std::complex<float>* data, size_t n) {
    if (!ctx) return;

    OfdmDsp* dsp = nullptr;
    {
        std::lock_guard<std::mutex> lock(map_mutex);
        auto map_iter = ctx_map.find(ctx);
        if (map_iter != ctx_map.end()) dsp = map_iter->second;
    }
    if (!dsp) return; // context not found

    //Wraps the raw C array (data) into a C++ STL vector for easier manipulation.
    std::vector<std::complex<float>> block(data, data + n);

    
    std::vector<std::complex<float>> out_block = dsp->process(block);
    for (size_t i = 0; i < n; i++) {
        data[i] = out_block[i];
    }
}

/**
 * @brief C API: cleanup DSP context
 */
extern "C" 
void ofdm_dsp_destroy(dsp_context_t* ctx) {
        if (!ctx) return;

    std::lock_guard<std::mutex> lock(map_mutex);
    auto map_iter = ctx_map.find(ctx);
    if (map_iter != ctx_map.end()) {
        delete map_iter->second;        // Delete permanent OfdmDsp object
        ctx_map.erase(map_iter);
    }
}

