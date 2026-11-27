#ifndef ORCHESTRA_FEE_STRATEGY_H
#define ORCHESTRA_FEE_STRATEGY_H

#include <memory>
#include <string>
#include <vector>

class Musician;

// Патерн "Стратегія".
// Strategy - спільний інтерфейс алгоритмів розрахунку гонорару виступу.
class FeeStrategy {
 public:
  virtual ~FeeStrategy() = default;

  virtual double CalculateFee(
      const std::vector<std::shared_ptr<Musician>>& selection) const = 0;

  virtual std::string GetName() const = 0;
};

// Стратегія: ConcreteStrategy.
// Звичайний концерт: сума гонорарів без змін.
class RegularFeeStrategy : public FeeStrategy {
 public:
  double CalculateFee(
      const std::vector<std::shared_ptr<Musician>>& selection) const override;
  std::string GetName() const override;
};

// Стратегія: ConcreteStrategy.
// Святковий концерт: надбавка 50 відсотків до кожного гонорару.
class HolidayFeeStrategy : public FeeStrategy {
 public:
  static constexpr double kHolidayRate = 1.5;

  double CalculateFee(
      const std::vector<std::shared_ptr<Musician>>& selection) const override;
  std::string GetName() const override;
};

// Стратегія: ConcreteStrategy.
// Благодійний концерт: запрошені музиканти отримують половину гонорару.
class CharityFeeStrategy : public FeeStrategy {
 public:
  static constexpr double kInvitedShare = 0.5;

  double CalculateFee(
      const std::vector<std::shared_ptr<Musician>>& selection) const override;
  std::string GetName() const override;
};

#endif  // ORCHESTRA_FEE_STRATEGY_H
