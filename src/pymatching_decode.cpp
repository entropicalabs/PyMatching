#include <fstream>
#include <iostream>
#include <vector>

#include "pymatching/fill_match.h"
#include "pymatching/sparse_blossom/driver/mwpm_decoding.h"
#include "pymatching/sparse_blossom/driver/user_graph.h"
#include "pymatching/sparse_blossom/matcher/mwpm.h"

// int corrections_to_logical_flip(
//     std::vector<int64_t, int64_t> &flipped_edges,
//     Detector2StabTime detector_vs_stab_map,
//     StabTouchingZlog stab_touching_zlog)
// {
//     std::vector<std::tuple<int, int, int>> flipped_stabs_edge;
//     int n_log_flips = 0;
//     for (size_t i = 0; i < flipped_edges.size(); i++)
//     {
//         std::pair<int64_t, int64_t> edge = flipped_edges[i];
//         if (flip_idx == 1)
//         {
//             for (const int &detector : edge)
//             {
//                 for (const auto &stab_time : detector_vs_stab_map[detector])
//                 {
//                     flipped_stabs_edge.push_back(stab_time.first);
//                     // printf("(%d, %d, %d), ", std::get<0>(stab_pair.first), std::get<1>(stab_pair.first),
//                     // std::get<2>(stab_pair.first));
//                 }
//             }
//             if (flipped_stabs_edge.size() == 1 &&
//                 (flipped_stabs_edge[0] == stab_touching_zlog[0] || flipped_stabs_edge[0] == stab_touching_zlog[1]))
//             {
//                 n_log_flips += 1;
//             }
//         }
//     }
//     return n_log_flips % 2;
// }

int main() {
    stim::RaiiFile dem("surface_code_dem_single_window.dem", "rb");
    stim::DetectorErrorModel stim_dem = stim::DetectorErrorModel::from_file(dem.f);

    pm::Mwpm mwpm = pm::detector_error_model_to_mwpm(stim_dem, pm::NUM_DISTINCT_WEIGHTS, true, false);

    std::vector<uint64_t> detection_events = {1, 2, 7};
    // print the dem to verify correct reading
    // stim::print_detector_error_model(std::cout, stim_dem, 4);

    // store the flipped edges solution here
    std::vector<int64_t> edges;
    // call the decoder
    pm::decode_detection_events_to_edges(mwpm, detection_events, edges);

    // process 1D array of edges to an array of pairs of edges represented by i,i+1 in the original array
    std::vector<std::pair<int64_t, int64_t>> paired_edges;
    for (size_t i = 0; i < edges.size(); i += 2) {
        paired_edges.emplace_back(edges[i], edges[i + 1]);
    }
    std::cout << "Flipped edges: ";
    for (const auto& edge_pair : paired_edges) {
        std::cout << "(" << edge_pair.first << ", " << edge_pair.second << "), ";
    }
    std::cout << std::endl;
    return 0;
}