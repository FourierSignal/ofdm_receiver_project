
#include "config_manager.hpp"
#include <iostream>

ConfigManager::ConfigManager(const std::string& filename) {
    try {
        config = YAML::LoadFile(filename);
    } catch (const YAML::Exception &e) {
        std::cerr << "Failed to load config file: " << e.what() << std::endl;
        exit(1);
    }
}

int ConfigManager::getFFTSize() const {
    return config["fft_size"] ? config["fft_size"].as<int>() : 1024;
}

int ConfigManager::getCPLength() const {
    return config["cp_length"] ? config["cp_length"].as<int>() : 72;
}

std::string ConfigManager::getChannelType() const {
    if (config["channel"] && config["channel"]["type"])
        return config["channel"]["type"].as<std::string>();
    return "awgn";  // default
}

double ConfigManager::getChannelSNR() const {
    if (config["channel"] && config["channel"]["snr"])
        return config["channel"]["snr"].as<double>();
    return 30.0;  // default SNR (dB)
}

std::string ConfigManager::getInputSource() const {
    return config["input_source"] ? config["input_source"].as<std::string>() : "file";
}

std::string ConfigManager::getFilePath() const {
    if (!config["file_path"]) {
        std::cerr << "Warning: 'file_path' key missing in configuration file." << std::endl;
        return "";
    }
    return config["file_path"].as<std::string>();
}

bool ConfigManager::isHardwareBackend(const std::string& module) const {
    return config[module]["backend"].as<std::string>() == "hardware";
}

bool ConfigManager::isCppModule(const std::string& module) const {
    return config[module]["module"].as<std::string>() == "cpp";
}