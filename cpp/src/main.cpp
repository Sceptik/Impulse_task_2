#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>

#include "traffic_model.hpp"
#include "uniform_model.hpp"
#include "poisson_model.hpp"

struct InputConfig{
    double simulation_time;
    std::string model_name;
    double model_param_1;
    double model_param_2;
};

InputConfig parse_file(const std::string& filename){
    std::ifstream file(filename);

    if(!file.is_open()){
        std::cout << "Не удалось открыть файл!" << "\n";
        exit(1);
    }

    InputConfig cfg;

    file >> cfg.simulation_time;
    file >> cfg.model_name;

    if(!cfg.model_name.empty() && cfg.model_name.back() == ':') cfg.model_name.pop_back();

    file >> cfg.model_param_1;
    file >> cfg.model_param_2;

    if(cfg.model_name != "uniform" && cfg.model_name != "poisson"){
        std::cout << "Ошибка: неизвестная модель '" << cfg.model_name << "'\n";
        exit(1);
    }

    return cfg;

}

void save_csv(std::vector<Packet>& packets, std::string name){
    std::ofstream out("results/" + name + ".csv");
    for(const auto& p : packets) out << p.timestamp << "," << p.packet_size << "\n";

}

int main(int argc, char* argv[]){
    if(argc == 2){
        std::string filename = argv[1];
        if (!std::ifstream(filename).is_open()) filename = "../../" + filename;

        InputConfig cfg = parse_file(filename);
        std::vector<Packet> result;

        if(cfg.model_name == "uniform"){
            UniformModel model(cfg.model_param_1, static_cast<size_t>(cfg.model_param_2));
            result =  model.generate(cfg.simulation_time);
        }
        else if(cfg.model_name == "poisson"){
            PoissonModel model(cfg.model_param_1, cfg.model_param_2);
            result =  model.generate(cfg.simulation_time);
        }


        save_csv(result, cfg.model_name);
        printf("Файл сохранен \n");

    } else {
        printf("Ошибка: Некорректно указаны параметры запуска");
        return 1;
    }
}