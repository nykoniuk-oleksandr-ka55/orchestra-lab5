#ifndef ORCHESTRA_CONCERTMASTER_H
#define ORCHESTRA_CONCERTMASTER_H
#include "permanent_musician.h"


// Фабричний метод: ConcreteProduct (створює ConcertmasterFactory).
class Concertmaster: public PermanentMusician {
private:
    double concert_bonus;
public:
    Concertmaster(int id, const std::string& name, const std::string& surname,
        Group instrument_group, double salary, double concert_bonus):
    PermanentMusician(id, name, surname, instrument_group, salary),
    concert_bonus(concert_bonus){}

    double GetFee() const override;

    double GetBonus() const;
};

#endif // ORCHESTRA_CONCERTMASTER_H
