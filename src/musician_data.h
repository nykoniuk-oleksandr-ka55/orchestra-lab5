#ifndef ORCHESTRA_MUSICIAN_DATA_H
#define ORCHESTRA_MUSICIAN_DATA_H

#include <string>

#include "group.h"

// Параметр фабричного методу (не учасник класичної схеми).
// Дані для створення музиканта будь-якого типу.
// pay - місячна зарплата (постійний, концертмейстер) або гонорар (запрошений).
// bonus - надбавка за виступ, потрібна лише концертмейстеру.
struct MusicianData {
  int id;
  std::string name;
  std::string surname;
  Group group;
  double pay;
  double bonus;
};

#endif  // ORCHESTRA_MUSICIAN_DATA_H
