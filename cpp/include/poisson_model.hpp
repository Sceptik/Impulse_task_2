#pragma once
#include <vector>
#include <random>

#include "traffic_model.hpp"

class PoissonModel{
public:
    PoissonModel(double lambda, double mean_size) : lambda_(lambda), mean_size_(mean_size){}

    std::vector<Packet> generate(double simulation_time);

private:
    double lambda_;
    double mean_size_;
};