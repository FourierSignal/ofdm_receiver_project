
#include "file_source.hpp"
#include <iostream>
#include <stdexcept>

FileSource::FileSource(const std::string& filename)
    : file(filename, std::ios::binary)
{
    if (!file.is_open()) {
        throw std::runtime_error("[FileSource] Failed to open file: " + filename);
    }
}

FileSource::~FileSource() {
    if (file.is_open()) {
        file.close();
    }
}

bool FileSource::init() {
    if (!file.is_open()) {
        std::cerr << "[FileSource] File is not open\n";
        return false;
    }
    return true;
}

bool FileSource::stream_rx(std::vector<std::complex<float>>& buffer) {
    if (!file.is_open()) {
        std::cerr << "[FileSource] File is not open for reading\n";
        return false;
    }

    // Clear errors before read
    file.clear();

    file.read(reinterpret_cast<char*>(buffer.data()), buffer.size() * sizeof(std::complex<float>));

    if (file.bad()) {
        std::cerr << "[FileSource] I/O error while reading file\n";
        return false;
    }

    if (file.fail() && !file.eof()) {
        std::cerr << "[FileSource] Read failed (not EOF)\n";
        return false;
    }

    // Return false when no data read
    if (file.gcount() == 0) {
        return false;
    }

    return true;
}

