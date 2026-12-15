/**
 * @file Set.hpp
 * @author Chen QingYu <chen_qingyu@qq.com>
 * @brief Abstract set interface.
 * @date 2026.05.10
 */

#ifndef SET_HPP
#define SET_HPP

#include "../core.hpp"

namespace hellods
{

/// Abstract set interface.
template <typename T>
class Set : public detail::ConstIterable<T>
{
public:
    using typename detail::ConstIterable<T>::Iterator;

    /// @name Lifecycle
    /// @{

    /// Virtual destructor.
    ~Set() override = default;

    /// Return the type name for printing.
    const char* name() const override
    {
        return "Set";
    }
    /// @}

    /// @name Search
    /// @{

    /// Return an iterator to the first occurrence of the specified element, or end() if the set does not contain the element.
    virtual Iterator find(const T& element) const = 0;

    /// Check if the set contains the specified element.
    virtual bool contains(const T& element) const
    {
        return find(element) != this->end();
    }
    /// @}

    /// @name Manipulation
    /// @{

    /// Insert the specified element into the set. Return true if the set changed as a result.
    virtual bool insert(const T& element) = 0;

    /// Remove the specified element from the set. Return true if the set changed as a result.
    virtual bool remove(const T& element) = 0;

    /// @}

protected:
    // Return whether lookup is expected O(1).
    virtual bool has_fast_lookup() const
    {
        return false;
    }

    // Equality hook for operator==. Sets compare by membership, not by iteration order.
    // Hash-based sets override has_fast_lookup, so this probes the hash side
    // to keep cross-implementation equality O(n) expected.
    bool equals(const detail::ConstIterable<T>& that) const override
    {
        const Set* other = dynamic_cast<const Set*>(&that);
        if (other == nullptr || this->size() != that.size())
        {
            return false;
        }

        if (this->has_fast_lookup() && !other->has_fast_lookup())
        {
            for (auto it = that.begin(); it != that.end(); ++it)
            {
                if (!this->contains(*it))
                {
                    return false;
                }
            }
        }
        else
        {
            for (auto it = this->begin(); it != this->end(); ++it)
            {
                if (!other->contains(*it))
                {
                    return false;
                }
            }
        }
        return true;
    }
};

} // namespace hellods

#endif // SET_HPP
