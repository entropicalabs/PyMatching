#include "pymatching/sparse_blossom/driver/mwpm_decoding.h"
#include "pymatching/sparse_blossom/driver/user_graph.h"
#include "pymatching/sparse_blossom/matcher/mwpm.h"

using Detector2StabTime = std::map<int, std::vector<std::pair<std::tuple<int, int, int>, int>>>;
using Edges = std::vector<std::vector<int>>;
using StabTouchingZlog = std::vector<std::tuple<int, int, int>>;

int corrections_to_logical_flip(
    std::vector<std::pair<int64_t, int64_t>>& flipped_edges,
    Detector2StabTime detector_vs_stab_map,
    StabTouchingZlog stab_touching_zlog) {
    std::vector<std::tuple<int, int, int>> flipped_stabs_edge;
    int n_log_flips = 0;
    for (size_t i = 0; i < flipped_edges.size(); i++) {
        std::pair<int64_t, int64_t> edge = flipped_edges.at(i);

        for (const int& detector : {edge.first, edge.second}) {
            for (const auto& stab_time : detector_vs_stab_map[detector]) {
                flipped_stabs_edge.push_back(stab_time.first);
                // printf("(%d, %d, %d), ", std::get<0>(stab_pair.first), std::get<1>(stab_pair.first),
                // std::get<2>(stab_pair.first));
            }
        }
        if (flipped_stabs_edge.size() == 1 &&
            (flipped_stabs_edge[0] == stab_touching_zlog[0] || flipped_stabs_edge[0] == stab_touching_zlog[1])) {
            n_log_flips += 1;
        }
    }
    printf("Number of logical flips: %d\n", n_log_flips);
    return n_log_flips % 2;
}

int main() {
    stim::RaiiFile dem("surface_code_dem_single_window.dem", "rb");
    stim::DetectorErrorModel stim_dem = stim::DetectorErrorModel::from_file(dem.f);

    pm::Mwpm mwpm = pm::detector_error_model_to_mwpm(stim_dem, pm::NUM_DISTINCT_WEIGHTS, true, false);

    std::vector<int> detection_events = {1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    // create a vector of indices of detection events that are 1
    std::vector<uint64_t> detection_event_indices;
    for (size_t i = 0; i < detection_events.size(); i++) {
        if (detection_events[i] == 1) {
            detection_event_indices.push_back(i);
        }
    }
    // print the dem to verify correct reading
    // stim::print_detector_error_model(std::cout, stim_dem, 4);

    // store the flipped edges solution here
    std::vector<int64_t> edges;
    // call the decoder
    pm::decode_detection_events_to_edges(mwpm, detection_event_indices, edges);

    // process 1D array of edges to an array of pairs of edges represented by i,i+1 in the original array
    std::vector<std::pair<int64_t, int64_t>> paired_edges;
    for (size_t i = 0; i < edges.size(); i += 2) {
        paired_edges.emplace_back(edges[i], edges[i + 1]);
    }
    // std::cout << "Flipped edges: ";
    // for (const auto &edge_pair : paired_edges)
    // {
    //     std::cout << "(" << edge_pair.first << ", " << edge_pair.second << "), ";
    // }
    // std::cout << std::endl;
    int n_log_flips = corrections_to_logical_flip(
        paired_edges,
        {{0, {{{1, 1, 1}, 0}}},  {1, {{{2, 2, 1}, 0}}},  {2, {{{2, 0, 1}, 0}}},  {3, {{{1, 3, 1}, 0}}},
         {4, {{{1, 1, 1}, 1}}},  {5, {{{2, 2, 1}, 1}}},  {6, {{{1, 2, 1}, 0}}},  {7, {{{2, 1, 1}, 0}}},
         {8, {{{0, 1, 1}, 0}}},  {9, {{{3, 2, 1}, 0}}},  {10, {{{2, 0, 1}, 1}}}, {11, {{{1, 3, 1}, 1}}},
         {12, {{{1, 1, 1}, 2}}}, {13, {{{2, 2, 1}, 2}}}, {14, {{{1, 2, 1}, 1}}}, {15, {{{2, 1, 1}, 1}}},
         {16, {{{0, 1, 1}, 1}}}, {17, {{{3, 2, 1}, 1}}}, {18, {{{2, 0, 1}, 2}}}, {19, {{{1, 3, 1}, 2}}}},
        {{1, 1, 1}, {1, 3, 1}});
    return n_log_flips;
}