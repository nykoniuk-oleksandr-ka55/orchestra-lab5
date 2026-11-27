#include "performance.h"
#include "musician.h"
#include "group.h"
#include <utility>
#include <vector>

void Performance::SetFeeStrategy(std::shared_ptr<FeeStrategy> strategy) {
    if (strategy) { fee_strategy = std::move(strategy); }
}

std::string Performance::GetFeeStrategyName() const {
    return fee_strategy->GetName();
}

// Контекст стратегії: сам не рахує, а делегує обраному алгоритму.
double Performance::CalculateTotalFee() const {
    return fee_strategy->CalculateFee(selection);
}

double Performance::CalculateWindPercent() const {
    if (selection.empty()) { return 0.0; }
    int total_wind = 0;
    int total_people = 0;
    for (const auto& i : selection) {
        if (i->GetGroup() == Group::kWind) {
            ++total_wind;
        }
        ++total_people;
    }
    return (static_cast<double>(total_wind) / total_people) * 100.0;
}

std::string Performance::GetDate() const {
    return performance_date;
}


