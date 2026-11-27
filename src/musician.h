#ifndef ORCHESTRA_MUSICIAN_H
#define ORCHESTRA_MUSICIAN_H

#include <string>

#include "group.h"

// Фабричний метод: Product - абстрактний продукт, який створюють фабрики.
class Musician {
 public:
  Musician(int id, std::string  name, const std::string& surname,
           Group instrument_group);
  virtual ~Musician() = default;

  int GetID() const;
  const std::string& GetName() const;
  const std::string& GetSurname() const;
  Group GetGroup() const;

  virtual double GetFee() const = 0;

 private:
  int id_;
  std::string name_;
  std::string surname_;
  Group instrument_group_;
};

#endif  // ORCHESTRA_MUSICIAN_H