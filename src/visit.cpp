#include "../include/visit.h"

struct Visit::Impl{
    IDateTime& time;
    unsigned int price = 0;
    bool by_abonement = false;
};

Visit::Visit(const IDateTime& t, unsigned int price_, bool by_ab) {
    data->time = t;
    data->price = price_;
    data->by_abonement = by_ab;
}
    
bool Visit::is_by_abonement() const {
    return data->by_abonement;
}
unsigned int Visit::price() const {
    return data->price;
}
const IDateTime& Visit::time() const {
    return data->time;
}

bool Visit::operator==(const Visit& other) const {
    return other.is_by_abonement() == (*this).is_by_abonement() && other.time() == (*this).time() && other.price() == (*this).price();
}