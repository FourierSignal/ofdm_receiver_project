// TODO: Declare PlutoSource class
#pragma once

#include "input_source_factory.hpp"
#include "iio_wrapper.hpp"

#include <memory>


class PlutoSource : public InputSource {
public:
    PlutoSource(const std::string& uri);
    ~PlutoSource();
    bool init() override ;
    bool stream_rx(std::vector<std::complex<float>>& buffer) override;
private:
    //IIOWrapper iio;
    std::string uri_;
    std::unique_ptr<IIOWrapper> iio_dev_;
};


