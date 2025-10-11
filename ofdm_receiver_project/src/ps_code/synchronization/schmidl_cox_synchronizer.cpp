
#include "schmidl_cox_synchronizer.hpp"
#include <iostream>


SchmidlCoxSynchronizer::SchmidlCoxSynchronizer(int fft_size, int cp_length) 
    : frame_start_detector(fft_size, cp_length), cfo_compensator(fft_size, cp_length) 
{

        //std::cout << "SchmidlCoxSynchronizer created with FFT size: "
        //      << fft_size << " and CP length: " << cp_length << std::endl;

}

std::vector<std::complex<float>>  SchmidlCoxSynchronizer::process(const std::vector<std::complex<float>>& input_block) {

    //std::cout << "SchmidlCoxSynchronizer::process called with block size: "
             // << input_block.size() << std::endl;

return input_block;
}