// The hash traits of the DLL's own string-keyed maps (Connection's two maps, the
// ResultsCache): the string hash is an out-of-line call, and keys are told apart
// with string equality. Two bytes: the hash_compare base plus the equality
// predicate, which is what the maps' constructors copy.
#pragma once
#include <functional>
#include <hash_map>
#include <string>

// src: GUESS (confidence: medium)
struct StringHashCompare_10002420 : public stdext::hash_compare<std::string, std::less<std::string> > {
    // src: GUESS 0x10002420 (confidence: medium)
    size_t HashKey(const std::string& key) const;
    size_t operator()(const std::string& key) const { return HashKey(key); }

    bool operator()(const std::string& left, const std::string& right) const
    {
        return !m_equal(left, right);
    }

    // src: GUESS (confidence: low)
    std::equal_to<std::string> m_equal;
};
