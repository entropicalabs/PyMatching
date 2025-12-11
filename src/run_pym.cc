/* Example run for pymatching using CPP interface */

#include <fstream>
#include <iostream>
#include <stim.h>
#include <vector>

#include "pymatching/sparse_blossom/driver/user_graph.h"

int main() {
    // Open file using stim's RAII file wrapper defined in stim.io.raii_file.h
    stim::RaiiFile dem("surface_code_d3_c3_stim.dem", "rb");
    stim::DetectorErrorModel stim_dem = stim::DetectorErrorModel::from_file(dem.f);

    // pm::UserGraph graph = pm::detector_error_model_to_user_graph(stim_dem, false);

    // auto detection_events = std::vector<size_t>{0, 2};

    // pm::MatchingResult result =
    // pm::decode_detection_events_for_up_to_64_observables(graph.get_mwpm(), detection_events, false);
    printf("Hello, PyMatching!\n");
    return 0;
}