#include "uniform_model.hpp"

std::vector<Packet> UniformModel::generate(double simulation_time){
    std::vector<Packet> packets;
    
    for(double t = 0; t < simulation_time; t += interval_){
        Packet packet = {t, size_};
        packets.push_back(packet);
    }

    return packets;
}