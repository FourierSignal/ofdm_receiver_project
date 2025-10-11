// TODO: Declare ConfigManager class
#pragma once

#include <string>
#include <yaml-cpp/yaml.h>

class ConfigManager {
public:
    ConfigManager(const std::string& filename);
    int getFFTSize() const;
    int getCPLength() const;
    std::string getChannelType() const;
    double getChannelSNR() const;
    std::string getInputSource() const;
    std::string getFilePath() const;
    
    // Per-module configuration queries
    bool isHardwareBackend(const std::string& module) const;
    bool isCppModule(const std::string& module) const;
    
private:
    YAML::Node config;
};

