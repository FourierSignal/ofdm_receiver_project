
#include <iostream>
#include "ofdm_receiver.hpp"
#include "ofdm_dsp.hpp"

//OfdmReceiver → a controller/orchestrator that configures the processing chain.
//ofdm_dsp.c → processing chain implementation


#if 0

OfdmReceiver::OfdmReceiver(int fft_size, int cp_len)
    : fft_size(fft_size), cp_len(cp_len) {
    receiver_setup(); // Automatically call setup during creation
}

OfdmReceiver::~OfdmReceiver() = default;

void OfdmReceiver::receiver_setup() {
    synchronizer = std::make_unique<SchmidlCoxSynchronizer>(fft_size, cp_len);
    //equalizer = std::make_unique<Equalizer>(fft_size);
    decoder = std::make_unique<ConstellationDecoder>();

    // Optionally: connect modules logically if needed
    // e.g., synchronizer->setNext(equalizer), equalizer->setNext(decoder)
}

void OfdmReceiver::process_block(std::vector<std::complex<float>>& rx_block) {
    synchronizer->process(rx_block); // Frame detection + CFO compensation
    //equalizer->process(rx_block);    // Channel equalization
    //decoder->process(rx_block);      // Symbol decoding

    // If needed: output or store processed data
}

#endif 


#if 1 

/*

our design:
---------------

High-level orchestration (C++ application): Files: main.cpp, OfdmReceiver.cpp
Runs as a Linux process on ARM or x86. calls DSP functions at block level (process_block)

Low-level orchestration (C-compatible layer) File: ofdm_dsp.cpp
Provides C APIs for integration with:
Wraps a C++ class OfdmDsp which contains a private member dsp_context_t ctx_
and a member function process() to run all DSP modules (synchronizer, equalizer, decoder)

here ctx_ is the crucial structure  which contains 
1) the state of reciver module persistent over reciver life time 
2) provides C APIs ( in ofdm_sdp.cpp) for calling either C++/C/RTL modules
3) config based flags to decide type of module.

by calling C APIs provided in ofdm_dsp.cpp , 
we can move orchestration control from ofdm_reciver object  to ofdm_dsp object.
(infact to the object ctx_, ofdm_dsp is dummy. It only provides process() which archestrates the reciver)

why can't this archestration done from member function process_block in OfdmReceiver ??
create an object OfdmDsp in the heap during ofdm_reciver construction and calling C APIs from OfdmDsp
from process_block call OfdmDsp::process

but this is avoided because 


Flexibility and reusability:
If you embed orchestration in OfdmReceiver, you tie the decision logic to this class.
By having OfdmDsp handle it: You can reuse OfdmDsp in other contexts, e.g., firmware C API, hardware integration, or test harnesses.

this is more like 


Separation of concerns:
-----------------------------
OfdmReceiver’s responsibility: set up and manage the OFDM reception pipeline.
OfdmDsp’s responsibility: manage DSP module orchestration and backend selection.
Keeping orchestration inside OfdmDsp avoids mixing module selection logic with receiver logic,



Design with extern "C" and dsp_context_t (C API):
-----------------------------------------------------
+-------------------+
|   Firmware / C    |
|   (or C caller)   |
+--------+----------+
         |
         | Calls C API:
         |  ofdm_dsp_init()
         |  ofdm_dsp_process()
         v
+-------------------+
|    C API layer    |  <- extern "C"
|  (ofdm_dsp.cpp)   |
+-------------------+
         |
         | Holds pointer to
         | C++ DSP modules via ctx_
         v
+-------------------+
|     OfdmDsp       |
| - synchronizer    |
| - equalizer       |
| - decoder         |
+-------------------+

C code cannot call C++ directly.

dsp_context_t* ctx is the bridge.

DSP modules can be C, C++, or hardware stubs.

Flexible for mixed-language or hardware integration.




Pure C++ approach: OfdmReceiver owns OfdmDsp
------------------------------------------------
+-------------------+
|  OfdmReceiver     |
|  (C++ process)    |
+--------+----------+
         |
         | Calls directly:
         | dsp_->process(rx_block)
         v
+-------------------+
|    OfdmDsp        |
|  (C++ object)     |
|  - ctx_           |
|    - synchronizer |
|    - equalizer    |
|    - decoder      |
+-------------------+

No extern "C" needed. - no C API exposure.

All DSP modules are C++ objects.

Switching between C++, hardware, or C modules can be done internally using flags in ctx_.

Simpler and cleaner for software-only or Linux process.



##############################################

OfdmReceiver doesn’t need C API — it can call the modules directly.

Firmware doesn’t need the full C++ object.
The C API is just a bridge for non-C++ callers (firmware, bare-metal, etc.).
The same ctx_ is shared, so module state is preserved and consistent across all access paths.


can we have both approches exist in the design simultaneously?
if both exist , is one  approach redundant ??
can they simultaneously exist ??

################################################################################################

*/



OfdmReceiver::OfdmReceiver(int fft_size, int cp_len)
    : fft_size(fft_size), cp_len(cp_len) {
#ifdef USE_C_API_BRIDGE
    dsp_context = ofdm_dsp_init(fft_size, cp_len);
#endif
}

OfdmReceiver::~OfdmReceiver() {
    //ofdm_dsp_cleanup(static_cast<dsp_context_t*>(dsp_context));
}

void OfdmReceiver::process_block(std::vector<std::complex<float>>& rx_block) {


#ifdef USE_C_API_BRIDGE
    ofdm_dsp_process(static_cast<dsp_context_t*>(dsp_context), rx_block.data(),fft_size+cp_len);
#else
    //std::cout << "data";
    //std::cout << "data" << rx_block.data();
    //std::cout << "First sample = " << rx_block[0] << std::endl;
    //std::cout << "rx_block size = " << rx_block.size() << std::endl;


    // First Block is synchronization block
    // It recives samples and does auto correlation of signal .
    // schmidl and cox algorithm for synchronization
    // generates detect signal and coarse frequency offset(CFO)

    // software Architecture: 
    // i need two modules in this : 
    // Frame start detector module --> auto-correlator , plateu detector,
    // CFO compensator module --> CFO estimator , CFO compensator .
    // CFO module may use intermediate signals of FrameStart detctor module.
    // Frame start detector outputs - frame start indicator
    // CFO compensator outputs comensated version of input sample block.
    // synchronization block should be persistant, irrespective of process_block , across multiple blocks

    //schmidlCoxSynchronizer  schimdl_sync(fft_size,cp_len);
    //schimdl_sync.process(rx_block);
#endif
    
}

#endif

