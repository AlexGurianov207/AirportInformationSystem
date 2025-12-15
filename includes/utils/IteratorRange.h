#ifndef ITERATORRANGE_H
#define ITERATORRANGE_H

#include <iterator>

template<typename Iterator>
class IteratorRange
{
public:
    IteratorRange(Iterator begin, Iterator end) : beginIterator(begin), endIterator(end) {}
    
    Iterator begin() const { return beginIterator; }
    Iterator end() const { return endIterator; }
    
    size_t size() const { return std::distance(beginIterator, endIterator); }
    bool empty() const { return beginIterator == endIterator; }

private:
    Iterator beginIterator;
    Iterator endIterator;
};

#endif


