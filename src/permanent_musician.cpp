#include "permanent_musician.h"

PermanentMusician::PermanentMusician(int id, const std::string& name,
                                     const std::string& surname,
                                     Group instrument_group,
                                     double monthly_salary)
    : Musician(id, name, surname, instrument_group),
      monthly_salary_(monthly_salary) {}

double PermanentMusician::GetSalary() const { return monthly_salary_; }

double PermanentMusician::GetFee() const { return 0.0; }