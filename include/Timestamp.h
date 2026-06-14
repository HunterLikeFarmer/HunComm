#pragma once

#include <iostream>
#include <string>

class Timestamp
{
    public:
        Timestamp();
        // explicit: prevent implicit conversion, only allow explicit construction of Timestamp from int64_t
        explicit Timestamp(int64_t microSecondsSinceEpoch);
        static Timestamp now();
        std::string toString() const;
    
    private:
        int64_t microSecondsSinceEpoch_;
};