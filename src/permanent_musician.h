#ifndef ORCHESTRA_PERMANENT_MUSICIAN_H
#define ORCHESTRA_PERMANENT_MUSICIAN_H

#include <string>

#include "group.h"
#include "musician.h"

// Фабричний метод: ConcreteProduct (створює PermanentMusicianFactory).
class PermanentMusician : public Musician {
 public:
  PermanentMusician(int id, const std::string& name, const std::string& surname,
    Group instrument_group, double monthly_salary);
  double GetSalary() const;
  double GetFee() const override;

 private:
  double monthly_salary_;
};

#endif  // ORCHESTRA_PERMANENT_MUSICIAN_H
