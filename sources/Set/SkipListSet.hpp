/**
 * @file SkipListSet.hpp
 * @author Chen QingYu <chen_qingyu@qq.com>
 * @brief Set implemented by skip list.
 * @date 2026.12.15
 */

#ifndef SKIPLISTSET_HPP
#define SKIPLISTSET_HPP

#include <random>

#include "Set.hpp"

namespace hellods
{

/// Set implemented by skip list.
///
/// Elements are kept in ascending order by a randomized multi-level linked list.
/// Iteration walks the bottom level in ascending order.
template <typename T>
class SkipListSet : public Set<T>
{
protected:
    // Maximum number of levels. Each level is kept with probability 1/4,
    // so the expected number of forward pointers per element is 4/3.
    static constexpr int MAX_LEVEL = 32;

    // Skip list node. Sentinel nodes have no stored data.
    struct Node
    {
        // Data stored in the node.
        std::optional<T> data_;

        // Number of levels this node belongs to.
        int level_;

        // Previous node on the bottom level, for reverse iteration.
        Node* prev_;

        // Forward pointers, one for each level from 0 (bottom) to level_ - 1.
        std::unique_ptr<Node*[]> next_;

        // Create a sentinel node.
        explicit Node(int level)
            : data_(std::nullopt)
            , level_(level)
            , prev_(nullptr)
            , next_(std::make_unique<Node*[]>(level))
        {
            for (int i = 0; i < level; ++i)
            {
                next_[i] = nullptr;
            }
        }

        // Create a node with the given element.
        Node(int level, const T& data)
            : data_(data)
            , level_(level)
            , prev_(nullptr)
            , next_(std::make_unique<Node*[]>(level))
        {
            for (int i = 0; i < level; ++i)
            {
                next_[i] = nullptr;
            }
        }

        // Get the data stored in the node.
        const T& data() const
        {
            return *data_;
        }
    };

    // Header sentinel. head_->next_[i] is the first node on level i.
    Node* head_;

    // Bottom-level sentinel one past the last node. end_->prev_ is the last node.
    Node* end_;

    // Number of elements.
    int size_;

    // Number of levels currently in use. At least 1.
    int level_;

    // Return a random level in [1, MAX_LEVEL].
    static int random_level()
    {
        // Keep the generator thread-local so containers do not share RNG state.
        static thread_local std::mt19937 generator(std::random_device{}());

        int level = 1;
        while (level < MAX_LEVEL && generator() % 4 == 0)
        {
            ++level;
        }
        return level;
    }

    // Record the rightmost node with data < element on every level in update,
    // and return the bottom-level predecessor.
    Node* search_path(const T& element, Node** update) const
    {
        Node* current = head_;
        for (int i = level_ - 1; i >= 0; --i)
        {
            while (current->next_[i] != nullptr && current->next_[i] != end_ &&
                   current->next_[i]->data() < element)
            {
                current = current->next_[i];
            }
            update[i] = current;
        }
        return current;
    }

    // Find the node with the given element, or end_ if absent.
    Node* find_node(const T& element) const
    {
        Node* update[MAX_LEVEL];
        Node* current = search_path(element, update);
        Node* candidate = current->next_[0];
        return (candidate != end_ && candidate->data() == element) ? candidate : end_;
    }

    // Swap two sets.
    void swap(SkipListSet& that) noexcept
    {
        std::swap(head_, that.head_);
        std::swap(end_, that.end_);
        std::swap(size_, that.size_);
        std::swap(level_, that.level_);
    }

public:
    /// Set iterator class.
    ///
    /// Walk the set in ascending order.
    class Iter
    {
        friend class SkipListSet;

    protected:
        // Current node.
        Node* current_;

        // Constructor.
        explicit Iter(Node* current)
            : current_(current)
        {
        }

    public:
        /// Dereference.
        const T& operator*() const
        {
            return current_->data();
        }

        /// Check if two iterators are the same.
        bool operator==(const Iter& that) const
        {
            return current_ == that.current_;
        }

