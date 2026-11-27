#ifndef ORCHESTRA_PERFORMANCE_CLASS_H
#define ORCHESTRA_PERFORMANCE_CLASS_H
#include <utility>
#include <vector>
#include <string>
#include <memory>

#include "fee_strategy.h"

class Musician;

// Стратегія: Context - зберігає стратегію і делегує їй розрахунок гонорару.
class Performance {
private:
    std::string performance_date;
    std::vector<std::shared_ptr<Musician>> selection;
    std::shared_ptr<FeeStrategy> fee_strategy;

public:
    Performance(std::string date, const std::vector<std::shared_ptr<Musician>>& select)
    : performance_date(std::move(date)), selection(select),
      fee_strategy(std::make_shared<RegularFeeStrategy>()) {};

    void SetFeeStrategy(std::shared_ptr<FeeStrategy> strategy);

    std::string GetFeeStrategyName() const;

    double CalculateTotalFee() const;

    double CalculateWindPercent() const;

    std::string GetDate() const;
};

#endif //ORCHESTRA_PERFORMANCE_CLASS_H
