#include "stock.hpp"
#include <iostream>
#include <random>
#include <vector>

std::vector<double> generateRandomVector(size_t size, double min, double max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(min, max);
    std::vector<double> vec(size);
    for (auto& val : vec) {
        val = dis(gen);
    }
    return vec;
}

int main() {
    auto trader1 = std::make_shared<Trader>("Wissam", 1, generateRandomVector(50, 0.0, 300.0));
    auto trader2 = std::make_shared<Trader>("Lucas", 2, generateRandomVector(50, 0.0, 300.0));
    Manager mgr("Solene", 3);

    mgr.addTeamMember(trader1);
    mgr.addTeamMember(trader2);

    std::cout << "Trader1 bonus: " << trader1->calculateBonus() << "\n";
    std::cout << "Manager bonus: " << mgr.calculateBonus() << "\n";

    OptionCalculator calc;
    std::vector<double> options = generateRandomVector(50, 0.0, 300.0);
    auto squared = calc.calculateOptions(options, 1);

    for (double v : squared) std::cout << v << " ";
    std::cout << "\n";
}
