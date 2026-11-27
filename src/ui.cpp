#include "ui.h"
#include "group.h"
#include "musician.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <memory>
#include <string>
#include <vector>


void UI::PrintMenu() {
  std::cout << "\n================ Головне меню ================\n";
  std::cout << "0. Показати список усіх музикантів\n";
  std::cout << "1. Додати нового музиканта в оркестр\n";
  std::cout << "2. Сформувати склад музикантів для виступу\n";
  std::cout << "3. Обчислити та показати дані про виступ\n";
  std::cout << "4. Вихід" << std::endl;
  std::cout << "===============================================\n" << std::endl;
}

void UI::PrintMusicians(const std::list<std::shared_ptr<Musician>>& orchestra) {
  if (orchestra.empty()) {
    std::cout << "\n[!] Список музикантів порожній.\n";
    return;
  }
  std::cout << "\n---------------- Список музикантів ----------------\n";
  for (const auto& m : orchestra) {
    if (m) {
      std::string groupStr = (m->GetGroup() == Group::kWind)     ? "Духові"
                             : (m->GetGroup() == Group::kString) ? "Струнні"
                                                                 : "Ударні";

      std::cout << std::left << std::setw(6) << m->GetID() << std::left
                << std::setw(15) << m->GetName() << std::left << std::setw(15)
                << m->GetSurname() << std::setw(15) << groupStr << std::setw(15)
                << m->GetFee() << "\n";
    }
  }
  std::cout << "---------------------------------------------------\n" << std::endl;
}

void UI::PrintPerformance(const std::string& date,
                          const std::string& concert_type, double total_fee,
                          double wind_percent) {
  std::cout << "\n================ Результати виступу ================\n";
  std::cout << "Тип концерту: " << concert_type << "\n";
  std::cout << "Загальна сума виплат за виступ: " << std::fixed
            << std::setprecision(2) << total_fee << " грн\n";
  std::cout << "Відсоток духових інструментів: " << std::setprecision(1)
            << wind_percent << "%\n";
  std::cout << "Дата виступу: " << date << "\n";
  std::cout << "====================================================\n";
}

int UI::ReadChoice() {
  int choice;
  std::cout << "Введіть номер пункту меню: ";
  while (!(std::cin >> choice)) {
    std::cout << "Введіть число: ";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
  return choice;
}

int UI::ReadConcertType() {
  int type;
  std::cout << "Оберіть тип концерту (1 - звичайний, 2 - святковий +50%, "
               "3 - благодійний, запрошеним 50%): ";
  while (!(std::cin >> type) || type < 1 || type > 3) {
    std::cout << "Введіть 1, 2 або 3: ";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
  return type;
}

int UI::ReadMusician(std::string& name, std::string& surname, int& group_choice,
                     double& pay) {
  std::cout << "\n--- Введення нового музиканта ---\n";
  std::cout << "Оберіть тип (1 - постійний, 2 - запрошений, 3 - концертмейстер): ";
  int type;
  std::cin >> type;

  std::cout << "Введіть ім'я: ";
  std::cin >> name;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  std::cout << "Введіть прізвище: ";
  std::cin >> surname;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  std::cout << "Оберіть групу (1 - Струнні, 2 - Духові, 3 - Ударні): ";
  std::cin >> group_choice;

  if (type == 1 || type == 3) {
    std::cout << "Введіть зарплату (приклад: 100.50): ";
  } else {
    std::cout << "Введіть гонорар (приклад: 100.50): ";
  }
  std::cin >> pay;

  return type;
}

double UI::ReadBonus() {
  double bonus;
  std::cout << "Введіть надбавку за виступ (приклад: 100.50): ";
  std::cin >> bonus;
  return bonus;
}

std::vector<int> UI::ReadSelection() {
  std::vector<int> selection;
  std::cout << "\nВведіть ID музикантів для виступу "
               "\n(будь-яку літеру для завершення):\n";
  std::cout << "ID музиканта: ";
  while (true) {
    int id;
    if (std::cin >> id && id != 0) {
      selection.push_back(id);
    } else {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      break;
    }
  }
  return selection;
}

std::string UI::ReadDate() {
  std::string date;
  std::cout << "Введіть дату виступу (формат: дд-мм-рррр): ";
  std::cin >> date;
  return date;
}

void UI::PrintMessage(const std::string& text) { std::cout << text; }