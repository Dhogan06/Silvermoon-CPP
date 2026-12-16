#pragma once

#include <cstdint>
#include <string>
#include <vector>

using ID = uint32_t;

namespace dauigi::identity
{

struct Identity
{
    ID id = 0;
    std::vector<std::string> tags;
    std::string name = "";
    std::string type = "";
};

namespace
{
template <typename T>
const Identity &extractIdentity(const T &item)
{
    if constexpr (requires { item.second; })
        return extractIdentity(item.second);
    else if constexpr (requires { *item; })
        return *item;
    else
        return item;
}
}  // namespace

template <typename Iterator>
Iterator getFirstWithID(Iterator begin, Iterator end, ID id)
{
    for (Iterator it = begin; it != end; ++it)
    {
        Identity identity = extractIdentity(*it);
        if (identity.id == id)
            return it;
    }
    return end;
}

template <typename Iterator>
Iterator getFirstWithName(Iterator begin, Iterator end, std::string name)
{
    for (Iterator it = begin; it != end; ++it)
    {
        Identity identity = extractIdentity(*it);
        if (identity.name == name)
            return it;
    }
    return end;
}

template <typename Iterator>
std::vector<Iterator> getAllWithName(Iterator begin, Iterator end, std::string name)
{
    std::vector<Iterator> result;
    for (Iterator it = begin; it != end; ++it)
    {
        Identity identity = extractIdentity(*it);
        if (identity.name == name)
            result.push_back(it);
    }
    return result;
}

template <typename Iterator>
Iterator getFirstWithType(Iterator begin, Iterator end, std::string type)
{
    for (Iterator it = begin; it != end; ++it)
    {
        Identity identity = extractIdentity(*it);
        if (identity.type == type)
            return it;
    }
    return end;
}

template <typename Iterator>
std::vector<Iterator> getAllWithType(Iterator begin, Iterator end, std::string type)
{
    std::vector<Iterator> result;
    for (Iterator it = begin; it != end; ++it)
    {
        Identity identity = extractIdentity(*it);
        if (identity.type == type)
            result.push_back(it);
    }
    return result;
}

template <typename Iterator>
Iterator getFirstWithTag(Iterator begin, Iterator end, std::string tag)
{
    for (Iterator it = begin; it != end; ++it)
    {
        Identity identity = extractIdentity(*it);
        for (std::string itag : identity.tags)
            if (itag == tag)
                return it;
    }
    return end;
}

}  // namespace dauigi::identity