#include "file_manager.h"
#include "invited_musician.h"
#include "permanent_musician.h"
#include "concertmaster.h"
#include "musician_data.h"
#include "musician_factory.h"
#include <fstream>
#include <sstream>
#include <vector>


const char kSeparator = ';';

static std::string GroupToText(Group group) {
  switch (group) {
    case Group::kString:
      return "string";
    case Group::kWind:
      return "wind";
    case Group::kPercussion:
      return "percussion";
  }
  return "";
}

static Group TextToGroup(const std::string& text) {
  if (text == "wind") {
    return Group::kWind;
  }
  if (text == "percussion") {
    return Group::kPercussion;
  }
  return Group::kString;
}

FileManager::FileManager(const std::string& file_name)
    : file_name_(file_name) {}

std::list<std::shared_ptr<Musician>> FileManager::ReadMusicians() const {
  std::list<std::shared_ptr<Musician>> musicians;
  std::ifstream file(file_name_);
  std::string line;
  while (std::getline(file, line)) {
    std::vector<std::string> fields;
    std::istringstream stream(line);
    std::string field;
    while (std::getline(stream, field, kSeparator)) {
      fields.push_back(field);
    }
    if (fields.size() < 6) {
      continue;
    }
    // Фабричний метод: тип музиканта визначає фабрика, а не ланцюжок if-else.
    const MusicianFactory* factory = MusicianFactory::ForKind(fields[0]);
    if (factory == nullptr) {
      continue;
    }
    MusicianData data{std::stoi(fields[1]),
                      fields[2],
                      fields[3],
                      TextToGroup(fields[4]),
                      std::stod(fields[5]),
                      fields.size() > 6 ? std::stod(fields[6]) : 0.0};
    musicians.push_back(factory->CreateMusician(data));
  }
  return musicians;
}

void FileManager::SaveMusician(const Musician& musician) const {
  std::ofstream file(file_name_, std::ios::app);
  const auto* concertmaster = dynamic_cast<const Concertmaster*>(&musician);
  const auto* permanent = dynamic_cast<const PermanentMusician*>(&musician);

  if (concertmaster != nullptr) { file << "concertmaster"; }
  else if (permanent != nullptr) { file << "permanent"; }
  else { file << "invited"; }

  file << kSeparator << musician.GetID() << kSeparator << musician.GetName()
       << kSeparator << musician.GetSurname() << kSeparator
       << GroupToText(musician.GetGroup()) << kSeparator;

  if (permanent != nullptr) { file << permanent->GetSalary(); }
  else { file << musician.GetFee(); }
  if (concertmaster != nullptr) { file << kSeparator << concertmaster->GetBonus(); }
  file << "\n";
}