        /// Increment the iterator.
        Iter& operator++()
        {
            current_ = current_->next_[0];
            return *this;
        }

        /// Decrement the iterator.
        Iter& operator--()
        {
            current_ = current_->prev_;
            return *this;
        }
    };

    /// @name Lifecycle
    /// @{

    /// Create an empty set.
    SkipListSet()
        : head_(new Node(MAX_LEVEL))
        , end_(new Node(1))
        , size_(0)
        , level_(1)
    {
        head_->next_[0] = end_;
    }

    /// Create a set based on the given initializer list.
    SkipListSet(const std::initializer_list<T>& il)
        : SkipListSet()
    {
        for (auto it = il.begin(); it != il.end(); ++it)
        {
            insert(*it);
        }
    }

    /// Copy constructor.
    SkipListSet(const SkipListSet& that)
        : SkipListSet()
    {
        for (const auto& element : that)
        {
            insert(element);
        }
    }

    /// Move constructor.
    SkipListSet(SkipListSet&& that)
        : SkipListSet()
    {
        swap(that);
    }

    SkipListSet& operator=(SkipListSet that)
    {
        swap(that);
        return *this;
    }

    /// Destroy the set.
    ~SkipListSet() override
    {
        clear();
        delete head_;
        delete end_;
    }
    /// @}

    /// @name Iterator
    /// @{

    /// Return an iterator to the first element of the set.
    typename Set<T>::Iterator begin() const override
    {
        return typename Set<T>::Iterator(Iter(head_->next_[0]));
    }

    /// Return an iterator to the element following the last element of the set.
    typename Set<T>::Iterator end() const override
    {
        return typename Set<T>::Iterator(Iter(end_));
    }
    /// @}

    /// @name Examination
    /// @{

    /// Get the number of elements.
    int size() const override
    {
        return size_;
    }

    /// Return an iterator to the specified element, or end() if the set does not contain it.
    Set<T>::Iterator find(const T& item) const override
    {
        return typename Set<T>::Iterator(Iter(find_node(item)));
    }
    /// @}

    /// @name Manipulation
    /// @{

    /// Insert a new item into the set. Return whether the item was newly inserted.
    bool insert(const T& item) override
    {
        Node* update[MAX_LEVEL];
        Node* current = search_path(item, update);

        Node* next = current->next_[0];
        if (next != end_ && next->data() == item)
        {
            return false;
        }

        int node_level = random_level();
        Node* node = new Node(node_level, item);

        if (node_level > level_)
        {
            for (int i = level_; i < node_level; ++i)
            {
                update[i] = head_;
            }
            level_ = node_level;
        }

        for (int i = 0; i < node_level; ++i)
        {
            node->next_[i] = update[i]->next_[i];
            update[i]->next_[i] = node;
        }

        node->prev_ = update[0];
        node->next_[0]->prev_ = node;

        ++size_;
        return true;
    }

    /// Remove the item corresponding to the item in the set. Return whether such an item was present.
    bool remove(const T& item) override
    {
        Node* update[MAX_LEVEL];
        Node* current = search_path(item, update);

        Node* target = current->next_[0];
        if (target == end_ || target->data() != item)
        {
            return false;
        }

        for (int i = 0; i < target->level_; ++i)
        {
            update[i]->next_[i] = target->next_[i];
        }
        target->next_[0]->prev_ = update[0];

        delete target;
        --size_;

        while (level_ > 1 && head_->next_[level_ - 1] == nullptr)
        {
            --level_;
        }
        return true;
    }

    /// Remove all of the elements from the set.
    void clear() override
    {
        Node* current = head_->next_[0];
        while (current != end_)
        {
            Node* next = current->next_[0];
            delete current;
            current = next;
        }

        for (int i = 0; i < MAX_LEVEL; ++i)
        {
            head_->next_[i] = nullptr;
        }
        head_->next_[0] = end_;
        end_->prev_ = nullptr;
        size_ = 0;
        level_ = 1;
    }
    /// @}
};

} // namespace hellods

#endif // SKIPLISTSET_HPP
