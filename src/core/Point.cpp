#include "Point.hpp"

namespace adas {
    Point::Point(const int x, const int y) noexcept:x(x),y(y){

    }
    Point::Point(const Point& rhs) noexcept: x(rhs.x),y(rhs.y){

    } //øΩ±¥ππ‘Ï
    Point& Point::operator=(const Point& rhs) noexcept{
        if(this==&rhs) {
            return *this;
        }
        x=rhs.x;
        y=rhs.y;
        return *this;
    } //øΩ±¥∏≥÷µ
    Point& Point::operator+=(const Point& rhs) noexcept{
        x += rhs.x;
        y += rhs.y;
        return *this;
    }
    Point& Point::operator-=(const Point& rhs) noexcept{
        x -= rhs.x;
        y -= rhs.y;
        return *this;
    }
    int Point::GetX(void) const noexcept{
        return x;
    }
    int Point::GetY(void) const noexcept{
        return y;
    } 
}