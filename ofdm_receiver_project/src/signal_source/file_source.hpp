// TODO: Declare FileSource class
#pragma once


#include "input_source_factory.hpp"
#include <fstream>
#include <complex>
#include <vector>


class FileSource : public InputSource {
public:
    
    FileSource(const std::string& filename);
    ~FileSource();

    bool init() override ;

    bool stream_rx(std::vector<std::complex<float>>& buffer) override;

private:
    std::ifstream file;
};
