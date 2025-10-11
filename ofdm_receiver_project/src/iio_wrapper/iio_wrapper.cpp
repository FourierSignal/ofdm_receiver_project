#include "iio_wrapper.hpp"
#include <iio.h>
#include <iostream>

IIOWrapper::IIOWrapper(const std::string& uri) : uri(uri), ctx(nullptr), rx_buffer(nullptr) {}

IIOWrapper::~IIOWrapper() {
    if (ctx) iio_context_destroy((struct iio_context*)ctx);
}

bool IIOWrapper::init() {
    ctx = iio_create_context_from_uri(uri.c_str());
    if (!ctx) return false;
    // TODO: Setup streaming channel
    return true;
}

bool IIOWrapper::stream_rx(std::complex<float>* buffer, size_t len) {
    // TODO: Read from iio buffer
    return true;
}
