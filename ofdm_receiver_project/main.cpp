#include <iostream>
#include <thread>
#include <memory>
#include "input_source_factory.hpp"
#include "pluto_source.hpp"
#include "file_source.hpp"
#include "ofdm_receiver.hpp"
#include "config_manager.hpp"



//using namespace std;

int main(int argc, char* argv[]) {


    ConfigManager config("config/config.yml");

    std::cout << "FFT size: " << config.getFFTSize() << std::endl;
    std::cout << "CP length: " << config.getCPLength() << std::endl;
    std::cout << "Channel type: " << config.getChannelType() << std::endl;
    std::cout << "Channel SNR: " << config.getChannelSNR() << std::endl;

    std::cout << "input_source: " << config.getInputSource() << std::endl;
    std::cout << "file_path: " << config.getFilePath() << std::endl;


    auto source = InputSource::create(config);


    if (!source->init()) {
        std::cerr << "Source init failed\n";
        return -1;
    }


    OfdmReceiver receiver(config.getFFTSize(), config.getCPLength());


    std::thread rx_thread([&]() {

        std::cout << "Thread spawned\n";
        
        //vector of complex floats to hold block of rx samples
        std::vector<std::complex<float>> rx_block(config.getFFTSize() + config.getCPLength()); 
        
        while (source->stream_rx(rx_block)) {
            receiver.process_block(rx_block);
        }
    });

    rx_thread.join();
    return 0;
}






