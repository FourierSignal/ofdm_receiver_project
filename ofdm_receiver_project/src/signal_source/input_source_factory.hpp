// TODO: Declare abstract InputSource interface
#pragma once

#include <vector>
#include <complex>
#include <memory> 

#include "config_manager.hpp"

class InputSource {
public:
    virtual ~InputSource() = default;
    virtual bool init() = 0;
    virtual bool stream_rx(std::vector<std::complex<float>>& buffer) = 0;

    // ← Declare the static factory method
    static std::unique_ptr<InputSource> create(const ConfigManager& config);
};


