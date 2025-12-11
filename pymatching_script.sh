# Run pymatching executable to decode detection_events

for i in {3,5,7,9,11,13}; do
    ./pymatching predict --dem "simulation_data/surface_code_d${i}_c${i}_stim.dem" --in "simulation_data/detection_events_d${i}_shots_10000.b8" --in_format b8 --out "simulation_data/predicted_obs_flips_d${i}.01" --out_format 01
done
