#include "poisson_model.hpp"

std::vector<Packet> PoissonModel::generate(double simulation_time){
    std::vector<Packet> packets;

    std::mt19937 rng(std::random_device{}());
    std::exponential_distribution<double> dist_interval(1.0 / lambda_);
    std::exponential_distribution<double> dist_packet_size(1.0 / mean_size_);

    double t = 0.0;
    while(true){
        t += dist_interval(rng);

        if(t >= simulation_time) break;

        double size = dist_packet_size(rng);
        size_t packet_size = (size >= 1) ? static_cast<size_t>(size) : 1; 

        Packet packet = {t, packet_size};
        packets.push_back(packet);
    }

    return packets;
}   