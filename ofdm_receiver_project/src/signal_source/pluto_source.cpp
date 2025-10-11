// TODO: Implement PlutoSource.cpp


#include "pluto_source.hpp"
#include <iostream>

PlutoSource::PlutoSource(const std::string& uri)
    : uri_(uri), iio_dev_(nullptr) {}

PlutoSource::~PlutoSource() {
    // Clean up resources if necessary
    // std::string, std::unique_ptr → automatically cleaned up.
}

bool PlutoSource::init() {
    try {
        iio_dev_ = std::make_unique<IIOWrapper>(uri_);
        if (!iio_dev_->init()) {
            std::cerr << "[PlutoSource] Failed to open IIO device at " << uri_ << "\n";
            return false;
        }
        std::cout << "[PlutoSource] Device initialized at " << uri_ << "\n";
        return true;
    } catch (const std::exception& e) {
        std::cerr << "[PlutoSource] Exception: " << e.what() << "\n";
        return false;
    }
}

bool PlutoSource::stream_rx(std::vector<std::complex<float>>& buffer) {
    
    if (!iio_dev_) {
        std::cerr << "[PlutoSource] IIO device not initialized\n";
        return false;
    }

    ssize_t num_samples = iio_dev_->stream_rx(buffer.data(), buffer.size());
    if (num_samples <= 0) {
        std::cerr << "[PlutoSource] No samples read.\n";
        return false;
    }
    // Optional: Normalize or scale samples here
    return true;
}
