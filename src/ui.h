#ifndef ORCHESTRA_UI_CLASS_H
#define ORCHESTRA_UI_CLASS_H
#include <list>
#include <memory>
#include <vector>

#include "musician.h"

class Orchestra;
class Performance;

class UI {

 public:
  static void PrintMenu();

  static double ReadBonus();

  static void PrintMusicians(
      const std::list<std::shared_ptr<Musician>> &orchestra);

  static void PrintPerformance(const std::string& date,
                               const std::string& concert_type,
                               double total_fee, double wind_percent);

  static int ReadChoice();

  static int ReadConcertType();

  static int ReadMusician(std::string &name, std::string &surname,
                          int &group_choice, double &pay);

  static std::vector<int> ReadSelection();

  static std::string ReadDate();

  static void PrintMessage(const std::string &text);
};

#endif  // ORCHESTRA_UI_CLASS_H
