#ifndef RTREE_HPP
#define RTREE_HPP

#include <cstddef>
#include <algorithm>

#include "concepts.hpp"

template<NumericType NT, size_t D>
class RTree 
{
    static_assert(D == 2, "RTree is only implemented for 2D for now");
};

template<NumericType NT>
class RTree<NT, 2> 
{
public:
    class Rect 
    {
    public:
        Rect() noexcept : 
            minX(0), maxY(0), maxX(0), minY(0) { }

        Rect(NT x1, NT y1, NT x2, NT y2) noexcept :
            minX(std::min(x1, x2)),
            minY(std::min(y1, y2)),
            maxX(std::max(x1, x2)),
            maxY(std::max(y1, y2))
        { }

        NT area() const noexcept 
        {
            return (maxX - minX) * (maxY - minY);
        }

        bool isIntersects(const Rect& other) const noexcept 
        {
            return !(maxX < other.minX || minX > other.maxX || minY > other.maxY || maxY < other.minY);
        }

        bool contains(const Rect& other) const noexcept  
        {
            return minX <= other.minX && maxX >= other.maxX && minY <= other.minY && maxY >= other.maxY;
        }

        void enlargeToContain(const Rect& other) noexcept 
        {
            minX = std::min(minX, other.minX);
            maxX = std::max(maxX, other.maxX);
            minY = std::min(minY, other.minY);
            maxY = std::max(maxY, other.maxY);
        }

        static Rect bounding(const Rect& r1, const Rect& r2) noexcept 
        {
            return Rect(
                std::min(r1.minX, r2.minX),
                std::max(r1.maxY, r2.maxY),
                std::max(r1.maxX, r2.maxX),
                std::min(r1.minY, r2.minY)
            );
        }

        NT enlargementNeeded(const Rect& other) noexcept
        {
            auto mbr = bounding(*this, other);
            return mbr.area() - this->area();
        }

        NT overlapArea(const Rect& other) noexcept 
        {
            auto overlapX = std::max(0, std::min(maxX, other.maxX) - std::max(minX, other.minX));
            auto overlapY = std::max(0, std::min(maxY, other.maxY) - std::max(minY, other.minY));

            return overlapX * overlapY;
        }

        // getters 
        NT getMinX() const { return minX; };
        NT getMinY() const { return minY; };
        NT getMaxX() const { return maxX; };
        NT getMaxY() const { return maxY; };

    private:
        NT minX, minY, maxX, maxY;
    };

private:

};

#endif // RTREE_HPP