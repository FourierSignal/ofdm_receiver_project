#include <iostream>
#include <thread>
#include <memory>

#include "InputSourceFactory.hpp"
#include "PlutoSource.hpp"
#include "FileSource.hpp"
#include "OFDMReceiver.hpp"
#include "ConfigManager.hpp"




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
        std::vector<std::complex<float>> rx_block(config.getFFTSize() + config.getCPLength());
        while (source->stream_rx(rx_block)) {
            receiver.process_block(rx_block);
        }
    });

    rx_thread.join();
    return 0;
}

