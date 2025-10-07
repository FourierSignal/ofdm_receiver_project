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
private:
    YAML::Node config;
};

