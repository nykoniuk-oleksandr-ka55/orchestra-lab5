#ifndef ORCHESTRA_ORCHESTRA_CLASS_H
#define ORCHESTRA_ORCHESTRA_CLASS_H
#include <list>
#include <vector>
#include <memory>
#include <string>
#include "performance.h"

class Musician;

class Orchestra {
private:
    std::list<std::shared_ptr<Musician>> orchestra;

public:
    int GiveNextID() const;

    void AddMusician(const std::shared_ptr<Musician>& musician);

    const std::list<std::shared_ptr<Musician>>& GetMusicians() const;

    std::shared_ptr<Musician> FindMusician(int id) const;

    Performance CreatePerformance(const std::string &date, const std::vector<int> &ids) const;
};

#endif //ORCHESTRA_ORCHESTRA_CLASS_H
