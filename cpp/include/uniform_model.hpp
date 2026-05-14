#pragma once
#include <vector>

#include "traffic_model.hpp"


class UniformModel{
public:
    UniformModel(double interval_sec, size_t packet_size): interval_(interval_sec), size_(packet_size){}

    std::vector<Packet> generate(double simulation_time);

private:
    size_t size_;
    double interval_;
};