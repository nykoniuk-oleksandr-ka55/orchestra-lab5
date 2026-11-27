#ifndef ORCHESTRA_MENU_H
#define ORCHESTRA_MENU_H

#include <memory>

#include "fee_strategy.h"
#include "file_manager.h"
#include "orchestra.h"
#include "performance.h"
#include "ui.h"

// Клієнт обох патернів: створює музикантів через MusicianFactory
// і обирає стратегію FeeStrategy для виступу.
class Menu {
 public:
  Menu();
  void Run();

 private:
  void AddMusician();
  void FormPerformance();
  void ShowPerformance();
  static std::shared_ptr<FeeStrategy> CreateFeeStrategy(int concert_type);

  UI ui_;
  FileManager file_manager_;
  Orchestra orchestra_;
  std::unique_ptr<Performance> performance_;
};

#endif  // ORCHESTRA_MENU_H
