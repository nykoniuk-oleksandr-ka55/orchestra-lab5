#include "menu.h"
#include "fee_strategy.h"
#include "musician_data.h"
#include "musician_factory.h"
#include <string>
#include <vector>

Group ChoiceToGroup(int choice) {
  if (choice == 2) {
    return Group::kWind;
  }
  if (choice == 3) {
    return Group::kPercussion;
  }
  return Group::kString;
}

Menu::Menu(): file_manager_("orchestra.txt") {
  for (const auto& musician : file_manager_.ReadMusicians()) {
    orchestra_.AddMusician(musician);
  }
}

void Menu::Run() {
  while (true) {
    UI::PrintMenu();
    switch (UI::ReadChoice()) {
      case 0:
        UI::PrintMusicians(orchestra_.GetMusicians());
        break;
      case 1:
        AddMusician();
        break;
      case 2:
        FormPerformance();
        break;
      case 3:
        ShowPerformance();
        break;
      case 4:
        return;
      default:
        UI::PrintMessage("Неприпустимий варіант");
    }
  }
}

void Menu::AddMusician() {
  std::string name;
  std::string surname;
  int group_choice = 0;
  double pay = 0.0;
  int type = UI::ReadMusician(name, surname, group_choice, pay);
  // Номер типу з меню відповідає назві типу у файлі.
  const std::string kKinds[] = {"permanent", "invited", "concertmaster"};
  if (type < 1 || type > 3) {
    UI::PrintMessage("Невідомий тип музиканта\n");
    return;
  }
  const std::string& kind = kKinds[type - 1];
  double bonus = (kind == "concertmaster") ? UI::ReadBonus() : 0.0;
  MusicianData data{orchestra_.GiveNextID(), name, surname,
                    ChoiceToGroup(group_choice), pay, bonus};
  std::shared_ptr<Musician> musician =
      MusicianFactory::ForKind(kind)->CreateMusician(data);
  orchestra_.AddMusician(musician);
  file_manager_.SaveMusician(*musician);
}

void Menu::FormPerformance() {
  UI::PrintMusicians(orchestra_.GetMusicians());
  std::string date = UI::ReadDate();
  std::vector<int> selection = UI::ReadSelection();
  performance_ = std::make_unique<Performance>(
      orchestra_.CreatePerformance(date, selection));
  performance_->SetFeeStrategy(CreateFeeStrategy(UI::ReadConcertType()));
  UI::PrintMessage("\nСклад виступу сформовано.\n");
}

// Вибір стратегії розрахунку гонорару за типом концерту.
std::shared_ptr<FeeStrategy> Menu::CreateFeeStrategy(int concert_type) {
  switch (concert_type) {
    case 2:
      return std::make_shared<HolidayFeeStrategy>();
    case 3:
      return std::make_shared<CharityFeeStrategy>();
    default:
      return std::make_shared<RegularFeeStrategy>();
  }
}

void Menu::ShowPerformance() {
  if (!performance_) {
    UI::PrintMessage("Виступ ще не створено");
    return;
  }
  UI::PrintPerformance(performance_->GetDate(),
                       performance_->GetFeeStrategyName(),
                       performance_->CalculateTotalFee(),
                         performance_->CalculateWindPercent());
}
