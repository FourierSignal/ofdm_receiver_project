#ifndef IIO_WRAPPER_H
#define IIO_WRAPPER_H 

#include <vector>
#include <complex>
#include <string>
#include <complex>
#include <iio.h>

class IIOWrapper {
public:
    IIOWrapper(const std::string& uri);   // constructor takes device URI
    ~IIOWrapper();                        // destructor cleans up

    bool init();                          // create context, configure device
    bool stream_rx(std::complex<float>* buffer, size_t len); // receive samples

private:
    std::string uri;
    struct iio_context* ctx;              // handle to IIO context
    struct iio_buffer* rx_buffer;         // RX buffer
};


#endif