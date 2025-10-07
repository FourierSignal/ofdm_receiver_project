
#include <iostream>
#include "OFDMReceiver.hpp"


OfdmReceiver::OfdmReceiver(int fft_size, int cp_len)
    : fft_size(fft_size), cp_len(cp_len) {
    //dsp_context = ofdm_dsp_init(fft_size, cp_len);
}

OfdmReceiver::~OfdmReceiver() {
    //ofdm_dsp_cleanup(static_cast<dsp_context_t*>(dsp_context));
}

void OfdmReceiver::process_block(std::vector<std::complex<float>>& rx_block) {
    //ofdm_dsp_process_block(static_cast<dsp_context_t*>(dsp_context), rx_block.data());

    //std::cout << "data";
    //std::cout << "data" << rx_block.data();
    std::cout << "First sample = " << rx_block[0] << std::endl;

}
