#include "fee_strategy.h"

#include "invited_musician.h"
#include "musician.h"

// Визначення статичних констант (потрібні для C++14).
constexpr double HolidayFeeStrategy::kHolidayRate;
constexpr double CharityFeeStrategy::kInvitedShare;

double RegularFeeStrategy::CalculateFee(
    const std::vector<std::shared_ptr<Musician>>& selection) const {
  double total_fee = 0.0;
  for (const auto& musician : selection) {
    if (musician) {
      total_fee += musician->GetFee();
    }
  }
  return total_fee;
}

std::string RegularFeeStrategy::GetName() const { return "звичайний концерт"; }

double HolidayFeeStrategy::CalculateFee(
    const std::vector<std::shared_ptr<Musician>>& selection) const {
  double total_fee = 0.0;
  for (const auto& musician : selection) {
    if (musician) {
      total_fee += musician->GetFee() * kHolidayRate;
    }
  }
  return total_fee;
}

std::string HolidayFeeStrategy::GetName() const {
  return "святковий концерт (надбавка 50%)";
}

double CharityFeeStrategy::CalculateFee(
    const std::vector<std::shared_ptr<Musician>>& selection) const {
  double total_fee = 0.0;
  for (const auto& musician : selection) {
    if (!musician) {
      continue;
    }
    double fee = musician->GetFee();
    if (dynamic_cast<const InvitedMusician*>(musician.get()) != nullptr) {
      fee *= kInvitedShare;
    }
    total_fee += fee;
  }
  return total_fee;
}

std::string CharityFeeStrategy::GetName() const {
  return "благодійний концерт (запрошеним 50%)";
}
