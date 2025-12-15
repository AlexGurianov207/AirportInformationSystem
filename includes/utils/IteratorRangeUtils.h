#ifndef ITERATORRANGEUTILS_H
#define ITERATORRANGEUTILS_H

#include "utils/IteratorRange.h"

template<typename Container>
IteratorRange<typename Container::iterator> makeRange(Container& container)
{
    return IteratorRange<typename Container::iterator>(container.begin(), container.end());
}

template<typename Container>
IteratorRange<typename Container::const_iterator> makeRange(const Container& container)
{
    return IteratorRange<typename Container::const_iterator>(container.begin(), container.end());
}

#endif


