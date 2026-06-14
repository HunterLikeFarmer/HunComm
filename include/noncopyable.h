#pragma once

// when a class inherits from noncopyable, it becomes non-copyable and non-assignable.
// The child class can still be moved if it defines move constructor and move assignment operator.
// but it can still construct and delete
class noncopyable
{
    public:
        noncopyable(const noncopyable&) = delete;   
        noncopyable& operator=(const noncopyable&) = delete;

    // Available to children, unable to be called by other classes
    protected:
        // No one can directly create an instance of noncopyable, but the child class can call this constructor to create an instance of itself.
        noncopyable() = default;
        ~noncopyable() = default;
};