#ifndef STOCK_HPP
#define STOCK_HPP

#include <vector>
#include <memory>
#include "function_thread.hpp"


class Employee {
protected:
    std::string name;
    int id;

public:
    Employee(const std::string& n, int i) : name(n), id(i) {}
    // abstrait
    virtual ~Employee() = default;

    virtual double calculateBonus() const = 0;
    std::string getName() const { return name; }
    int getId() const { return id; }
};

class Trader : public Employee {
private:
    // unique_ptr car un Trader possède **exclusivement** son portefeuille
    std::unique_ptr<std::vector<double>> portfolioValues;

public:
    Trader(const std::string& n, int i, const std::vector<double>& pv)
        : Employee(n, i), 
          portfolioValues(std::make_unique<std::vector<double>>(pv)) {} // constructeur

    double calculateBonus() const override {
        double sum = 0;
        for (double v : *portfolioValues) sum += v; // déréférencer unique_ptr
        return sum * 0.01;
    }

    const std::vector<double>& getPortfolio() const { return *portfolioValues; }
};



class Manager : public Employee {
private:
    std::vector<std::weak_ptr<Employee>> team; 

public:
    Manager(const std::string& n, int i) : Employee(n,i) {}

    void addTeamMember(std::shared_ptr<Employee> e) {
        team.push_back(e); 
    }

    double calculateBonus() const override {

        double bonus = 0;
        for (auto& w : team) {
            if (auto spt = w.lock()) { // convertir weak_ptr -> shared_ptr
                bonus += 500;
            }
        }
        return bonus;
    }
};


class OptionCalculator {
private:
    FunctionThread<double> ft;

public:
    std::vector<double> calculateOptions(const std::vector<double>& options, int numThreads = 4) {
        return ft.process_inplace(options, numThreads);
    }
};

#endif // STOCK_HPP
