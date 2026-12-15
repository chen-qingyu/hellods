/**
 * @file Map.hpp
 * @author Chen QingYu <chen_qingyu@qq.com>
 * @brief Abstract map interface.
 * @date 2026.05.10
 */

#ifndef MAP_HPP
#define MAP_HPP

#include "../core.hpp"

namespace hellods
{

/// Abstract map interface.
template <typename K, typename V>
class Map : public detail::Iterable<detail::MapEntry<K, V>>
{
public:
    using Entry = detail::MapEntry<K, V>;
    using typename detail::Iterable<Entry>::ConstIterator;
    using typename detail::Iterable<Entry>::Iterator;

    /// @name Lifecycle
    /// @{

    /// Virtual destructor.
    ~Map() override = default;

    /// Return the type name for printing.
    const char* name() const override
    {
        return "Map";
    }
    /// @}

    /// @name Access
    /// @{

    /// Return the reference of value for key if key is in the map, else throw exception.
    virtual V& operator[](const K& key) = 0;

    /// Return the const reference of value for key if key is in the map, else throw exception.
    virtual const V& operator[](const K& key) const = 0;
    /// @}

    /// @name Search
    /// @{

    /// Return an iterator to the first occurrence of the specified key, or end() if the map does not contain the key.
    virtual Iterator find(const K& key) = 0;

    /// Return a const iterator to the first occurrence of the specified key, or end() if the map does not contain the key.
    virtual ConstIterator find(const K& key) const = 0;

    /// Check if the map contains the specified key.
    virtual bool contains(const K& key) const
    {
        return find(key) != this->end();
    }
    /// @}

    /// @name Manipulation
    /// @{

    /// Insert a new key-value pair into the map. Return whether the pair was newly inserted.
    virtual bool insert(const K& key, const V& value) = 0;

    /// Remove the key-value pair corresponding to the key in the map. Return whether such a key was present.
    virtual bool remove(const K& key) = 0;

    /// @}

protected:
    // Return whether lookup is expected O(1).
    virtual bool has_fast_lookup() const
    {
        return false;
    }

    // Equality hook for operator==. Maps compare key-value pairs, not iteration order.
    // Hash-based maps override has_fast_lookup, so this probes the hash side
    // to keep cross-implementation equality O(n) expected.
    bool equals(const detail::ConstIterable<Entry>& that) const override
    {
        const Map* other = dynamic_cast<const Map*>(&that);
        if (other == nullptr || this->size() != that.size())
        {
            return false;
        }

        if constexpr (std::equality_comparable<V>)
        {
            if (this->has_fast_lookup() && !other->has_fast_lookup())
            {
                for (auto it = that.begin(); it != that.end(); ++it)
                {
                    if (!this->contains(it->key()) || (*this)[it->key()] != it->value())
                    {
                        return false;
                    }
                }
            }
            else if (other->has_fast_lookup())
            {
                for (auto it = this->begin(); it != this->end(); ++it)
                {
                    if (!other->contains(it->key()) || (*other)[it->key()] != it->value())
                    {
                        return false;
                    }
                }
            }
            else
            {
                for (auto it = this->begin(); it != this->end(); ++it)
                {
                    auto found = other->find(it->key());
                    if (found == that.end() || found->value() != it->value())
                    {
                        return false;
                    }
                }
            }
            return true;
        }
        else
        {
            throw std::runtime_error("Error: Map comparison requires EqualityComparable values.");
        }
    }
};

} // namespace hellods

#endif // MAP_HPP
