#pragma once

#include <memory>

class Record {
public:
    virtual ~Record() = 0;
    virtual std::weak_ptr<void> get_data() const = 0;
};