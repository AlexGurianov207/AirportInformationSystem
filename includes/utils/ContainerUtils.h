#ifndef CONTAINERUTILS_H
#define CONTAINERUTILS_H

#include <vector>
#include <algorithm>


template<typename Container, typename Value>
typename Container::const_iterator findInContainer(const Container& container, const Value& value)
{
    return std::ranges::find(container, value);
}

template<typename Container, typename Predicate>
size_t countIf(const Container& container, Predicate pred)
{
    return std::ranges::count_if(container, pred);
}

template<typename Container, typename Compare>
void sortContainer(Container& container, Compare comp)
{
    std::ranges::sort(container, comp);
}

#endif


