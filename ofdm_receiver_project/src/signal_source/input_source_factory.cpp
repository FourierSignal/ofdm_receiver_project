// TODO: Implement factory for creating InputSource instances

#include "input_source_factory.hpp"
#include "file_source.hpp"
#include "pluto_source.hpp"
#include "config_manager.hpp"


// #include "FPGAInputSource.hpp" // future expansion
#include <memory> 


std::unique_ptr<InputSource> InputSource::create(const ConfigManager& config) {
    std::string source_type = config.getInputSource();
    std::string file_path   = config.getFilePath();
    if (source_type == "file") {
        return std::make_unique<FileSource>(file_path); // Replace with actual file path from config if available
    } else if (source_type == "pluto") {
        return std::make_unique<PlutoSource>(file_path); // Replace with actual URI from config if available
    }
    throw std::runtime_error("Unknown input source type: " + source_type);
}